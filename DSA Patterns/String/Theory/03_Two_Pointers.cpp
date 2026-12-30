/*
 * Two Pointers on Strings
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

bool isPalindrome(string s) {
    int lo = 0, hi = (int)s.size() - 1;
    while (lo < hi) {
        if (s[lo] != s[hi]) return false;
        lo++; hi--;
    }
    return true;
}

void reverse(string& s) {
    int lo = 0, hi = (int)s.size() - 1;
    while (lo < hi) {
        swap(s[lo], s[hi]);
        lo++; hi--;
    }
}

bool isPalindromeSkip(string s) {
    int lo = 0, hi = (int)s.size() - 1;
    while (lo < hi) {
        while (lo < hi && !isalnum(s[lo])) lo++;
        while (lo < hi && !isalnum(s[hi])) hi--;
        if (tolower(s[lo]) != tolower(s[hi])) return false;
        lo++; hi--;
    }
    return true;
}

string mergeSorted(string a, string b) {
    string result;
    int i = 0, j = 0;
    while (i < (int)a.size() && j < (int)b.size()) {
        if (a[i] <= b[j]) result += a[i++];
        else               result += b[j++];
    }
    while (i < (int)a.size()) result += a[i++];
    while (j < (int)b.size()) result += b[j++];
    return result;
}

int main() {
    string s = "hello";
    assert(isPalindrome("racecar") && !isPalindrome("ab"));
    ::reverse(s);
    assert(s == "olleh");
    assert(isPalindromeSkip("A man, a plan, a canal: Panama"));
    assert(mergeSorted("ace", "bdf") == "abcdef");
    cout << "Two Pointers on Strings: all checks passed\n";
    return 0;
}
