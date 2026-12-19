#!/usr/bin/env python3
"""Anki-style spaced repetition for archived solutions.

  ./review add main.cpp --name LC-koko-bananas.cpp -q "min speed to eat piles in h hours" -a "binary search on k"
  ./review add archive/NC-word-search-2.cpp      # card for a file already archived
  ./review                                       # browser UI
  ./review review                                # review what's due in the terminal
  ./review --all                                 # terminal cram of every card, ignores schedule
  ./review list
  ./review rm NC-word-search-2.cpp

Deck is stored in srs/deck.json.
"""
import argparse
import json
import random
import re
import shutil
import sys
from datetime import date, timedelta
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
ARCHIVE = ROOT / "archive"
DECK = HERE / "deck.json"

BOLD, DIM, CYAN, GREEN, YELLOW, RED, RESET = (
    "\033[1m", "\033[2m", "\033[36m", "\033[32m", "\033[33m", "\033[31m", "\033[0m"
)
if not sys.stdout.isatty():
    BOLD = DIM = CYAN = GREEN = YELLOW = RED = RESET = ""


def today():
    return date.today()


def load():
    if DECK.exists():
        return json.loads(DECK.read_text())
    return {}


def save(deck):
    DECK.write_text(json.dumps(deck, indent=2, sort_keys=True) + "\n")


def strip_boilerplate(src):
    """Drop the shared #include/typedef/#define header so only the solution shows."""
    lines = src.splitlines()
    i, cont = 0, False
    header = re.compile(r"^\s*(#include|#define|#pragma|using |typedef |$)")
    while i < len(lines):
        line = lines[i]
        if cont or header.match(line):
            cont = line.rstrip().endswith("\\")
            i += 1
        else:
            break
    return "\n".join(lines[i:]).strip("\n")


def schedule(card, grade):
    """SM-2 variant. grade: 1=again 2=hard 3=good 4=easy."""
    ease, ivl, reps = card["ease"], card["interval"], card["reps"]
    if grade == 1:
        reps, ivl = 0, 1
        ease -= 0.2
    else:
        if reps == 0:
            ivl = 1
        elif reps == 1:
            ivl = 3
        else:
            ivl = ivl * {2: 1.2, 3: ease, 4: ease * 1.3}[grade]
        if grade == 2:
            ease -= 0.15
        elif grade == 4:
            ease += 0.15
            ivl = max(ivl, 4)
        reps += 1
    card["ease"] = round(max(1.3, ease), 2)
    card["interval"] = max(1, round(ivl))
    card["reps"] = reps
    card["due"] = (today() + timedelta(days=card["interval"])).isoformat()
    card["last"] = today().isoformat()
    card["lapses"] = card.get("lapses", 0) + (grade == 1)


def add_card(deck, file, name=None, question=None, answer=None, force=False):
    """Create/update a card. Copies `file` into archive/ when it isn't there. Returns a log message."""
    src = Path(file).resolve()
    if not src.is_file():
        src = (ROOT / file).resolve()
    if not src.is_file():
        raise ValueError(f"no such file: {file}")
    name = (name or src.name).strip()
    if not name or "/" in name or name.startswith("."):
        raise ValueError(f"bad archive name: {name!r}")
    dest = ARCHIVE / name
    msg = ""
    if src != dest:
        if dest.exists() and not force:
            raise ValueError(f"archive/{name} already exists (use --force to overwrite)")
        shutil.copyfile(src, dest)
        msg = f"copied {src.name} -> archive/{name}. "
    card = deck.get(name) or {"ease": 2.5, "interval": 0, "reps": 0, "lapses": 0,
                              "due": today().isoformat(), "added": today().isoformat()}
    if question is not None:
        card["question"] = question
    if answer is not None:
        card["answer"] = answer
    deck[name] = card
    save(deck)
    return msg + f"card saved: {name} (due {card['due']})"


def cmd_add(args, deck):
    try:
        print(GREEN + add_card(deck, args.file, args.name, args.question, args.answer, args.force) + RESET)
    except ValueError as e:
        sys.exit(str(e))


