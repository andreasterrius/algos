"""Local web UI for review.py. Stdlib only; binds to 127.0.0.1."""
import copy
import json
import webbrowser
from datetime import date
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlparse

from review import ARCHIVE, HERE, ROOT, add_card, load, save, schedule, strip_boilerplate

UI = HERE / "review_ui.html"
CODE_EXT = {".cpp", ".cc", ".c", ".h", ".hpp", ".py", ".rs", ".go", ".java", ".js", ".ts"}


def state():
    deck = load()
    t = date.today().isoformat()
    cards = [{"name": n, **c, "is_due": c["due"] <= t} for n, c in deck.items()]
    cards.sort(key=lambda c: c["due"])
    files = ["main.cpp"] + sorted(
        (p.name for p in ARCHIVE.iterdir() if p.suffix in CODE_EXT), key=str.lower
    )
    return {"today": t, "cards": cards, "files": files}


def card_detail(name):
    deck = load()
    if name not in deck:
        raise ValueError(f"no card {name}")
    card = deck[name]
    path = ARCHIVE / name
    previews = {}
    for g in (1, 2, 3, 4):
        c = copy.deepcopy(card)
        schedule(c, g)
        previews[g] = c["interval"]
    return {
        "name": name,
        **card,
        "code": strip_boilerplate(path.read_text()) if path.exists() else None,
        "previews": previews,
    }


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *a):
        pass

    def send(self, code, body, ctype="application/json"):
        data = body if isinstance(body, bytes) else json.dumps(body).encode()
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        u = urlparse(self.path)
        q = {k: v[0] for k, v in parse_qs(u.query).items()}
        try:
            if u.path == "/":
                return self.send(200, UI.read_bytes(), "text/html; charset=utf-8")
            if u.path == "/api/state":
                return self.send(200, state())
            if u.path == "/api/card":
                return self.send(200, card_detail(q.get("name", "")))
            if u.path == "/api/file":  # raw preview for the add form
                name = q.get("name", "")
                p = ROOT / "main.cpp" if name == "main.cpp" else ARCHIVE / name
                if p.parent not in (ROOT, ARCHIVE) or "/" in name or not p.is_file():
                    raise ValueError("bad file")
                return self.send(200, {"code": strip_boilerplate(p.read_text())})
            self.send(404, {"error": "not found"})
        except ValueError as e:
            self.send(400, {"error": str(e)})

    def do_POST(self):
        # Only accept same-origin JSON so other sites can't poke the local server.
        if self.headers.get("Content-Type", "").split(";")[0] != "application/json":
            return self.send(415, {"error": "json only"})
        body = json.loads(self.rfile.read(int(self.headers.get("Content-Length", 0))) or b"{}")
        deck = load()
        try:
            if self.path == "/api/grade":
                name, grade = body["name"], int(body["grade"])
                if name not in deck or grade not in (1, 2, 3, 4):
                    raise ValueError("bad grade")
                schedule(deck[name], grade)
                save(deck)
                return self.send(200, deck[name])
            if self.path == "/api/add":
                f = body.get("file", "")
                if "/" in f or f.startswith("."):
                    raise ValueError("bad file")
                path = "main.cpp" if f == "main.cpp" else f"archive/{f}"
                msg = add_card(deck, path, body.get("name") or None, body.get("question"),
                               body.get("answer"), bool(body.get("force")))
                return self.send(200, {"message": msg})
            if self.path == "/api/edit":
                name = body["name"]
                if name not in deck:
                    raise ValueError(f"no card {name}")
                for k in ("question", "answer"):
                    if k in body:
                        deck[name][k] = body[k]
                if body.get("due_now"):
                    deck[name]["due"] = date.today().isoformat()
                save(deck)
                return self.send(200, deck[name])
            if self.path == "/api/rm":
                if deck.pop(body["name"], None) is None:
                    raise ValueError("no such card")
                save(deck)
                return self.send(200, {"ok": True})
            self.send(404, {"error": "not found"})
        except (ValueError, KeyError) as e:
            self.send(400, {"error": str(e)})


def serve(port=8765, open_browser=True):
    for p in range(port, port + 20):
        try:
            srv = ThreadingHTTPServer(("127.0.0.1", p), Handler)
            break
        except OSError:
            continue
    else:
        raise SystemExit("no free port")
    url = f"http://127.0.0.1:{srv.server_port}/"
    print(f"review UI at {url}  (Ctrl-C to stop)")
    if open_browser:
        webbrowser.open(url)
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        print()
