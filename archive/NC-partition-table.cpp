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

#define END ('z' + 1)
#define TEMP ('z' + 2)

class Solution {
public:
  vector<int> partitionLabels(string s) {
    if (s.size() == 0)
      return {};

    vector<int> ans;
    unordered_map<char, int> rightMost;
    for (int i = 0; i < s.size(); ++i) {
      // not found
      rightMost[s[i]] = max(i, rightMost[s[i]]);
    }

    int right = -1;
    int count = 1;
    for (int i = 0; i < s.size(); ++i) {
      int left = i;
      right = max(right, rightMost[s[i]]);
      if (right == left) {
        ans.push_back(count);
        count = 1;
        right = -1;
      } else {
        count++;
      }
    }
    return ans;
  }
};

// aabaacadef
// 0123456

// dabcb
// aaaaa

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
