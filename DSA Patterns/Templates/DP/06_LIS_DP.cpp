/*
 * ============================================================
 * QUESTION: Longest Increasing Subsequence (LIS)
 * ============================================================
 * Given an array nums of n integers, find the LENGTH of the
 * LONGEST STRICTLY INCREASING SUBSEQUENCE.
 *
 * Example:
 *   nums = [10, 9, 2, 5, 3, 7, 101, 18]
 *   Output: 4  (LIS = [2, 3, 7, 101])
 *
 *   nums = [0, 1, 0, 3, 2, 3]
 *   Output: 4  (LIS = [0, 1, 2, 3])
 *
 * ============================================================
 * INTUITION (How to Think - Patience Sorting):
 * ============================================================
 * - Maintain a 'tails' array where:
 *     tails[i] = SMALLEST possible tail element of all increasing
 *                subsequences of length (i+1) seen so far.
 *
 * - For each element x in nums:
 *   CASE 1: x > tails.back()
 *     x extends the longest current subsequence. Append x.
 *     → tails.push_back(x)
 *
 *   CASE 2: x <= some element in tails
 *     Find the FIRST element in tails that is >= x (lower_bound).
 *     Replace it with x. This doesn't destroy existing subsequences,
 *     it just records that a subsequence of that length CAN end with
 *     a smaller value x — making future extensions easier.
 *     → *it = x
 *
 * - 'tails' is always sorted in increasing order (invariant).
 *   So binary search works perfectly here.
 *
 * - Length of 'tails' at the end = LIS length.
 *   (Note: tails itself is NOT the actual LIS, just the length is correct!)
 *
 * - For NON-DECREASING LIS: replace lower_bound with upper_bound.
 *
 * ============================================================
 * TC: O(n log n)  — n elements, each doing O(log n) binary search
 * SC: O(n)        — tails array of at most n elements
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; i++)
        cin >> nums[i];

    vector<int> tails; // tails[i] = smallest tail of IS of length i+1

    for (int i = 0; i < n; i++)
    {
        // Find first element in tails >= nums[i] (strictly increasing LIS)
        auto it = lower_bound(tails.begin(), tails.end(), nums[i]);

        if (it == tails.end())
        {
            // nums[i] is larger than all tails → extend LIS length
            tails.push_back(nums[i]);
        }
        else
        {
            // Replace to record a smaller possible tail for same length
            *it = nums[i];
        }
    }

    cout << (int)tails.size() << "\n";
    return 0;
}

/*
 * BONUS: To also RECONSTRUCT the actual LIS, use the O(n log n) approach
 * with a parent[] array and track which element replaced which.
 * See: track index of each tails[k] and store predecessor[i].
 */
