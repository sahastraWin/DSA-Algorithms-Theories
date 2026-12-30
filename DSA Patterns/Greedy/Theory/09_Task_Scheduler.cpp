/*
 * Task Scheduling - Greedy with Cooldown
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int leastInterval(vector<char>& tasks, int n) {
    int freq[26] = {0};
    for (char t : tasks) freq[t - 'A']++;

    sort(freq, freq + 26, greater<int>());
    int maxFreq = freq[0];

    // Count how many tasks have the maximum frequency
    int maxCount = 0;
    for (int i = 0; i < 26 && freq[i] == maxFreq; i++)
        maxCount++;

    // Formula: max(tasks.size(), (maxFreq-1)*(n+1) + maxCount)
    // (maxFreq-1)*(n+1): fill chunks of (n+1) for maxFreq-1 complete rounds
    // + maxCount: the last partial chunk
    int result = max((int)tasks.size(), (maxFreq - 1) * (n + 1) + maxCount);
    return result;
}
// tasks=['A','A','A','B','B','B'], n=2 → 8
// Arrangement: A B _ A B _ A B

int main() {
    vector<char> t = {'A', 'A', 'A', 'B', 'B', 'B'};
    assert(leastInterval(t, 2) == 8 && leastInterval(t, 0) == 6);
    cout << "Task Scheduling: all checks passed\n";
    return 0;
}
