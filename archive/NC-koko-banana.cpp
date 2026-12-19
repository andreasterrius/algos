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

bool canFinish(vector<int> &piles, int h, int k) {
  //
  ull hours = 0;
  for (int p : piles) {
    hours += p / k;
    if (p % k != 0) {
      hours++;
    }
  }
  return hours <= h;
}

int bs(vector<int> &piles, int h) {
  int lo = 1, hi = *max_element(piles.begin(), piles.end());
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (canFinish(piles, h, mid))
      hi = mid;
    else
      lo = mid + 1;
  }
  return lo;
}

class Solution {
public:
  int minEatingSpeed(vector<int> &piles, int h) { return bs(piles, h); }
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
