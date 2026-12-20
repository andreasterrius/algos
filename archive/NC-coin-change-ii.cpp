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

#define DP_LEN 10001
class Solution {
  int dp[101][DP_LEN] = {};

  // 1
  int dfs(int start, int amount, int curr, vector<int> &coins) {
    if (dp[start][curr] != -1) {
      return dp[start][curr];
    }
    if (curr == amount) {
      return 1;
    } else if (curr > amount) {
      return 0;
    }
    int ans = 0;
    for (int i = start; i < coins.size(); ++i) {
      ans += dfs(i, amount, curr + coins[i], coins);
    }
    dp[start][curr] = ans;
    return ans;
  }

public:
  int change(int amount, vector<int> &coins) {
    for (int j = 0; j < 101; ++j) {
      for (int i = 0; i < DP_LEN; ++i) {
        dp[j][i] = -1;
      }
    }
    // for(int i = 0; i < coins.size(); ++i) {
    //     dp[coins[i]] = i;
    // }

    return dfs(0, amount, 0, coins);
  }
};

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
