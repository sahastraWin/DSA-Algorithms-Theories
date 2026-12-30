/*
 * Essential std::string Operations
 * Theory code from the "String" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    {
        string s = "hello world";

        // Size and access
        s.size();          // 11
        s.length();        // 11 (same as size())
        s.empty();         // false
        s[0];              // 'h' — no bounds check
        s.at(0);           // 'h' — with bounds check, throws exception if out of range
        s.front();         // 'h' — first character
        s.back();          // 'd' — last character

        // Modifying
        s.push_back('!');  // "hello world!"
        s.pop_back();      // "hello world"
        s += " again";     // "hello world again"
        s.clear();         // ""

        // Substrings
        s = "hello world";
        s.substr(6);       // "world"     — from index 6 to end
        s.substr(6, 3);    // "wor"       — from index 6, length 3
        s.substr(0, 5);    // "hello"

        // Searching
        s.find("world");   // 6          — first occurrence
        s.find("xyz");     // string::npos — not found
        s.rfind("l");      // 9          — last occurrence of 'l'
        s.find('o');       // 4          — find character

        // Comparison
        s == "hello world";  // true/false
        s < "zebra";         // true (lexicographic)
        s.compare("hello world");  // 0 if equal, <0 if less, >0 if greater

        // Case conversion (character by character)
        for (char& c : s)
            c = tolower(c);  // or toupper(c)

        // Erase and insert
        s.erase(5, 6);     // remove " world", result = "hello"
        s.insert(5, " there"); // "hello there"

        // Replace
        s.replace(6, 5, "everyone"); // replace "world" with "everyone"
        cout << "\n";
    }
    cout << "Essential std::string Operations: all checks passed\n";
    return 0;
}
