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
  vector<int> minInterval(vector<vector<int>> &intervals,
                          vector<int> &queries) {
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    vector<pair<int, int>> q;
    for (int i = 0; i < queries.size(); ++i) {
      q.push_back({queries[i], i});
    }
    sort(q.begin(), q.end());
    sort(intervals.begin(), intervals.end());

    unordered_map<int, int> answerMap;

    int curr = 0;
    for (int i = 0; i < q.size(); ++i) {
      auto [query, oriIndex] = q[i];
      while (curr < intervals.size() && query >= intervals[curr][0]) {
        pq.push(
            {intervals[curr][1] - intervals[curr][0] + 1, intervals[curr][1]});
        curr++;
      }
      while (!pq.empty() && query > pq.top().second) {
        pq.pop();
      }
      if (!pq.empty()) {
        auto [size, start] = pq.top();
        answerMap[oriIndex] = size;
      } else {
        answerMap[oriIndex] = -1;
      }
    }

    vector<int> ans;
    for (int i = 0; i < queries.size(); ++i) {
      ans.push_back(answerMap[i]);
    }
    return ans;
  }
};
// intervals: [1,1][3,8][4,4][5,8]
// queries: [7,4]
// q: [{4,0}, {7,1}] //sorted, index second
// answerMap: {}
// walkthru
// query: 4
//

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
  Solution S;
  auto intervals = vector<vector<int>>{{1, 1}, {3, 8}, {4, 4}, {5, 8}};
  vector<int> queries = {7, 4};
  auto ans = S.minInterval(intervals, queries);
  debuglist(ans);

  return 0;
}

// 1 2 3 6 12 24 48
