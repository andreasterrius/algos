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
  int lengthOfLIS(vector<int> &nums) {
    vector<int> dp(nums.size(), 1);
    int ans = 1;
    for (int i = nums.size() - 1; i >= 0; --i) {
      for (int j = i + 1; j < nums.size(); ++j) {
        if (nums[j] > nums[i]) {
          dp[i] = max(dp[i], dp[j] + 1);
          ans = max(ans, dp[i]);
        }
      }
    }
    return ans;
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
