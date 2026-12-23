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

  bool bsr(vector<int> &m, int target) {
    int lo = 0, hi = m.size() - 1;
    while (lo <= hi) {
      int mid = lo + (hi - lo) / 2;
      if (m[mid] == target) {
        return true;
      } else if (m[mid] < target) {
        lo = mid + 1;
      } else {
        hi = mid - 1;
      }
    }
    return false;
  }

  bool bsc(vector<vector<int>> &m, int target) {
    int lo = 0, hi = m.size() - 1;
    while (lo <= hi) {
      int mid = lo + (hi - lo) / 2;
      if (m[mid][0] <= target) {
        lo = mid + 1;
      } else {
        hi = mid - 1;
      }
    }
    if (hi >= 0 && hi < m.size()) {
      return bsr(m[hi], target);
    }
    return false;
  }

  // 1 5 8 9 20
  // t = 10

public:
  bool searchMatrix(vector<vector<int>> &matrix, int target) {
    // brute force: O(n*m)
    // binary search the column first, then the row
    // O log(n) * log(m)
    return bsc(matrix, target);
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
