/*
 * Bucket Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void bucketSort(vector<float>& a) {
    int n=a.size();
    vector<vector<float>> buckets(n);
    for(float x : a) buckets[(int)(n*x)].push_back(x);
    for(auto& b : buckets) sort(b.begin(), b.end()); // insertion sort inside
    int i=0;
    for(auto& b : buckets) for(float x : b) a[i++]=x;
}

int main() {
    vector<float> a = {0.42f, 0.32f, 0.75f, 0.12f, 0.99f};
    bucketSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Bucket Sort: all checks passed\n";
    return 0;
}
