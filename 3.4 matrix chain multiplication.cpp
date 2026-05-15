#include <iostream>
#include <climits>
using namespace std;
int main() {
    int n;
    cout << "Enter number of matrices: ";
    cin >> n;
    int p[n + 1];
    cout << "Enter dimensions array (size " << n + 1 << "): ";
    for (int i = 0; i <= n; i++)
        cin >> p[i];
    int m[n + 1][n + 1];
    // Cost is 0 when multiplying one matrix
    for (int i = 1; i <= n; i++)
        m[i][i] = 0;
    // L = chain length
    for (int L = 2; L <= n; L++) {
        for (int i = 1; i <= n - L + 1; i++) {
            int j = i + L - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (q < m[i][j])
                    m[i][j] = q;
            }
        }
    }
    cout << "Minimum number of multiplications = " << m[1][n];
    return 0;
}

/*
========================================================
    MATRIX CHAIN MULTIPLICATION - DYNAMIC PROGRAMMING
========================================================

WHAT IS THE PROBLEM?
  Given a chain of n matrices A1, A2, ..., An, find the most EFFICIENT ORDER
  (parenthesization) to multiply them together so that the total number of
  scalar multiplications is MINIMIZED.
  NOTE: The result of the multiplication is the same regardless of order,
  but the COST (number of operations) varies greatly.

KEY INSIGHT - DIMENSIONS:
  If matrix Ai has dimension p[i-1] x p[i], then:
  Cost of multiplying Ai x Aj (when Ai is p x q and Aj is q x r) = p * q * r
  The input array p[] stores dimensions: Matrix i has size p[i-1] x p[i].

ALGORITHM - STEP BY STEP:
  Step 1: Initialize m[i][i] = 0 for all i (cost of single matrix = 0).
  Step 2: Increase chain length L from 2 to n:
            For each starting index i:
              j = i + L - 1 (ending index)
              m[i][j] = INF
              Try each split point k from i to j-1:
                q = m[i][k] + m[k+1][j] + p[i-1] * p[k] * p[j]
                    (cost of left subchain) + (cost of right subchain)
                    + (cost of multiplying the two results)
                Update m[i][j] = min(m[i][j], q)
  Step 3: m[1][n] = minimum scalar multiplications for the full chain.

RECURRENCE RELATION:
  m[i][j] = 0                                          if i == j
  m[i][j] = min over k in [i, j-1] of:
             m[i][k] + m[k+1][j] + p[i-1] * p[k] * p[j]

EXAMPLE:
  4 matrices: A1(10x30), A2(30x5), A3(5x60), A4(60x10)
  p = {10, 30, 5, 60, 10}
  Option 1: ((A1A2)(A3A4)) = 10*30*5 + 5*60*10 + 10*5*10 = 1500+3000+500 = 5000
  Option 2: (A1(A2(A3A4))) = 30*5*60 + ... (different cost)
  MCM finds the parenthesization with minimum total cost.

TIME COMPLEXITY:  O(n^3)
  Three nested loops: chain length, start index, split point.

SPACE COMPLEXITY: O(n^2)
  The m[][] table of size (n+1) x (n+1).

VIVA QUESTIONS & ANSWERS:
  Q: Does the order of multiplication change the result?
  A: NO. Matrix multiplication is ASSOCIATIVE - the final matrix product is
     the same regardless of how we parenthesize. But the NUMBER OF OPERATIONS
     (scalar multiplications) differs significantly.

  Q: What does m[i][j] store?
  A: The minimum number of scalar multiplications needed to compute the
     product of matrices Ai, Ai+1, ..., Aj.

  Q: Why is p[i-1] * p[k] * p[j] the cost of combining?
  A: When we split at k, the left result has dimensions p[i-1] x p[k]
     and the right result has p[k] x p[j]. Multiplying them costs p[i-1]*p[k]*p[j].

  Q: What is the base case?
  A: m[i][i] = 0, because multiplying a single matrix requires zero operations.

  Q: How does MCM differ from regular matrix multiplication?
  A: MCM does NOT actually multiply the matrices. It only finds the OPTIMAL
     ORDER/PARENTHESIZATION that would minimize the number of multiplications.

  Q: Why can't we use a greedy approach?
  A: There is no locally optimal choice that guarantees global optimality.
     The best split at each step depends on the sizes of all matrices involved,
     which requires considering all sub-problems.

REAL-WORLD APPLICATIONS:
  1. Computer Graphics / 3D Rendering:
     Multiple transformation matrices (scale, rotate, translate, project)
     are multiplied in the best order to minimize GPU computation.
  2. Game Development & Animation:
     Applying bone transformations efficiently in skeletal animation.
  3. AR/VR Systems:
     Real-time rendering requires minimum matrix operations for smooth framerates.
  4. Scientific Computing:
     Efficient evaluation of large matrix expressions in simulations.

O(n^3) - TC
O(n^2) - SC
*/
