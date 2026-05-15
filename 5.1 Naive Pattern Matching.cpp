#include <iostream>
using namespace std;
int main() {
    char text[100], pattern[50];
    int i, j, n, m;
    cout << "Enter text: ";
    cin.getline(text, 100);
    cout << "Enter pattern: ";
    cin.getline(pattern, 50);
    // calculate length of text
    for (n = 0; text[n] != '\0'; n++);
    // calculate length of pattern
    for (m = 0; pattern[m] != '\0'; m++);
    cout << "\nPattern found at index: ";
    bool found = false;
    for (i = 0; i <= n - m; i++) {
        for (j = 0; j < m; j++) {
            if (text[i + j] != pattern[j])
                break;
        }
        if (j == m) {
            cout << i << " ";
            found = true;
        }
    }
    if (!found)
        cout << "Not found";
    return 0;
}

/*
========================================================
         NAIVE (BRUTE FORCE) PATTERN MATCHING
========================================================

WHAT IS PATTERN MATCHING?
  Given a TEXT of length n and a PATTERN of length m,
  find all positions in the text where the pattern occurs as a substring.

WHAT IS NAIVE MATCHING?
  The simplest possible approach: slide the pattern over the text one position
  at a time and check if it matches at each position. No preprocessing is done.
  Also called the "Brute Force" string search algorithm.

ALGORITHM - STEP BY STEP:
  Step 1: Compute length of text (n) and pattern (m).
  Step 2: For each starting position i from 0 to n-m (inclusive):
            For j from 0 to m-1:
              Compare text[i+j] with pattern[j].
              If mismatch: BREAK inner loop.
            If j == m after the loop: all m characters matched.
              Pattern found at index i. Print i.
  Step 3: If no match was found, print "Not found."

EXAMPLE TRACE:
  Text:    "AABABCD"  (n=7)
  Pattern: "AB"       (m=2)
  i=0: text[0]='A'=pattern[0], text[1]='A'≠pattern[1]='B'. Fail.
  i=1: text[1]='A'=pattern[0], text[2]='B'=pattern[1]. MATCH at index 1.
  i=2: text[2]='B'≠pattern[0]='A'. Fail.
  i=3: text[3]='A'=pattern[0], text[4]='B'=pattern[1]. MATCH at index 3.
  i=4: text[4]='B'≠pattern[0]. Fail.
  i=5: text[5]='C'≠pattern[0]. Fail.
  Output: Pattern found at index: 1 3

WHY n-m IS THE UPPER LIMIT FOR i?
  A pattern of length m cannot start at position > n-m because
  there wouldn't be enough characters left to match the full pattern.

TIME COMPLEXITY:  O(n * m)
  For each of (n-m+1) starting positions, we compare up to m characters.
  Worst case: text = "AAAAAAA", pattern = "AAAB" — fails at last char every time.

SPACE COMPLEXITY: O(1)
  No extra data structures used. Only the input arrays.

VIVA QUESTIONS & ANSWERS:
  Q: Why is this called Naive or Brute Force?
  A: It checks every possible position in the text without any optimization
     or preprocessing. It tries blindly, comparing character by character
     at each position, making no use of previous comparison results.

  Q: What is the worst case for Naive pattern matching?
  A: When the text has many partial matches before a mismatch.
     Example: text = "AAAAAAB", pattern = "AAAB".
     At each position, we match 3 characters before failing on the 4th.
     This gives O(n*m) comparisons.

  Q: What is the best case?
  A: O(n) — when the first character of the pattern never matches any
     character in the text. Only 1 comparison per position.

  Q: How does Naive differ from KMP?
  A: Naive: Restarts from the beginning of the pattern on every mismatch.
            Does NOT use information from previous comparisons.
     KMP:   Uses an LPS table to skip positions intelligently on mismatch,
            never re-examining already matched characters. O(n+m).

  Q: Can Naive match multiple occurrences?
  A: YES. This code continues scanning after finding a match (no break),
     so all occurrences are reported.

  Q: What is the space complexity and why?
  A: O(1). Only primitive variables (i, j, n, m) are used. No auxiliary
     arrays or tables are created during the search.

REAL-WORLD APPLICATIONS:
  1. Simple text editor search: Ctrl+F in Notepad for short texts.
  2. Browser page search: Finding keywords in small web pages.
  3. Educational/prototype use: Simple, readable baseline for comparison.
  (For large-scale use, KMP, Boyer-Moore, or Rabin-Karp are preferred.)

TC: O(n*m)
SC: O(1)
Why called Naive: It checks every position blindly, no optimization or preprocessing.
Simple but slow for large inputs.
*/
