#include <iostream>
#include <cstring>
using namespace std;
#define d 256   // number of characters
#define q 101   // prime number for modulo

void search(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);
    int i, j;
    int p = 0; // hash value for pattern
    int t = 0; // hash value for text window
    int h = 1;
    bool found = false;
    // value of h = pow(d, m-1) % q
    for (i = 0; i < m - 1; i++)
        h = (h * d) % q;
    // initial hash calculation
    for (i = 0; i < m; i++) {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }
    // slide pattern over text
    for (i = 0; i <= n - m; i++) {
        // if hash matches, check characters
        if (p == t) {
            for (j = 0; j < m; j++) {
                if (text[i + j] != pattern[j])
                    break;
            }
            if (j == m) {
                cout << "Pattern found at index: " << i << endl;
                found = true;
            }
        }
        // calculate hash for next window
        if (i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            if (t < 0)
                t = t + q;
        }
    }
    if (!found)
        cout << "Pattern not found";
}

int main() {
    char text[200], pattern[50];
    cout << "Enter text: ";
    cin.getline(text, 200);
    cout << "Enter pattern: ";
    cin.getline(pattern, 50);
    search(text, pattern);
    return 0;
}

/*
========================================================
       RABIN-KARP PATTERN MATCHING (Rolling Hash)
========================================================

WHAT IS RABIN-KARP?
  Rabin-Karp uses HASHING to find pattern occurrences in text.
  Instead of comparing characters one by one at each position,
  it computes a HASH VALUE for the pattern and each window of the text,
  then compares hashes. Only if hashes match does it verify character by character.
  Developed by Michael Rabin and Richard Karp (1987).

THE CORE IDEA:
  1. Compute hash of pattern P.
  2. Compute hash of text window T[0..m-1].
  3. Slide the window across the text:
       If hash(P) == hash(window): VERIFY character by character (avoid spurious hits).
       Else: no match, slide right.
  4. Update the window hash EFFICIENTLY using a ROLLING HASH (remove old char, add new char).

HASH FUNCTION USED:
  Polynomial rolling hash:
  hash("ABCD") = (A * d^3 + B * d^2 + C * d^1 + D * d^0) % q
  where d = 256 (number of ASCII chars), q = 101 (prime to reduce collisions).

  This modular polynomial is computed as:
  hash = (d * hash + char) % q    (Horner's method, left to right)

WHY A PRIME NUMBER q?
  Modulo by a prime reduces the chance of hash COLLISIONS
  (two different strings having the same hash value).
  q = 101 is used here. In practice, larger primes reduce collisions further.

ROLLING HASH (Sliding Window Update):
  To move the window one step right (remove text[i], add text[i+m]):
  new_hash = (d * (old_hash - text[i] * h) + text[i+m]) % q
  where h = d^(m-1) % q (precomputed — the weight of the leftmost character).

  This UPDATE IS O(1), making the overall algorithm O(n+m) in average case.

ALGORITHM - STEP BY STEP:
  Step 1: Precompute h = d^(m-1) % q.
  Step 2: Compute initial hash p for pattern and t for text[0..m-1].
  Step 3: For each position i (0 to n-m):
            If p == t (hash match):
              Verify character by character.
              If verified: report match at index i.
            If i < n-m: update hash using rolling hash formula.
  Step 4: If t < 0 after update: add q to make it positive.

WHAT IS A SPURIOUS HIT?
  A spurious hit is when p == t (hash values match) but the actual
  characters DON'T match. This happens due to hash collisions.
  Character-by-character verification is done to confirm genuine matches.
  A good hash function minimizes spurious hits.

EXAMPLE TRACE:
  Text = "GEEKS FOR GEEKS", Pattern = "GEEK" (m=4, d=256, q=101)
  h = 256^3 % 101 = 5 (precomputed)
  hash("GEEK") = computed as p
  hash("GEEK" in text[0..3]) = computed as t
  If p == t: verify -> MATCH at index 0.
  Roll: remove 'G', add ' ': new t computed.
  Continue sliding until "GEEK" at index 10 also found.

TIME COMPLEXITY:
  Average/Best Case: O(n + m)
    O(m) to compute initial hashes + O(n) to slide the window.
  Worst Case: O(n * m)
    When every window causes a spurious hit (e.g., all same characters).

SPACE COMPLEXITY: O(1)
  No extra data structures. Only scalar variables p, t, h.

VIVA QUESTIONS & ANSWERS:
  Q: What is the key idea of Rabin-Karp?
  A: Using a hash function to quickly compare the pattern with text windows.
     Instead of O(m) character comparisons per position, hash comparison is O(1).
     Only hash matches require O(m) verification.

  Q: What is a rolling hash and why is it important?
  A: A rolling hash allows updating the hash of a sliding window in O(1) time
     by removing the outgoing character and adding the incoming character.
     Without it, recomputing hash for each window would take O(m), giving O(nm) total.

  Q: What is a spurious hit?
  A: When hash(window) == hash(pattern) but the actual characters don't match.
     It's a false positive caused by hash collision. Character verification catches it.

  Q: Why do we take modulo with a prime q?
  A: To keep hash values small (prevent overflow) and to reduce collision probability.
     Prime numbers distribute hash values more uniformly.

  Q: Why t = t + q when t < 0?
  A: The rolling hash subtraction can produce a negative result in C++.
     Adding q brings it back into the valid range [0, q-1].

  Q: How does Rabin-Karp differ from KMP?
  A: KMP: Preprocessing on pattern (LPS table). No hashing. Worst case O(n+m).
     Rabin-Karp: Uses hashing for fast comparison. Same average complexity O(n+m),
     but O(nm) worst case. Best suited for MULTIPLE PATTERN search.

  Q: Where does Rabin-Karp shine over other algorithms?
  A: When searching for MULTIPLE PATTERNS simultaneously. You can store all pattern
     hashes in a hash set and check each window against all of them in O(1),
     achieving O(n + m*k) for k patterns instead of O(n*m*k).

REAL-WORLD APPLICATIONS:
  1. Plagiarism Detection: Match text segments across multiple documents simultaneously.
  2. Search in Large Files: Efficiently scan books, logs, or articles.
  3. Bioinformatics (DNA Matching): Find DNA sequence motifs across entire genome.
  4. Anti-virus Scanning: Detect multiple malware signatures in files simultaneously.
  5. File deduplication: Identify duplicate content blocks via hashing.

IDEA: Convert pattern and text substrings into hash values,
Compare hashes first (fast check),
If hash matches -> then verify character by character.
TC: BC/AC: O(n+m), WC: O(nm)
SC: O(1)
d = 256 (total ASCII characters), q = 101 (prime for modulo)
*/
