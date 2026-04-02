#include <iostream>
#include <string>
#include <cctype>
#include <cstdint>
#include <sstream>
using namespace std;

// =====================================================================
//  CAESAR CIPHER
// =====================================================================
string caesar_encrypt(const string& text, int key) {
    key = ((key % 26) + 26) % 26;
    string result = "";
    for (char c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            result += (char)((c - base + key) % 26 + base);
        } else {
            result += c;
        }
    }
    return result;
}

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

// =====================================================================
//  TWISTED FNV-1a HASH  (custom — no crypto libraries)
// =====================================================================
static inline uint64_t rotl64(uint64_t x, int n) {
    return (x << n) | (x >> (64 - n));
}

uint64_t twisted_fnv_hash(const string& text) {
    const uint64_t FNV_PRIME  = 0x00000100000001B3ULL;
    const uint64_t FNV_OFFSET = 0xCBF29CE484222325ULL;
    uint64_t hash = FNV_OFFSET;
    for (unsigned char c : text) {
        hash ^= (uint64_t)c;
        hash *= FNV_PRIME;
        hash = rotl64(hash, 13);
    }
    // Avalanche finalization
    hash ^= (hash >> 33);
    hash *= 0xFF51AFD7ED558CCDULL;
    hash ^= (hash >> 29);
    hash *= 0xC4CEB9FE1A85EC53ULL;
    hash ^= (hash >> 32);
    return hash;
}

// =====================================================================
//  SENDER  —  encrypt → hash → transmit
// =====================================================================
string sender(const string& message, int key) {
    string encrypted = caesar_encrypt(message, key);
    uint64_t h = twisted_fnv_hash(encrypted);
    // Transmit as "ciphertext|hash"
    ostringstream oss;
    oss << encrypted << "|" << h;
    return oss.str();
}

// =====================================================================
//  RECEIVER  —  verify hash → decrypt
// =====================================================================
string receiver(const string& transmitted, int key) {
    // Split on '|'
    size_t sep = transmitted.rfind('|');
    if (sep == string::npos)
        return "Invalid format!";

    string encrypted    = transmitted.substr(0, sep);
    string hash_str     = transmitted.substr(sep + 1);

    uint64_t received_hash;
    try {
        received_hash = stoull(hash_str);
    } catch (...) {
        return "Invalid hash value!";
    }

    uint64_t computed_hash = twisted_fnv_hash(encrypted);

    if (computed_hash != received_hash)
        return "Message tampered!";

    string decrypted = caesar_decrypt(encrypted, key);
    return "Message OK: " + decrypted;
}

// =====================================================================
//  WORKED EXAMPLES (run automatically)
// =====================================================================
void run_example(const string& label, const string& msg, int key) {
    cout << "---- " << label << " ----\n";
    cout << "Plaintext : " << msg  << "\n";
    cout << "Key       : " << key  << "\n";

    string transmitted = sender(msg, key);
    cout << "Transmitted (cipher|hash): " << transmitted << "\n";

    string result = receiver(transmitted, key);
    cout << "Receiver  : " << result << "\n\n";
}

// =====================================================================
//  MAIN
// =====================================================================
int main() {
    cout << "========================================================\n";
    cout << "  Caesar Cipher + Twisted FNV-1a Hash — Round-Trip Demo\n";
    cout << "========================================================\n\n";

    // --- Worked Example 1 ---
    run_example("Example 1", "Hello World", 3);

    // --- Worked Example 2 ---
    run_example("Example 2", "Cryptography CIA", 7);

    // --- Tamper detection demo ---
    cout << "---- Tamper Detection Demo ----\n";
    string transmitted = sender("AttackAtDawn", 5);
    cout << "Original transmitted : " << transmitted << "\n";
    // Simulate tampering: flip one character in the ciphertext portion
    transmitted[2] ^= 1;
    cout << "Tampered transmitted : " << transmitted << "\n";
    cout << "Receiver : " << receiver(transmitted, 5) << "\n\n";

    // --- Interactive mode ---
    cout << "========================================================\n";
    cout << "  Interactive Mode\n";
    cout << "========================================================\n";
    string msg;
    int key;
    cout << "Enter message : ";
    getline(cin, msg);
    cout << "Enter key (1-25): ";
    cin >> key;

    string tx = sender(msg, key);
    cout << "\nTransmitted : " << tx << "\n";
    cout << "Receiver    : " << receiver(tx, key) << "\n";

    return 0;
}
