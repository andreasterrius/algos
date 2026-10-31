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

// USACO, 1. Milk Pails
void tc() {

  int x, y, m;
  cin >> x >> y >> m;
  // try all x first
  int answer = 0;
  int n = m / min(x, y);
  for (int i = 0; i <= n; ++i) {
    int xCount = i;
    int yCount = (m - xCount * x) / y;

    answer = max(answer, xCount * x + yCount * y);
    // cout << xCount << " " << yCount << " " << answer << endl;
  }

  cout << answer << endl;
}

int main() {

  // USACO

  freopen("pails.in", "r", stdin);
  freopen("pails.out", "w", stdout);
  tc();

  // CF
  /*
  cin >> n;
  while (n--) {
    tc();
  }
  */
  return 0;
}
