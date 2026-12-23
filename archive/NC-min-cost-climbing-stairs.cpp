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

// https://neetcode.io/problems/min-cost-climbing-stairs/question?list=neetcode150
class Solution {
public:
  int minCostClimbingStairs(vector<int> &cost) {
    cost.push_back(0);
    vector<int> dp(cost);
    for (int i = 2; i < dp.size(); ++i) {
      dp[i] = min(dp[i - 1], dp[i - 2]) + cost[i];
    }
    return dp.back();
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

  Solution S;
  vector<int> numbers{1, 2, 3, 4};
  S.twoSum(numbers, 3);

  // LC

  return 0;
}

// 1 2 3 6 12 24 48
