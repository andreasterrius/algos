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

// 2276D
void tc() {
  int n, m;
  cin >> n >> m;

  vector<vector<int>> graph(n + 1, vector<int>());
  for (int i = 0; i < m; ++i) {
    int a, b;
    cin >> a >> b;
    graph[a].push_back(b);
    graph[b].push_back(a);
  }

  for (int i = 1; i < n + 1; ++i) {
    if (graph[i].size() == 0) {
      // isolated vertex
      cout << "Brain Melt" << endl;
      return;
    }
    // a star with 3 degree
    else if (graph[i].size() == n - 1 && graph[i].size() == m) {
      cout << "2" << endl;
      return;
    }
  }

  cout << "Many" << endl;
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
