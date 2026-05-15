#include <iostream>
#include <cstring>
using namespace std;
#define NO_OF_CHARS 256

// Preprocessing for bad character rule
void badCharHeuristic(char pattern[], int m, int badChar[]) {
    for (int i = 0; i < NO_OF_CHARS; i++)
        badChar[i] = -1;
    for (int i = 0; i < m; i++)
        badChar[(int)pattern[i]] = i;
}

// Boyer Moore search
void search(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);
    int badChar[NO_OF_CHARS];
    badCharHeuristic(pattern, m, badChar);
    int shift = 0;
    bool found = false;
    while (shift <= (n - m)) {
        int j = m - 1;
        // match from right side
        while (j >= 0 && pattern[j] == text[shift + j])
            j--;
        if (j < 0) {
            cout << "Pattern found at index: " << shift << endl;
            found = true;
            shift += (shift + m < n) ? m - badChar[text[shift + m]] : 1;
        }
        else {
            shift += max(1, j - badChar[text[shift + j]]);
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
     BOYER-MOORE PATTERN MATCHING (Bad Character Rule)
========================================================

WHAT IS BOYER-MOORE?
  Boyer-Moore is one of the most efficient string searching algorithms in practice.
  Developed by Robert S. Boyer and J Strother Moore in 1977.
  KEY IDEA: Compare pattern with text from RIGHT TO LEFT (not left to right),
  and use precomputed tables to SKIP large sections of text on mismatch.
  This implementation uses the BAD CHARACTER HEURISTIC only.

THE BAD CHARACTER HEURISTIC:
  When a mismatch occurs at pattern[j] vs text[shift+j]:
    The character in the text (text[shift+j]) is called the "bad character."
    Find the RIGHTMOST occurrence of this bad character IN THE PATTERN to the left of j.
    Shift the pattern so this occurrence aligns with the bad character in text.
    If bad character does NOT appear in pattern: shift entire pattern past it.

BAD CHARACTER TABLE (badChar[]):
  badChar[c] = index of RIGHTMOST occurrence of character c in the pattern.
               -1 if c does not appear in the pattern.
  Built over all 256 ASCII characters.

  Example: pattern = "ABCABC"
  badChar['A'] = 3 (last A at index 3)
  badChar['B'] = 4 (last B at index 4)
  badChar['C'] = 5 (last C at index 5)
  badChar['X'] = -1 (X not in pattern)

ALGORITHM - STEP BY STEP:
  Step 1: Build badChar[] table from pattern (O(m + 256) time).
  Step 2: Set shift = 0 (pattern aligned at start of text).
  Step 3: While shift <= n-m:
            Set j = m-1 (start comparing from RIGHTMOST character of pattern).
            Move j left while pattern[j] == text[shift+j].
            CASE A - Full match (j < 0):
              Report match at index 'shift'.
              Shift pattern right: shift += m - badChar[text[shift+m]]
              (align next non-matching character in text with its rightmost position in pattern)
            CASE B - Mismatch at j:
              shift += max(1, j - badChar[text[shift+j]])
              - j: current mismatch position in pattern
              - badChar[text[shift+j]]: rightmost occurrence of bad char in pattern
              - If bad char is to the right of j in pattern: shift by 1 (to avoid backward shift)
              - If bad char not in pattern (badChar = -1): shift by j+1 (past the bad char)

EXAMPLE TRACE:
  Text:    "AABCAABXAABCAABC"
  Pattern: "AABCAABC" (m=8)
  shift=0: Compare from right: text[7]='X' vs pattern[7]='C' -> mismatch.
           badChar['X'] = -1. Shift = max(1, 7-(-1)) = 8.
  shift=8: Compare from right: text[15]='C'=pattern[7]='C', text[14]='B'=pattern[6]='B' ...
           All match! Pattern found at index 8. Done.
  Result: Skipped 8 positions in one step!

TIME COMPLEXITY:
  Best/Average Case: O(n/m) — far better than O(n)!
    When pattern characters mostly don't appear in text, shifts are large.
  Worst Case: O(n*m) — when text and pattern have many matching characters
    (e.g., text="AAAAAAA", pattern="AAA"). Use Good Suffix rule to fix this.
  Average Case: O(n) — for typical text inputs.

SPACE COMPLEXITY: O(1) — badChar[] has fixed size 256.

VIVA QUESTIONS & ANSWERS:
  Q: Why does Boyer-Moore compare from right to left?
  A: Comparing from the RIGHT gives more information on a mismatch.
     The rightmost character mismatch allows larger jumps in the text
     because we can use the bad character's position to shift the whole pattern.
     This is what makes Boyer-Moore faster than left-to-right algorithms.

  Q: What is the Bad Character Heuristic?
  A: On a mismatch, find the bad character (mismatched text character) in the pattern.
     Align its rightmost occurrence in the pattern with its position in the text.
     If it doesn't exist in the pattern, shift the entire pattern past it.

  Q: What is the Bad Character Table?
  A: An array of 256 entries (for all ASCII characters). badChar[c] stores the
     RIGHTMOST index of character c in the pattern, or -1 if it doesn't appear.

  Q: Why use max(1, j - badChar[...]) as the shift?
  A: To avoid negative or zero shifts. If the bad character's rightmost occurrence
     is to the RIGHT of the current mismatch position (j), shifting by
     j - badChar would be negative. We take max with 1 to always shift forward.

  Q: What is the Good Suffix Rule (not implemented here)?
  A: The second heuristic of Boyer-Moore. When a suffix of the pattern matches
     the text, we shift so that the next occurrence of that matched suffix aligns.
     Combined with Bad Character rule, the average case becomes O(n/m).

  Q: How does Boyer-Moore compare to KMP?
  A: KMP: O(n+m), always linear, moves text pointer forward only.
     Boyer-Moore: O(n/m) best case (sublinear!), O(nm) worst case.
     In practice, Boyer-Moore is faster for most real-world text searches.

  Q: Why is NO_OF_CHARS = 256?
  A: It covers all possible ASCII characters, ensuring the badChar table
     has an entry for every character that might appear in the text.

REAL-WORLD APPLICATIONS:
  1. Text editors (grep, sed): Boyer-Moore is used in Unix grep for fast search.
  2. Antivirus software: Scanning files for malware signatures.
  3. Network packet inspection: Detecting patterns in network traffic.
  4. Document search engines: Fast keyword search in large corpora.

Why BM is Fast: Starts comparison from right side, Skips multiple characters at once, Uses preprocessed shift table.
TC: BC: O(n/m), AC: O(n), WC: O(nm)
SC: O(1) (256-size array is constant)
*/
