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

class Solution {
public:
  bool f = false;
  int dp[10001] = {};

  int coinChange(vector<int> &coins, int amount) {
    for (int i = 0; i < 10001; ++i) {
      dp[i] = amount + 1;
    }
    dp[0] = 0;
    // dp[1] = -1 or 1
    // dp[2] = min memo[2-coin[i]] or -1 or 1 (coin exist)
    // dp[3] = min memo[3-coin[i]] or -1 or 1 (coin exist)
    // dp[4] = min memo[4-coin[i]] or -1 or 1 (coin exist)
    // all the way up to dp[amount]

    for (int i = 1; i <= amount; ++i) {
      for (auto c : coins) {
        int leftOver = i - c;
        if (i - c < 0)
          continue;
        dp[i] = min(dp[i], dp[leftOver] + 1);
      }
    }
    if (dp[amount] > amount) {
      return -1;
    }
    return dp[amount];
  }
};

// t=3
// 1 2 3
// 1 1 1 (3)
// 1 1 2 (ff)
// 1 1 3 (ff)
// 1 2 (2)
// 1 3 (ff)
// 2 2 (ff)
// 2 3 (ff)
// 3 (1)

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
