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

#define END ('z' + 1)
#define TEMP ('z' + 2)

int bs(int target, vector<int> &nums) {
  int lo = 0, hi = nums.size() - 1;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (nums[mid] == target)
      return mid;
    else if (nums[mid] < target)
      lo = mid + 1;
    else
      hi = mid - 1;
  }
  return -1;
}

class Solution {
public:
  vector<int> twoSum(vector<int> &numbers, int target) {
    for (int i = 0; i < numbers.size(); ++i) {
      int curr = numbers[i];
      int toFind = target - curr;
      int idx = bs(toFind, numbers);
      // cout << curr << " " << toFind << " " << idx << endl;
      if (idx != -1 && idx != i) {
        return {min(i, idx) + 1, max(i, idx) + 1};
      }
    }
    return {-1};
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
