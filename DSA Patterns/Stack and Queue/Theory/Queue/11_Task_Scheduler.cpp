/*
 * Task Scheduler - Queue-Based Simulation
 * Theory code from the "Queue" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int leastInterval(vector<char>& tasks, int n) {
    // Count task frequencies
    unordered_map<char, int> freq;
    for (char t : tasks) freq[t]++;

    // Max-heap to always pick most frequent task
    priority_queue<int> maxPQ;
    for (auto& [c, f] : freq) maxPQ.push(f);

    // Queue tracks (remaining_count, available_at_time)
    queue<pair<int,int>> cooldown;
    int time = 0;

    while (!maxPQ.empty() || !cooldown.empty()) {
        time++;

        if (!maxPQ.empty()) {
            int cnt = maxPQ.top() - 1;  // execute most frequent task
            maxPQ.pop();
            if (cnt > 0)
                cooldown.push({cnt, time + n});  // available after cooldown
        }

        // Release tasks whose cooldown has expired
        if (!cooldown.empty() && cooldown.front().second == time) {
            maxPQ.push(cooldown.front().first);
            cooldown.pop();
        }
    }

    return time;
}

int main() {
    vector<char> t = {'A', 'A', 'A', 'B', 'B', 'B'};
    assert(leastInterval(t, 2) == 8);
    cout << "Task Scheduler: all checks passed\n";
    return 0;
}
