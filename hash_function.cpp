#include <iostream>
#include <string>
#include <cstdint>
using namespace std;

/*
 * Custom Hash Function: Twisted FNV-1a with Bit-Rotation
 * --------------------------------------------------------
 * Why this hash?
 * FNV-1a (Fowler–Noll–Vo) is a well-known non-cryptographic hash known for
 * its speed and good avalanche effect. We extend it with:
 *   1. A bit-rotation step after each byte mix — this breaks symmetry and
 *      makes the hash sensitive to character position, not just value.
 *   2. A final "avalanche finalization" (mixing the hash with shifted versions
 *      of itself) to reduce clustering in the output distribution.
 *
 * These two additions make it meaningfully different from plain FNV-1a and
 * from polynomial rolling hash (used by most classmates), while still being
 * fully implemented from scratch with no libraries.
 *
 * Properties:
 *   - Deterministic: same input always → same hash
 *   - Sensitive to order: "abc" ≠ "bca"
 *   - No crypto library used — pure bitwise arithmetic
 */

// Helper: rotate a 64-bit value left by n bits
static inline uint64_t rotl64(uint64_t x, int n) {
    return (x << n) | (x >> (64 - n));
}

uint64_t twisted_fnv_hash(const string& text) {
    // FNV-1a 64-bit constants
    const uint64_t FNV_PRIME  = 0x00000100000001B3ULL;
    const uint64_t FNV_OFFSET = 0xCBF29CE484222325ULL;

    uint64_t hash = FNV_OFFSET;

    for (unsigned char c : text) {
        hash ^= (uint64_t)c;          // XOR with byte
        hash *= FNV_PRIME;             // multiply by FNV prime
        hash = rotl64(hash, 13);       // rotate left 13 bits (position sensitivity)
    }

    // Avalanche finalization — mix hash bits with itself
    hash ^= (hash >> 33);
    hash *= 0xFF51AFD7ED558CCDULL;
    hash ^= (hash >> 29);
    hash *= 0xC4CEB9FE1A85EC53ULL;
    hash ^= (hash >> 32);

    return hash;
}
