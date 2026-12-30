/*
 * Implement Queue - First Non-Repeating Character in Stream
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// For a stream of characters, at each step find the first
// character that hasn't repeated yet

vector<char> firstNonRepeating(string stream) {
    queue<char> q;               // maintains candidates in order
    unordered_map<char,int> freq;
    vector<char> result;

    for (char c : stream) {
        freq[c]++;
        q.push(c);

        // Remove front elements that are now repeating
        while (!q.empty() && freq[q.front()] > 1)
            q.pop();

        result.push_back(q.empty() ? '#' : q.front());
    }

    return result;
}
// stream = "aababc"
// result = ['a', '#', 'b', 'b', '#', 'c']
// 'a' → freq a=1 → q=[a]      → 'a'
// 'a' → freq a=2 → a removed  → '#'
// 'b' → freq b=1 → q=[b]      → 'b'
// 'a' → freq a=3 → q=[b,a]    → 'b'
// 'b' → freq b=2 → both removed → '#'
// 'c' → freq c=1 → q=[c]      → 'c'

int main() {
    assert((firstNonRepeating("aababc") == vector<char>{'a', '#', 'b', 'b', '#', 'c'}));
    cout << "Implement Queue: all checks passed\n";
    return 0;
}
