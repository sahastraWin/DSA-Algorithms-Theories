/*
 * Assign Cookies - Simple Greedy
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int findContentChildren(vector<int>& greedFactor, vector<int>& cookieSize) {
    sort(greedFactor.begin(), greedFactor.end());
    sort(cookieSize.begin(), cookieSize.end());

    int child = 0, cookie = 0;

    while (child < (int)greedFactor.size() && cookie < (int)cookieSize.size()) {
        if (cookieSize[cookie] >= greedFactor[child])
            child++;   // this cookie satisfies this child
        cookie++;      // try next cookie regardless
    }

    return child;  // number of satisfied children
}
// greedFactor=[1,2,3], cookieSize=[1,1] → 1
// greedFactor=[1,2], cookieSize=[1,2,3] → 2

int main() {
    vector<int> g = {1, 2, 3}, s = {1, 1}, g2 = {1, 2}, s2 = {1, 2, 3};
    assert(findContentChildren(g, s) == 1 && findContentChildren(g2, s2) == 2);
    cout << "Assign Cookies: all checks passed\n";
    return 0;
}
