/*
 * Word Search in Grid - Trie Optimization
 * Theory code from the "Tries" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* children[26];
    string word;   // non-empty when a complete word ends here
    TrieNode() : word("") {
        for (int i = 0; i < 26; i++) children[i] = nullptr;
    }
};

vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
    // Build Trie from word list
    TrieNode* root = new TrieNode();
    for (string& w : words) {
        TrieNode* curr = root;
        for (char c : w) {
            int idx = c - 'a';
            if (!curr->children[idx])
                curr->children[idx] = new TrieNode();
            curr = curr->children[idx];
        }
        curr->word = w;   // store complete word at terminal node
    }

    int rows = board.size(), cols = board[0].size();
    vector<string> result;
    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    function<void(int, int, TrieNode*)> dfs = [&](int r, int c, TrieNode* node) {
        char ch = board[r][c];
        if (ch == '#') return;         // visited marker
        int idx = ch - 'a';
        TrieNode* next = node->children[idx];
        if (!next) return;             // no word with this prefix

        if (!next->word.empty()) {
            result.push_back(next->word);
            next->word = "";           // avoid duplicates
        }

        board[r][c] = '#';             // mark visited
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols)
                dfs(nr, nc, next);
        }
        board[r][c] = ch;              // restore
    };

    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            dfs(r, c, root);

    return result;
}

int main() {
    vector<vector<char>> b = {{'o', 'a', 'a', 'n'}, {'e', 't', 'a', 'e'}, {'i', 'h', 'k', 'r'}, {'i', 'f', 'l', 'v'}};
    vector<string> w = {"oath", "pea", "eat", "rain"};
    auto r = findWords(b, w);
    sort(r.begin(), r.end());
    assert((r == vector<string>{"eat", "oath"}));
    cout << "Word Search in Grid: all checks passed\n";
    return 0;
}
