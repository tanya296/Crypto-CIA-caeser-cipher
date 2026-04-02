# Cryptography CIA — Caesar Cipher + Twisted FNV-1a Hash

## Theory

### Caesar Cipher
The Caesar Cipher is one of the oldest substitution ciphers. Each letter in the plaintext is shifted by a fixed number of positions (the **key**) along the alphabet.

- **Encryption:** `E(c) = (c - base + key) mod 26 + base`
- **Decryption:** `D(c) = (c - base + (26 - key)) mod 26 + base`

Non-alphabetic characters (spaces, digits, punctuation) are passed through unchanged. The key is normalized to the range `[0, 25]` to handle negative or large keys correctly.

### Hashing Function — Twisted FNV-1a with Bit-Rotation
**Why this hash?**  
FNV-1a (Fowler–Noll–Vo) is a well-studied non-cryptographic hash known for its speed and excellent avalanche properties. Plain FNV-1a XORs each byte into the running hash and multiplies by a prime. This implementation extends it with two modifications:

1. **Bit-rotation after each byte** (`rotl64(hash, 13)`) — makes the hash position-sensitive so that `"abc"` and `"bca"` produce very different results.
2. **Avalanche finalization** — after the main loop, the hash is mixed with shifted copies of itself using two large primes. This eliminates clustering in the output space.

These additions make it distinctly different from a plain polynomial rolling hash (which most classmates are likely to use), while remaining a fully from-scratch implementation using only bitwise arithmetic.

**Properties:**
| Property | Value |
|---|---|
| Output size | 64 bits (unsigned) |
| Position-sensitive | ✅ Yes |
| Built-in libraries | ❌ None |
| Crypto library | ❌ Not used |

---

## Files
| File | Purpose |
|---|---|
| `caesar_cipher.cpp` | Encrypt and decrypt functions only |
| `hash_function.cpp` | Twisted FNV-1a hash function only |
| `test_script.cpp` | Full round-trip demo (includes all code) |

---

## How to Compile and Run

```bash
# Compile the test script (it includes everything)
g++ -o test_script test_script.cpp

# Run
./test_script
```

No external libraries required. Compiles with C++11 or later.

---

## Worked Examples

### Example 1
| Field | Value |
|---|---|
| Plaintext | `Hello World` |
| Key | `3` |
| Ciphertext | `Khoor Zruog` |
| Hash of ciphertext | `<computed at runtime>` |
| Decrypted | `Hello World` ✅ |

### Example 2
| Field | Value |
|---|---|
| Plaintext | `Cryptography CIA` |
| Key | `7` |
| Ciphertext | `Jyfwavnyhwof JPA` |
| Hash of ciphertext | `<computed at runtime>` |
| Decrypted | `Cryptography CIA` ✅ |

---

## Round-Trip Flow (Sender → Receiver)

```
Sender:
  plaintext  ──[Caesar Encrypt, key]──►  ciphertext
  ciphertext ──[Twisted FNV-1a Hash]──►  hash_value
  Transmit:  ciphertext | hash_value

Receiver:
  Split transmitted string into ciphertext + received_hash
  Recompute hash of ciphertext
  If recomputed hash ≠ received hash → "Message tampered!"
  Else → Caesar Decrypt ciphertext with key → plaintext ✅
```

The hash acts as an **integrity check** — any modification to the ciphertext in transit will cause a hash mismatch at the receiver.
