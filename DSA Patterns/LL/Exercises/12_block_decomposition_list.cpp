/*
=============================================================================
  BLOCK DECOMPOSITION ON LINKED LIST (Sqrt Decomposition)
=============================================================================
  INTUITION:
  For a linked list of n elements, accessing the k-th element is O(n).
  Block Decomposition groups nodes into blocks of size ~sqrt(n).
  A "jump array" stores a pointer to the START of each block.

  To access index k:
    - Jump to block[k / blockSize] in O(1).
    - Walk at most blockSize steps within that block.
    - Total: O(sqrt(n)) per access instead of O(n).

  Think of a book with chapters. Instead of reading from page 1 to find
  page 500, you first jump to the right chapter, then scan within it.

  Build:  TC: O(n), SC: O(sqrt(n)) for jump table
  Access: TC: O(sqrt(n)), SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct BlockNode {
    int data;
    BlockNode* next;
    BlockNode(int val) : data(val), next(nullptr) {}
};

struct BlockDecomposedList {
    BlockNode* head;
    int n;
    int blockSize;
    vector<BlockNode*> jumpTable;  // jumpTable[i] = start of block i

    BlockDecomposedList() : head(nullptr), n(0), blockSize(1) {}

    void build(vector<int>& arr) {
        n = arr.size();
        blockSize = max(1, (int)sqrt(n));
        BlockNode dummy(0);
        BlockNode* cur = &dummy;
        jumpTable.clear();
        for (int i = 0; i < n; i++) {
            cur->next = new BlockNode(arr[i]);
            cur = cur->next;
            if (i % blockSize == 0)
                jumpTable.push_back(cur);  // record block start
        }
        head = dummy.next;
    }

    // Get value at index k: O(sqrt(n))
    int get(int k) {
        if (k >= n) return -1;
        int blockIdx = k / blockSize;
        int offset   = k % blockSize;
        BlockNode* cur = jumpTable[blockIdx];
        for (int i = 0; i < offset; i++) cur = cur->next;
        return cur->data;
    }

    // Update value at index k: O(sqrt(n))
    void update(int k, int val) {
        if (k >= n) return;
        int blockIdx = k / blockSize;
        int offset   = k % blockSize;
        BlockNode* cur = jumpTable[blockIdx];
        for (int i = 0; i < offset; i++) cur = cur->next;
        cur->data = val;
    }

    // Rebuild jump table after structural changes: O(n)
    void rebuildJumpTable() {
        jumpTable.clear();
        BlockNode* cur = head;
        int i = 0;
        while (cur) {
            if (i % blockSize == 0) jumpTable.push_back(cur);
            cur = cur->next;
            i++;
        }
    }

    void print() {
        BlockNode* cur = head;
        int i = 0;
        while (cur) {
            if (i % blockSize == 0) cout << "[Block " << i/blockSize << ": ";
            cout << cur->data;
            if (i % blockSize != blockSize - 1 && cur->next) cout << " ";
            else cout << "] ";
            cur = cur->next;
            i++;
        }
        cout << "\n";
    }
};

int main() {
    vector<int> arr = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

    BlockDecomposedList bl;
    bl.build(arr);

    cout << "===== Block Decomposed List (n=10, blockSize=" << bl.blockSize << ") =====\n";
    bl.print();
    cout << "Jump table has " << bl.jumpTable.size() << " entries\n\n";

    cout << "===== Random Access (O(sqrt(n)) each) =====\n";
    for (int k : {0, 1, 3, 5, 7, 9}) {
        cout << "get(" << k << ") = " << bl.get(k) << "\n";
    }

    cout << "\n===== Update =====\n";
    bl.update(4, 555);
    cout << "After update(4, 555): ";
    bl.print();
    cout << "get(4) = " << bl.get(4) << "\n";

    cout << "\n===== Comparison: Linear vs Block =====\n";
    cout << "Without blocks: accessing index " << arr.size()-1 << " takes " << arr.size() << " steps\n";
    cout << "With blocks   : accessing index " << arr.size()-1 << " takes ~" << bl.blockSize << " steps\n";

    return 0;
}
