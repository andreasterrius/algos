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

// 2290B
void tc() {
  int len;
  cin >> len;
  string inp;
  cin >> inp;

  int ans = 0;
  char next = 'R';
  for (int i = 0; i < inp.size(); ++i) {
    if (inp[i] == next) {
      if (inp[i] == 'R')
        next = 'B';
      else if (inp[i] == 'B')
        next = 'R';
      continue;
    } else {
      // next stays
      ans++;
    }
  }
  cout << ans << endl;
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

  return 0;
}

// 1 2 3 6 12 24 48
