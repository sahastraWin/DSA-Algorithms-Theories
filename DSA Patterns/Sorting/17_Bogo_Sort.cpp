/*
 * Bogo Sort
 * Theory code from the "Sorting Algorithms" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

void bogoSort(vector<int>& a) {
    while(!is_sorted(a.begin(), a.end()))
        shuffle(a.begin(), a.end(), mt19937{random_device{}()});
}

int main() {
    vector<int> a = {3, 1, 2};
    bogoSort(a);
    assert(is_sorted(a.begin(), a.end()));
    cout << "Bogo Sort: all checks passed\n";
    return 0;
}
