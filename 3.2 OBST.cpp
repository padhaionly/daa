#include <iostream>
using namespace std;
int main() {
    int n;
    cout << "Enter number of keys: ";
    cin >> n;
    float p[n+1], q[n+1];
    cout << "Enter successful probabilities (p1 to pn):\n";
    for(int i = 1; i <= n; i++)
        cin >> p[i];
    cout << "Enter unsuccessful probabilities (q0 to qn):\n";
    for(int i = 0; i <= n; i++)
        cin >> q[i];
    float e[n+2][n+1], w[n+2][n+1];
    int root[n+1][n+1];
    for(int i = 1; i <= n+1; i++) {
        e[i][i-1] = q[i-1];
        w[i][i-1] = q[i-1];
    }
    for(int l = 1; l <= n; l++) {   // length of subtree
        for(int i = 1; i <= n-l+1; i++) {
            int j = i + l - 1;
            e[i][j] = 9999;
            w[i][j] = w[i][j-1] + p[j] + q[j];
            for(int r = i; r <= j; r++) {
                float t = e[i][r-1] + e[r+1][j] + w[i][j];
                if(t < e[i][j]) {
                    e[i][j] = t;
                    root[i][j] = r;
                }
            }
        }
    }
    cout << "\nMinimum Expected Cost: " << e[1][n];
    cout << "\nRoot of Tree: k" << root[1][n];
    return 0;
}

/*
========================================================
      OPTIMAL BINARY SEARCH TREE (OBST) - DP
========================================================

WHAT IS OBST?
  A Binary Search Tree where keys are arranged so that the TOTAL EXPECTED
  SEARCH COST is MINIMIZED, given the probability of searching each key
  (successful) and the probability of searching between keys (unsuccessful).

KEY CONCEPTS:
  p[i]   = Probability of searching key k[i] (successful search)
  q[i]   = Probability of searching a value NOT in the tree (dummy/unsuccessful)
            q[0] = prob of value less than k[1]
            q[i] = prob of value between k[i] and k[i+1]
            q[n] = prob of value greater than k[n]
  e[i][j] = Minimum expected search cost for subtree with keys k[i..j]
  w[i][j] = Total probability weight of subtree k[i..j]
  root[i][j] = Optimal root for subtree k[i..j]

ALGORITHM - STEP BY STEP:
  Step 1: Initialize base cases:
            For all i: e[i][i-1] = q[i-1], w[i][i-1] = q[i-1]
            (empty subtrees cost = their dummy node probability)
  Step 2: Increase subtree length l from 1 to n:
            For each starting index i, compute j = i + l - 1
            w[i][j] = w[i][j-1] + p[j] + q[j]  (add new key and dummy)
            Try each key r from i to j as root:
              cost = e[i][r-1] + e[r+1][j] + w[i][j]
              If cost < e[i][j], update e[i][j] and root[i][j]
  Step 3: e[1][n] = minimum expected cost for the whole tree.
          root[1][n] = root key of the optimal tree.

WHY + w[i][j] IN THE FORMULA?
  When a node becomes a subtree of a root, ALL nodes in that subtree
  go one level deeper, increasing their search cost by 1.
  Mathematically this adds exactly w[i][j] (total weight of subtree) to cost.

RECURRENCE RELATION:
  e[i][j] = min over r in [i..j] of:
             e[i][r-1] + e[r+1][j] + w[i][j]

EXAMPLE:
  Keys: k1, k2, k3 with p = {0.3, 0.3, 0.1}
         dummy q = {0.05, 0.1, 0.05, 0.1}
  The algorithm evaluates all possible root choices and subtrees,
  selecting the arrangement with lowest expected search steps.

TIME COMPLEXITY:  O(n^3)
  Three nested loops: subtree length, start index, root choice.

SPACE COMPLEXITY: O(n^2)
  For e[][], w[][], and root[][] tables.

VIVA QUESTIONS & ANSWERS:
  Q: What is the difference between BST and OBST?
  A: A regular BST just maintains the search order property but does NOT
     consider search probabilities. OBST minimizes the EXPECTED search cost
     by placing frequently searched keys closer to the root.

  Q: What are successful and unsuccessful search probabilities?
  A: Successful (p[i]): probability that the search target IS key k[i].
     Unsuccessful (q[i]): probability that the target is NOT in the tree
     (falls in a gap between keys, represented by dummy nodes).

  Q: Why do we add w[i][j] in the formula?
  A: When a subtree is attached below a root, each node's depth increases by 1,
     adding its probability to the expected cost. The sum of all probabilities
     in the subtree is w[i][j], so we add it once for the root level.

  Q: What does root[i][j] store?
  A: The index r of the key that should be the root of the optimal BST
     for the subproblem covering keys k[i] to k[j].

  Q: Can OBST be built with only successful probabilities?
  A: No. Unsuccessful search probabilities (dummy nodes q[i]) are essential
     because real-world searches often look for keys not in the tree.

  Q: What is the base case in OBST?
  A: e[i][i-1] = q[i-1], which represents an empty subtree whose only
     "node" is the dummy node with probability q[i-1].

REAL-WORLD APPLICATIONS:
  1. Dictionary Apps: Place frequently searched words near the root for faster lookup.
  2. Database Indexing: Optimize index trees based on query frequency.
  3. Compiler Symbol Tables: Fast lookup of frequently used variables/functions.
  4. File Search Systems: Prioritize access to commonly searched files.

e[i][j]    = Minimum expected cost from key i to j
w[i][j]    = Total probability from i to j
root[i][j] = Root of subtree from i to j
O(n^3) - TC
O(n^2) - SC
*/
