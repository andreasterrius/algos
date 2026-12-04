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
  struct Node {
    Node *next[28] = {};
    char val;
  };

  Node *root = new Node();

  void addWord(string &word) {
    Node *curr = root;
    for (int i = 0; i < word.size(); ++i) {
      char letter = word[i] - 'a';
      if (curr->next[letter] == nullptr) {
        curr->next[letter] = new Node();
        curr->next[letter]->val = letter;
      }
      curr = curr->next[letter];
    }

    if (curr->next[END - 'a'] == nullptr) {
      curr->next[END - 'a'] = new Node();
      curr->next[END - 'a']->val = END - 'a';
    }
  }

  /*
    // cat, cart, bat, bard
    root -> c -> a -> t
                   -> r -> t
            b -> a -> t
                   -> r -> d

   * */

public:
  unordered_set<string> answer;
  void dfs(int x, int y, vector<vector<char>> &board, string path, Node *curr) {
    char now = board[x][y];
    board[x][y] = TEMP;
    if (curr->val != END - 'a' && curr != root) {
      path += (curr->val + 'a');
    }
    if (curr->next[END - 'a'] != nullptr) {
      answer.insert(path);
    }

    // left
    if (x - 1 >= 0 && curr->next[board[x - 1][y] - 'a'] != nullptr) {
      dfs(x - 1, y, board, path, curr->next[board[x - 1][y] - 'a']);
    }
    // top
    if (y - 1 >= 0 && curr->next[board[x][y - 1] - 'a'] != nullptr) {
      dfs(x, y - 1, board, path, curr->next[board[x][y - 1] - 'a']);
    }
    // right
    if (x + 1 < board.size() && curr->next[board[x + 1][y] - 'a'] != nullptr) {
      dfs(x + 1, y, board, path, curr->next[board[x + 1][y] - 'a']);
    }
    // bottom
    if (y + 1 < board[x].size() &&
        curr->next[board[x][y + 1] - 'a'] != nullptr) {
      dfs(x, y + 1, board, path, curr->next[board[x][y + 1] - 'a']);
    }
    board[x][y] = now;
  }

  vector<string> findWords(vector<vector<char>> &board, vector<string> &words) {
    // build the trie first
    for (int i = 0; i < words.size(); ++i) {
      addWord(words[i]);
    }

    auto traversed = board;

    for (int i = 0; i < board.size(); ++i) {
      for (int j = 0; j < board[i].size(); ++j) {
        Node *curr = root->next[board[i][j] - 'a'];
        if (curr != nullptr) {
          dfs(i, j, board, "", curr);
        }
      }
    }

    return vector<string>(answer.begin(), answer.end());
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
