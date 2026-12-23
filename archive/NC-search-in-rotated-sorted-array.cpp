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
  int bs_split(vector<int> &nums) {
    int lo = 0;
    int hi = nums.size() - 1;
    while (lo <= hi) {
      int mid = lo + (hi - lo) / 2;
      if (nums[mid] > nums.back()) {
        lo = mid + 1;
      } else {
        hi = mid - 1;
      }
    }
    return lo;
  }

  int bs(vector<int> &nums, int l, int r, int target) {
    int lo = l;
    int hi = r - 1;
    while (lo <= hi) {
      int mid = lo + (hi - lo) / 2;
      if (nums[mid] == target) {
        return mid;
      } else if (nums[mid] < target) {
        lo = mid + 1;
      } else {
        hi = mid - 1;
      }
    }
    return -1;
  }

  int search(vector<int> &nums, int target) {
    int sep = bs_split(nums);
    int l = bs(nums, 0, sep, target);
    int r = bs(nums, sep, nums.size(), target);
    cout << sep << endl;
    if (l != -1)
      return l;
    if (r != -1)
      return r;
    return -1;
  }
};

// 3 4 5 6 1 2, t = 3
// T F F F T T
//  can I find the split, then binary search 2 separate place after?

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
