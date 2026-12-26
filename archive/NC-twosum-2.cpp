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

class TimeMap {
public:
  unordered_map<string, vector<pair<int, string>>> store;

  TimeMap() {}

  // 1 2 100 230, t: 70
  // T T F F
  //   h l

  // 1 2 100 230, t: 0
  // F F F   F
  //

  int bs(vector<pair<int, string>> &inner, int target) {
    int lo = 0, hi = inner.size() - 1;
    while (lo <= hi) {
      int mid = lo + (hi - lo) / 2;
      if (target >= inner[mid].first) {
        lo = mid + 1;
      } else {
        hi = mid - 1;
      }
    }
    return hi;
  }

  void set(string key, string value, int timestamp) {
    store[key].push_back({timestamp, value});
  }

  string get(string key, int timestamp) {
    if (store.find(key) == store.end()) {
      return "";
    }

    int k = bs(store[key], timestamp);
    if (k == -1)
      return "";
    return store[key][k].second;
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
