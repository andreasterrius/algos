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

// BOTTOM UP SOLUTION
class Solution {
public:
  vector<vector<int>> dp;
  int numDistinct(string s, string t) {
    dp = vector<vector<int>>(1001, vector<int>(1001, 0));

    // base case
    for (int right = 0; right < s.size(); ++right) {
      if (t.back() == s[right]) {
        dp[t.size() - 1][right] = 1;
      }
    }

    // fill dp table
    for (int bot = t.size() - 2; bot >= 0; bot--) {
      unsigned int runningSum = 0;
      for (int right = s.size() - 1; right >= 0; right--) {
        if (s[right] == t[bot]) {
          dp[bot][right] = runningSum;
        }
        runningSum += dp[bot + 1][right];
      }
    }
    for (int bot = 0; bot < t.size(); ++bot) {
      for (int right = 0; right < s.size(); ++right) {
        cout << dp[bot][right] << " ";
      }
      cout << endl;
    }
    unsigned int ans = 0;
    for (int right = 0; right < s.size(); ++right) {
      ans += dp[0][right];
    }
    return ans;
  }
  // x c a a a t
  // c 3
  // a   1 1 1
  // t         1

  // x c a c t
  // c 1
  // a   1
  // t       1

  // [] x x y x y
  //  x 2  2   1
  //  y     1   1
};

/// TOP DOWN SOLUTION
class Solution {
public:
  vector<vector<int>> dp;
  int dfs(string &s, string &t, int left, int right) {
    if (right == t.size()) {
      dp[left][right] = 1;
      return 1;
    }
    if (left == s.size()) {
      dp[left][right] = 0;
      return 0;
    }
    if (dp[left][right] != -1) {
      return dp[left][right];
    }
    int ans = dfs(s, t, left + 1, right); // skip
    if (s[left] == t[right]) {
      ans += dfs(s, t, left + 1, right + 1); // take
    }

    dp[left][right] = ans;
    return ans;
  }
  // caaat
  // cat
  // c -> a1 a2 a3 t0
  // a1

  int numDistinct(string s, string t) {
    dp = vector<vector<int>>(1001, vector<int>(1001, -1));
    int ans = 0;
    ans += dfs(s, t, 0, 0);
    return ans;
  }
};

// order matters
//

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
