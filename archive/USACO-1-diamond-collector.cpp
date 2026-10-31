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

// USACO Bronze - Diamond Collector
void tc() {
  int n, k;
  cin >> n >> k;
  int arr[10001] = {0};
  int cumul[20001] = {0};
  for (int i = 1; i <= n; ++i) {
    int k;
    cin >> k;
    arr[k] += 1;
  }

  int answer = 0;
  for (int i = 1; i <= 10000; ++i) {
    cumul[i] = cumul[i - 1] + arr[i];
    int left = max(0, i - k - 1);
    answer = max(answer, cumul[i] - cumul[left]);
  }

  cout << answer;
}

// 1 => 2
// 3 => 1
// 4 => 1
// 6 => 1

int main() {

  // USACO

  freopen("diamond.in", "r", stdin);
  freopen("diamond.out", "w", stdout);
  tc();

  // CF
  /*
  cin >> n;
  while (n--) {
    tc();
  }
  */
  return 0;
}
