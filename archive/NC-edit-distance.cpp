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

class Solution {
public:
  // h o r s e     r o s
  // i             j
  // deletion = i++
  // addition = j++
  // replace = i++ j++
  // equal = i++, j++ without cost

  // ""       a b c
  // i        j
  int dp[101][101];

  int dfs(string &word1, string &word2, int i, int j) {
    if (i == word1.size())
      return word2.size() - j;
    if (j == word2.size())
      return word1.size() - i;
    if (dp[i][j] != -1) {
      return dp[i][j];
    }
    if (word1[i] == word2[j]) {
      int eq = dp[i][j] = dfs(word1, word2, i + 1, j + 1);
      return eq;
    }

    int add = dfs(word1, word2, i, j + 1);
    int del = dfs(word1, word2, i + 1, j);
    int repl = dfs(word1, word2, i + 1, j + 1);

    dp[i][j] = min({del, add, repl}) + 1;
    return dp[i][j];
  }

  int minDistance(string word1, string word2) {
    for (int i = 0; i < word1.size(); ++i) {
      for (int j = 0; j < word2.size(); ++j) {
        dp[i][j] = -1;
      }
    }
    return dfs(word1, word2, 0, 0);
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

  // LC

  return 0;
}

// 1 2 3 6 12 24 48
