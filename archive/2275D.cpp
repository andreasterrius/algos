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

// -1 means not possible
ll minimumK(ll a, ll b, ll c) {
  if (a == b && b == c) {
    return -1;
  }
  if (a > b || b > c || a > c) {
    return 0;
  }
  return min(b - a + 1, min(c - b + 1, c - a + 1));
}

typedef ll sum_t;
typedef ll cost_t;

// 2275D
void tc() {
  int n;
  ll k;
  cin >> n >> k;

  vector<pair<sum_t, cost_t>> container;

  for (int i = 0; i < n; ++i) {
    ll a, b, c;
    cin >> a >> b >> c;
    ll cost = minimumK(a, b, c) * 2;
    ll sum = a + b + c;
    container.push_back({sum, cost});
  }
  std::sort(container.begin(), container.end());

  int lookAhead = 1;
  int carryCost = 1;
  for (auto &[sum, cost] : container) {
    // not possible to bump this triplet
    if (cost == -2) {
      cout << sum << endl;
      return;
    }
    // not enough energy to bump this triplet (to make it good)
    else if (k - cost <= 0) {
      cout << sum << endl;
      return;
    }
    k -= cost;
    ll targetSum = LONG_LONG_MAX;
    if (lookAhead < container.size()) {
      targetSum = container[lookAhead].first;
    }
    ll carryStep = k / carryCost;
    if (sum + carryStep < targetSum) {
      cout << sum + carryStep << endl;
      return;
    }
    k = k - (carryCost * (targetSum - sum));

    carryCost++;
    lookAhead++;
  }
}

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
