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

class Trie {
  class Node {
  public:
    Node *next[28] = {};
    char val;
  };

  Node *root;

public:
  Trie() { root = new Node(); }

  void insert(string word) {
    word.push_back(END);
    Node *curr = root;
    for (int i = 0; i < word.size(); ++i) {
      int idx = word[i] - 'a';
      if (curr->next[idx] == nullptr) {
        curr->next[idx] = new Node();
      }
      curr = curr->next[idx];
    }
  }

  bool search(string word) {
    word.push_back(END);
    Node *curr = root;
    for (int i = 0; i < word.size(); ++i) {
      int idx = word[i] - 'a';
      if (curr->next[idx] == nullptr)
        return false;
      curr = curr->next[idx];
    }

    return true;
  }

  bool startsWith(string prefix) {
    Node *curr = root;
    for (int i = 0; i < prefix.size(); ++i) {
      int idx = prefix[i] - 'a';
      if (curr->next[idx] == nullptr)
        return false;
      curr = curr->next[idx];
    }

    return true;
  }
};

void tc() {}

int main() {

  // USACO
  // freopen("gymnastics.in", "r", stdin);
  // freopen("gymnastics.out", "w", stdout);
  // tc();

  // CF
  // int n;
  // cin >> n;
  // while (n--) {
  //   tc();
  // }
  //

  // LC
  Trie t;
  t.insert("akasha");
  t.insert("pitlord");
  t.insert("pitman");
  t.insert("akashi");

  cout << t.search("akasha");
  cout << t.search("pitman");
  cout << t.startsWith("aka");
  cout << t.startsWith("busta");

  cout << t.search("akasho");

  return 0;
}

// 1 2 3 6 12 24 48
