#include <iostream>
#include <cstring>
#include <ctime>
using namespace std;

// Build LPS array
void computeLPS(char pattern[], int m, int lps[]) {
    int len = 0;
    lps[0] = 0;
    int i = 1;
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else {
            if (len != 0) {
                len = lps[len - 1];
            }
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

// KMP search
void KMPSearch(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);
    int lps[100];
    computeLPS(pattern, m, lps);
    cout << "\nLPS Table: ";
    for (int i = 0; i < m; i++)
        cout << lps[i] << " ";
    int i = 0, j = 0;
    bool found = false;
    clock_t start = clock();
    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        }
        if (j == m) {
            cout << "\nPattern found at index: " << (i - j);
            found = true;
            j = lps[j - 1];
        }
        else if (i < n && text[i] != pattern[j]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }
    clock_t end = clock();
    double time_taken = double(end - start) / CLOCKS_PER_SEC;
    if (!found)
        cout << "\nPattern not found";
    cout << "\nTime taken: " << time_taken << " seconds";
}

int main() {
    char text[200], pattern[50];
    cout << "Enter text: ";
    cin.getline(text, 200);
    cout << "Enter pattern: ";
    cin.getline(pattern, 50);
    KMPSearch(text, pattern);
    return 0;
}

/*
========================================================
     KMP (KNUTH-MORRIS-PRATT) PATTERN MATCHING
========================================================

WHAT IS KMP?
  KMP is an efficient string searching algorithm developed by Knuth, Morris, and Pratt.
  It avoids redundant comparisons by using information from PREVIOUSLY MATCHED characters.
  The key idea: after a partial match that fails, we don't go back in the text.
  Instead we use the LPS table to decide how far to shift the pattern.

THE LPS ARRAY (Longest Proper Prefix which is also Suffix):
  LPS[i] = length of the longest proper prefix of pattern[0..i]
            that is also a suffix of pattern[0..i].
  "Proper" means the prefix/suffix is not the whole string.

  Example: pattern = "ABABCABAB"
  Index:    0 1 2 3 4 5 6 7 8
  Pattern:  A B A B C A B A B
  LPS:      0 0 1 2 0 1 2 3 4

  LPS[2]=1: "ABA" -> longest prefix=suffix is "A" (length 1)
  LPS[3]=2: "ABAB" -> longest prefix=suffix is "AB" (length 2)
  LPS[7]=3: "ABABCABA" -> "ABA" is both prefix and suffix (length 3)

HOW TO BUILD LPS (computeLPS):
  Step 1: lps[0] = 0 always (no proper prefix for single char).
  Step 2: Use two pointers: len (length of current match), i (current index).
  Step 3: If pattern[i] == pattern[len]: lps[i] = ++len, advance i.
  Step 4: Else if len != 0: len = lps[len-1] (fall back, do NOT advance i).
  Step 5: Else: lps[i] = 0, advance i.

KMP SEARCH ALGORITHM - STEP BY STEP:
  Step 1: Build LPS table for pattern.
  Step 2: Use two pointers: i for text, j for pattern. Both start at 0.
  Step 3: While i < n:
            If text[i] == pattern[j]: advance both i and j.
            If j == m (full match): report match at index (i-j).
                                    Set j = lps[j-1] to find next match.
            Else if mismatch:
              If j != 0: j = lps[j-1] (DON'T move i! use prefix info)
              If j == 0: advance i only.

WHY KMP NEVER GOES BACKWARD IN TEXT:
  The pointer i NEVER decreases. When a mismatch occurs, we only move j back
  (using LPS), but i keeps moving forward. This guarantees O(n) text traversal.

EXAMPLE TRACE:
  Text:    "AABABCABAB"
  Pattern: "ABAB"
  LPS:     [0, 0, 1, 2]
  i=0,j=0: 'A'='A' -> i=1,j=1
  i=1,j=1: 'A'!='B' -> j=lps[0]=0
  i=1,j=0: 'A'='A' -> i=2,j=1
  i=2,j=1: 'B'='B' -> i=3,j=2
  i=3,j=2: 'A'='A' -> i=4,j=3
  i=4,j=3: 'B'='B' -> i=5,j=4=m -> MATCH at index 1! j=lps[3]=2
  i=5,j=2: 'C'!='A' -> j=lps[1]=0
  i=5,j=0: 'C'!='A' -> i=6
  ... continues

TIME COMPLEXITY:
  Building LPS: O(m)
  KMP Search:   O(n)
  TOTAL:        O(n + m)
  This is LINEAR in input size — much better than Naive's O(n*m).

SPACE COMPLEXITY: O(m) for the LPS array.

VIVA QUESTIONS & ANSWERS:
  Q: What is the LPS array and why is it needed?
  A: LPS[i] = length of longest proper prefix of pattern[0..i] that is also a suffix.
     It tells us how much of the pattern is still valid after a mismatch,
     allowing KMP to skip ahead without re-examining matched characters.

  Q: What does lps[j-1] mean when we get a full match (j==m)?
  A: After finding a match ending at position i-1 in text, we set j = lps[j-1]
     to continue searching for the next occurrence. This accounts for overlapping matches.

  Q: Why does KMP never move the text pointer backward?
  A: i only moves forward (i++ on match or when j==0). On mismatch with j>0,
     only j is moved back using LPS. This ensures O(n) text traversal.

  Q: What is the difference between Naive and KMP?
  A: Naive: O(n*m) — restarts from beginning of pattern on every mismatch.
     KMP:   O(n+m) — uses LPS to skip already-matched characters, never backtracks in text.

  Q: What is the LPS of "AABAA"?
  A: [0, 1, 0, 1, 2]. "AABAA" -> longest prefix=suffix is "AA" (length 2).

  Q: When is KMP NOT better than Naive?
  A: For very short patterns or random text (few partial matches), Naive can
     be equally fast in practice. KMP's advantage shows with repetitive patterns.

  Q: What does it mean when lps[i] = 0 for all i?
  A: The pattern has no prefix that is also a suffix. On any mismatch,
     KMP behaves exactly like Naive (shifts by 1).

REAL-WORLD APPLICATIONS:
  1. Text editors: Fast Ctrl+F search in large documents.
  2. Intrusion Detection Systems: Matching network packet patterns.
  3. Bioinformatics: Finding DNA/protein sequence motifs.
  4. Search engines: Fast substring matching in indexed content.

tc: O(n+m)
sc: O(m)
*/
