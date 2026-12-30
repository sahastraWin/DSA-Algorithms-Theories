/*
 * String Rotation
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isRotation(string s, string t) {
    if (s.size() != t.size()) return false;
    string doubled = s + s;
    return doubled.find(t) != string::npos;
}
// "abcde" rotated by 2 = "cdeab"
// "abcdeabcde".find("cdeab") != npos → true ✅

int main() {
    assert(isRotation("abcde", "cdeab") && !isRotation("abcde", "abced"));
    cout << "String Rotation: all checks passed\n";
    return 0;
}
