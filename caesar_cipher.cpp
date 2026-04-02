#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Caesar Cipher - Encrypt
// Shifts only alphabetic characters by key (wraps within A-Z or a-z)
string caesar_encrypt(const string& text, int key) {
    key = ((key % 26) + 26) % 26; // normalize key to 0-25
    string result = "";
    for (char c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            result += (char)((c - base + key) % 26 + base);
        } else {
            result += c; // non-alpha characters unchanged
        }
    }
    return result;
}

// Caesar Cipher - Decrypt
string caesar_decrypt(const string& text, int key) {
    key = ((key % 26) + 26) % 26;
    string result = "";
    for (char c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            result += (char)((c - base - key + 26) % 26 + base);
        } else {
            result += c;
        }
    }
    return result;
}
