/*
=============================================================================
QUESTION:
    Implement a Queue demonstrating the FIFO (First-In-First-Out) principle.
    Support: enqueue(x), dequeue(), front(), isEmpty(), size().
    Apply it to:
    1. Generate binary numbers from 1 to n using a queue
    2. First non-repeating character in a stream
    3. Josephus problem (eliminate every k-th person)

INTUITION:
    FIFO means the FIRST element enqueued is the FIRST to be dequeued.
    Think of a queue at a ticket counter — the person who arrived first
    gets served first.

    IMPLEMENTATION:
      Use deque<T> or a linked-list approach.
      enqueue(x)  → push to BACK
      dequeue()   → pop from FRONT
      front()     → peek at FRONT

    GENERATE BINARY NUMBERS 1..n:
      Start with "1" in queue.
      Each step: pop front (current binary string), print it.
      Enqueue: current + "0" and current + "1".
      Queue BFS-style generates 1, 10, 11, 100, 101, ... in order.

    FIRST NON-REPEATING IN STREAM:
      Use a queue to store characters in the order they arrived.
      Use a frequency map. For each new character:
        Increment its frequency.
        Trim the FRONT of queue (FIFO) — remove characters whose freq > 1.
        Front of queue = first non-repeating character.

    JOSEPHUS PROBLEM:
      n people in a circle, every k-th is eliminated.
      Use queue: after processing k-1 people, the k-th is eliminated.
      Rotate (k-1) people from front to back, then dequeue the k-th.

TC: enqueue/dequeue/front → O(1) | Binary gen → O(n) | Josephus → O(n*k)
SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Custom FIFO Queue
template<typename T>
struct Queue {
    deque<T> data;

    void   enqueue(T x) { data.push_back(x); }
    void   dequeue()    { data.pop_front(); }
    T      front()      { return data.front(); }
    T      back()       { return data.back(); }
    bool   isEmpty()    { return data.empty(); }
    int    size()       { return (int)data.size(); }
};

// 1. Generate binary numbers 1 to n
vector<string> generateBinary(int n) {
    queue<string> q;
    q.push("1");
    vector<string> result;

    for (int i = 0; i < n; i++) {
        string front = q.front(); q.pop();
        result.push_back(front);
        q.push(front + "0");
        q.push(front + "1");
    }
    return result;
}

// 2. First non-repeating character in a stream
// Returns the first non-repeating char after each character of stream
string firstNonRepeating(const string& stream) {
    queue<char> q;
    map<char, int> freq;
    string result = "";

    for (int i = 0; i < (int)stream.size(); i++) {
        char c = stream[i];
        freq[c]++;
        q.push(c);

        // Remove front if it has appeared more than once
        while (!q.empty() && freq[q.front()] > 1)
            q.pop();

        result += (q.empty() ? '#' : q.front());
    }
    return result;
}

// 3. Josephus Problem — find the survivor
// n people (0-indexed 0..n-1), every k-th person eliminated
int josephus(int n, int k) {
    queue<int> q;
    for (int i = 0; i < n; i++) q.push(i);

    while (q.size() > 1) {
        // Rotate k-1 people to the back
        for (int i = 0; i < k - 1; i++) {
            q.push(q.front());
            q.pop();
        }
        // Eliminate k-th person
        q.pop();
    }
    return q.front();
}

// 4. Task scheduling using FIFO queue (CPU round-robin)
// Each task has [name, burst_time]. Simulate round-robin with quantum q
void roundRobin(vector<pair<string,int>>& tasks, int quantum) {
    queue<pair<string,int>> q;
    for (auto& t : tasks) q.push(t);
    int time = 0;
    cout << "  Round-Robin (quantum=" << quantum << "):\n";

    while (!q.empty()) {
        auto [name, burst] = q.front(); q.pop();
        int run = min(burst, quantum);
        time += run;
        burst -= run;
        cout << "    t=" << time << ": ran " << name << " for " << run << "ms";
        if (burst > 0) {
            cout << " (remaining=" << burst << "ms, re-queued)";
            q.push({name, burst});
        } else {
            cout << " [DONE]";
        }
        cout << "\n";
    }
}

int main() {
    cout << "=== FIFO Queue Demo ===\n";
    Queue<int> q;
    for (int i = 1; i <= 5; i++) { q.enqueue(i); cout << "enqueue(" << i << ")\n"; }
    cout << "front = " << q.front() << "\n";
    while (!q.isEmpty()) { cout << "dequeue → " << q.front() << "\n"; q.dequeue(); }

    cout << "\n=== Generate Binary Numbers 1..10 ===\n";
    auto bins = generateBinary(10);
    cout << "  ";
    for (const string& s : bins) cout << s << " ";
    cout << "\n";

    cout << "\n=== First Non-Repeating in Stream ===\n";
    vector<string> streams = {"aabcc", "aabc", "abcabc"};
    for (const string& s : streams)
        cout << "  stream=\"" << s << "\" → " << firstNonRepeating(s) << "\n";
    // aabcc → a a b b b (# means none)
    // aabc  → a # b b

    cout << "\n=== Josephus Problem ===\n";
    cout << "  n=5, k=2 → survivor is person " << josephus(5, 2) << "\n";  // 2
    cout << "  n=7, k=3 → survivor is person " << josephus(7, 3) << "\n";  // 3
    cout << "  n=6, k=1 → survivor is person " << josephus(6, 1) << "\n";  // 5

    cout << "\n=== Round-Robin Scheduling ===\n";
    vector<pair<string,int>> tasks = {{"P1",10},{"P2",5},{"P3",8}};
    roundRobin(tasks, 4);

    return 0;
}