def cmd_rm(args, deck):
    if deck.pop(args.name, None) is None:
        sys.exit(f"no card {args.name}")
    save(deck)
    print(f"removed {args.name} (file left in archive/)")


def cmd_list(args, deck):
    if not deck:
        print("deck is empty — add one with: ./review add <file>")
        return
    t = today().isoformat()
    for name, c in sorted(deck.items(), key=lambda kv: kv[1]["due"]):
        color = RED if c["due"] <= t else DIM
        print(f"{color}{c['due']}{RESET}  ivl {c['interval']:>3}d  ease {c['ease']:.2f}  "
              f"lapses {c.get('lapses', 0)}  {BOLD}{name}{RESET}  {DIM}{c.get('question', '')}{RESET}")


def ask(prompt, valid):
    while True:
        try:
            s = input(prompt).strip().lower()
        except EOFError:
            s = "q"
        if s in valid:
            return s


def cmd_review(args, deck):
    t = today().isoformat()
    queue = [n for n, c in deck.items() if args.all or c["due"] <= t]
    random.shuffle(queue)
    if not queue:
        upcoming = min((c["due"] for c in deck.values()), default=None)
        print("nothing due." + (f" next card on {upcoming}" if upcoming else ""))
        return
    done = 0
    while queue:
        name = queue.pop(0)
        card = deck[name]
        print(f"\n{CYAN}{'─' * 60}{RESET}")
        print(f"{BOLD}{name}{RESET}   {DIM}({len(queue)} left after this){RESET}")
        if card.get("question"):
            print(f"\n  {card['question']}")
        print(f"\n{DIM}Recall the approach (or re-solve it in main.cpp), then press Enter.{RESET}")
        c = ask("[enter] reveal  [s] skip  [q] quit > ", {"", "s", "q"})
        if c == "q":
            break
        if c == "s":
            continue
        path = ARCHIVE / name
        if card.get("answer"):
            print(f"\n{YELLOW}Key idea:{RESET} {card['answer']}")
        if path.exists():
            print(f"\n{strip_boilerplate(path.read_text())}\n")
        else:
            print(f"{RED}(archive/{name} is missing){RESET}")
        g = ask(f"{RED}[1] again{RESET}  {YELLOW}[2] hard{RESET}  {GREEN}[3] good{RESET}  "
                f"{CYAN}[4] easy{RESET}  [q] quit > ", {"1", "2", "3", "4", "q"})
        if g == "q":
            break
        if not args.all:
            schedule(card, int(g))
            save(deck)
            print(f"{DIM}next review in {card['interval']}d ({card['due']}){RESET}")
        if g == "1":
            queue.append(name)  # see it again this session
        done += 1
    print(f"\nreviewed {done} card(s).")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--all", action="store_true", help="review every card, without touching the schedule")
    sub = p.add_subparsers(dest="cmd")

    a = sub.add_parser("add", help="add/update a card (copies the file into archive/ if needed)")
    a.add_argument("file")
    a.add_argument("--name", help="filename to save as in archive/ (default: same name)")
    a.add_argument("-q", "--question", help="prompt shown before revealing (what the problem is)")
    a.add_argument("-a", "--answer", help="key insight shown with the code")
    a.add_argument("--force", action="store_true", help="overwrite an existing archive file")

    r = sub.add_parser("rm", help="remove a card")
    r.add_argument("name")
    sub.add_parser("list", help="show all cards by due date")
    sub.add_parser("review", help="review due cards in the terminal (default)")
    u = sub.add_parser("ui", help="open the browser UI")
    u.add_argument("--port", type=int, default=8765)
    u.add_argument("--no-open", action="store_true", help="don't launch a browser")

    args = p.parse_args()
    deck = load()
    if args.cmd == "ui":
        from review_server import serve
        return serve(args.port, not args.no_open)
    {"add": cmd_add, "rm": cmd_rm, "list": cmd_list}.get(args.cmd, cmd_review)(args, deck)


if __name__ == "__main__":
    main()
