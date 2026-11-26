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

// 2290B
void tc() {
  int n, k;
  cin >> n >> k;

  ull ans = 0;

  vector<ull> arr;
  vector<ull> prefix;
  unordered_map<int, int> remC;
  arr.push_back(0);
  prefix.push_back(0);
  for (int i = 0; i < n; ++i) {
    int a;
    cin >> a;
    arr.push_back(a);
    prefix.push_back(prefix.back() + a);
  }

  for (int i = k + 1; i <= n; ++i) {
    int left = i - k - 1;
    int right = i;

    // keep the count of the left rem
    int rem = prefix[left] % k;
    remC[rem] += 1;

    // find how many matching rem is in the map
    int rightRem = prefix[right] % k;
    ans += remC[rightRem];

    // for (auto &[k, v] : remC) {
    //   cout << "remC: " << k << ":" << v << "|";
    // }
    // cout << endl;
  }

  cout << ans << endl;
}

// 0 1 2 3 4 5
// 0 2 1 3 1 4
// 0 2 3 6 7 11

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

  return 0;
}

// 1 2 3 6 12 24 48
