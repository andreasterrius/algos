#include <algorithm>
#include <chrono>
#include <climits>
#include <cmath>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

typedef pair<int, int> pii;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<ull, ull> pull;
#define debuglist(x)                                                           \
  for (int _i = 0; _i < x.size(); ++_i) {                                      \
    cout << x[_i] << " ";                                                      \
  }                                                                            \
  cout << "\n";
#define debugarr(arr, x, y)                                                    \
  for (int _i = 0; _i < x; ++_i) {                                             \
    for (int _j = 0; _j < y; ++_j)                                             \
      cout << arr[_i][_j] << " ";                                              \
    cout << "\n";                                                              \
  }
#define MODL 1000000007

void tc() {
  int n;
  cin >> n;

  ull a[200001], b[200001];
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }
  for (int i = 0; i < n; ++i) {
    cin >> b[i];
  }

  if (n == 1) {
    cout << (a[0] == b[0] ? 2 : 1) << endl;
    return;
  }

  ull left[200001], right[200001];

  ull fromRight = 0;
  ull fromLeft = 0;
  left[0] = 0;
  right[0] = 0;
  for (int i = 1; i < n; ++i) {
    int cnt = 0;

    // COUNT LEFT
    // vertical line
    if (a[i - 1] == b[i - 1]) {
      cnt += 2;
    } else {
      cnt += 1;
    }

    // diagonal to top right
    if (b[i - 1] == a[i]) {
      cnt += 2;
    } else {
      cnt += 1;
    }

    // right line
    if (i == n - 1) {
      if (a[i] == b[i])
        cnt += 2;
      else
        cnt += 1;
    }

    left[i] = cnt;

    // COUNT RIGHT
    // top left -> bottom right
    cnt = 0;
    if (a[i - 1] == b[i]) {
      cnt += 2;
    } else {
      cnt += 1;
    }

    if (a[i] == b[i - 1]) {
      cnt += 2;
    } else {
      cnt += 1;
    }

    // final vertical
    if (i == n - 1) {
      if (a[i] == b[i])
        cnt += 2;
      else
        cnt += 1;
    }

    right[i] = cnt;
    fromRight += cnt;
  }

  // cout << "fl " << fromLeft << " | fr " << fromRight << endl;

  ull answer = 0;
  for (int i = 0; i < n; ++i) {
    answer = max(answer, fromLeft + fromRight);
    fromLeft += left[i];
    fromRight -= right[i];
  }
  answer = max(answer, fromLeft + fromRight);

  cout << answer << endl;
}

int main() {

  // USACO
  // freopen("gymnastics.in", "r", stdin);
  // freopen("gymnastics.out", "w", stdout);
  // tc();

  // CF
  int n;
  cin >> n;
  while (n--) {
    tc();
  }

  // LC
  // Trie t;
  // t.insert("akasha");
  // t.insert("pitlord");
  // t.insert("pitman");
  // t.insert("akashi");
  //
  // cout << t.search("akasha");
  // cout << t.search("pitman");
  // cout << t.startsWith("aka");
  // cout << t.startsWith("busta");
  //
  // cout << t.search("akasho");
  //
  return 0;
}

// 1 2 3 6 12 24 48
