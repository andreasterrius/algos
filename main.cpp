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
  ListNode *addTwoNumbers(ListNode *l1, ListNode *l2) {
    ListNode *ans = new ListNode(-1);
    ListNode *curr = ans;
    int carry = 0;
    while (l1 != nullptr || l2 != nullptr) {

      int l1val = l1 != nullptr ? l1->val : 0;
      int l2val = l2 != nullptr ? l2->val : 0;
      int sum = l1val + l2val + carry;
      carry = sum / 10;
      sum = sum % 10;

      curr->next = new ListNode(sum);
      curr = curr->next;
      if (l1 != nullptr)
        l1 = l1->next;
      if (l2 != nullptr)
        l2 = l2->next;
    }
    if (carry == 1) {
      curr->next = new ListNode(carry);
    }
    return ans->next;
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
