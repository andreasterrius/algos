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

// 2277A - Subset Selecting
void tc() {
  int n, k;
  cin >> n >> k;

  vector<int> arr;

  for (int i = 0; i < n; ++i) {
    int d;
    cin >> d;
    arr.push_back(d);
  }
  sort(arr.begin(), arr.end());
  arr.push_back(-1);
  unordered_set<int> maxInSet;

  bool ok = true;
  int buffer = 0;
  int curr = arr[0];
  for (int i = 0; i < n; ++i) {
    buffer++;
    // cout << i << " " << buffer << endl;
    if (arr[i + 1] != curr) {
      buffer -= k;

      if (buffer < 0) {
        // rip
      } else {
        maxInSet.insert(curr);
        // cout << "in " << curr << endl;

        curr = arr[i + 1];
      }
    }
  }

  for (int i = 0; i <= arr[arr.size() - 2] + 1; ++i) {
    if (maxInSet.find(i) == maxInSet.end()) {
      // doesnt exist
      cout << i << endl;
      break;
    }
  }
}

// 0 0 0 0 1 2
// 0 1 2 3 4 5 6

int main() {

  // USACO
  // freopen("diamond.in", "r", stdin);
  // freopen("diamond.out", "w", stdout);
  // tc();

  // CF
  int n;
  cin >> n;
  while (n--) {
    tc();
  }

  return 0;
}
