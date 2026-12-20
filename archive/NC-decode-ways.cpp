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
  }                                                                            \
  that means
#define MODL 1000000007

class Solution {
public:
  int dp[101] = {};

  int bt(string &s, int curr) {
    if (curr >= s.size()) {
      dp[curr] = 1;
      return 1;
    }
    if (s[curr] == '0') {
      dp[curr] = 0;
      return 0;
    }
    if (dp[curr] != -1)
      return dp[curr];
    int a = 0;
    if (curr + 1 < s.size() && (s[curr] == '1') ||
        (s[curr] == '2' && s[curr + 1] >= '0' && s[curr + 1] <= '6')) {
      a = bt(s, curr + 2);
    }
    int d = a + bt(s, curr + 1);
    dp[curr] = d;
    return d;
  }

  int numDecodings(string s) {
    for (int i = 0; i < 101; ++i) {
      dp[i] = -1;
    }
    return bt(s, 0);
  }
};

// 101
// 1 1
// 10 1

// at every index we can decide whether to take 1 or take 2
// take 1 => always
// take 2 => when it starts with either 1 or 2

// 213
// 120

// n = 3
// A . . . A . . . A

void tc() {}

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

  return 0;
}

// 1 2 3 6 12 24 48
