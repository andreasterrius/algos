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

class Solution {
public:
  int leastInterval(vector<char> &tasks, int n) {
    vector<int> cnt(26, 0);
    for (auto t : tasks) {
      cnt[t - 'A']++;
    }
    int hidx = max_element(cnt.begin(), cnt.end()) - cnt.begin();
    int ties = 0;
    for (int i = 0; i < 26; ++i) {
      if (cnt[hidx] == cnt[i])
        ties++;
    }

    cnt[hidx]--;
    return max(cnt[hidx] * (n + 1) + ties, (int)tasks.size());
  }
};

// n = 3
// A . . . A . . . A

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
