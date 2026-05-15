#include <iostream>
#include <climits>
using namespace std;
#define MAXN 15
#define INF INT_MAX
int n;
int graph[MAXN][MAXN];
int dp[1 << MAXN][MAXN];
int parent[1 << MAXN][MAXN];   // To store path

int min(int a, int b) {
    return (a < b) ? a : b;
}

int tsp(int mask, int pos) {
    // If all cities visited
    if (mask == (1 << n) - 1)
        return graph[pos][0];
    if (dp[mask][pos] != -1)
        return dp[mask][pos];
    int ans = INF;
    for (int city = 0; city < n; city++) {
        if ((mask & (1 << city)) == 0) {
            int newAns = graph[pos][city] +
                         tsp(mask | (1 << city), city);
            if (newAns < ans) {
                ans = newAns;
                parent[mask][pos] = city;   // store next city
            }
        }
    }
    dp[mask][pos] = ans;
    return ans;
}

void printPath() {
    int mask = 1;
    int pos = 0;
    cout << "Path: 0 ";
    while (mask != (1 << n) - 1) {
        int next = parent[mask][pos];
        cout << "-> " << next << " ";
        mask = mask | (1 << next);
        pos = next;
    }
    cout << "-> 0";   // return to start
}

int main() {
    cout << "Enter number of cities: ";
    cin >> n;
    cout << "Enter distance matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];
    // Initialize dp
    for (int i = 0; i < (1 << n); i++)
        for (int j = 0; j < n; j++)
            dp[i][j] = -1;
    int result = tsp(1, 0);
    cout << "\nMinimum Cost = " << result << endl;
    printPath();
    return 0;
}

/*
========================================================
   TRAVELLING SALESPERSON PROBLEM (TSP) - DP (Bitmask)
========================================================

WHAT IS TSP?
  A salesperson must visit n cities EXACTLY ONCE and return to the starting city.
  Find the route with MINIMUM total travel cost.
  TSP is NP-Hard - no known polynomial-time exact solution exists.

APPROACH USED: Dynamic Programming with BITMASK
  Instead of trying all (n-1)! permutations (brute force),
  we use bitmasks to represent which cities have been visited,
  dramatically reducing repeated computation via memoization.

BITMASK CONCEPT:
  An integer 'mask' where bit i = 1 means city i has been visited.
  Example (4 cities): mask = 0101 (binary) = 5 (decimal) means cities 0 and 2 visited.
  All cities visited: mask = (1 << n) - 1 = 1111 = 15 for n=4.

ALGORITHM - STEP BY STEP:
  Step 1: Start at city 0. Set mask = 1 (only city 0 visited).
  Step 2: tsp(mask, pos) returns minimum cost to complete the tour
          starting from 'pos' with cities in 'mask' already visited.
  Step 3: BASE CASE: If mask = (1<<n)-1 (all cities visited),
          return cost to go back to city 0: graph[pos][0].
  Step 4: For each unvisited city 'city':
            If bit 'city' is NOT set in mask:
              newCost = graph[pos][city] + tsp(mask | (1<<city), city)
              Track minimum and store parent for path reconstruction.
  Step 5: Memoize in dp[mask][pos] to avoid re-solving same states.
  Step 6: printPath() reconstructs the actual tour using parent[mask][pos].

STATE REPRESENTATION:
  dp[mask][pos] = minimum cost to complete the tour when:
                  - 'mask' indicates which cities are already visited
                  - 'pos' is the current city

EXAMPLE TRACE (4 cities):
  Input: graph[4][4] = {0,10,15,20 / 5,0,9,10 / 6,13,0,12 / 8,8,9,0}
  tsp(0001, 0): tries cities 1,2,3 as next
    tsp(0011, 1): tries cities 2,3 as next
      ... recursively explores all routes
  Minimum Cost = 35, Path: 0->1->3->2->0

TIME COMPLEXITY:  O(2^n * n^2)
  2^n possible masks x n positions x n transitions each.

SPACE COMPLEXITY: O(2^n * n)
  For dp[][] and parent[][] tables.

VIVA QUESTIONS & ANSWERS:
  Q: What is TSP? Why is it important?
  A: TSP finds the shortest Hamiltonian circuit (visit all cities once and return).
     It is NP-Hard, meaning no polynomial solution is known. It models delivery
     routing, circuit board drilling, genome sequencing, etc.

  Q: What is the brute force complexity of TSP?
  A: O(n!) — trying all permutations of cities. Completely infeasible for large n.

  Q: How does bitmask DP improve over brute force?
  A: DP with bitmask reduces complexity to O(2^n * n^2) by memoizing sub-problems.
     States (mask, pos) are computed only once, avoiding redundant recalculations.

  Q: What does the mask represent?
  A: A bitmask where bit i = 1 means city i has been visited in the current path.

  Q: What is the base case and what does it do?
  A: When mask = (1<<n)-1 (all cities visited), return the cost of going back
     to city 0. This completes the Hamiltonian circuit.

  Q: How is the path printed?
  A: The parent[][] array stores which city was chosen at each (mask, pos) state.
     We trace from start: (mask=1, pos=0) -> follow parent to reconstruct tour.

  Q: How is TSP-DP different from TSP-Branch & Bound?
  A: DP (Bitmask): Solves ALL sub-problems and stores them; guaranteed optimal.
     Branch & Bound: Prunes search tree using lower bounds; faster in practice
     for many inputs but worst case is still exponential.

  Q: Can TSP-DP be used for large n?
  A: No. For n=20, 2^20 * 20 = ~20 million states (manageable).
     For n=30, it becomes 30 billion+ states — infeasible.
     For large n, approximation algorithms (like Christofides) are used.

REAL-WORLD APPLICATIONS:
  1. Delivery & Logistics: Minimizing courier travel distance (UPS, FedEx route planning).
  2. Airline Route Planning: Optimal stopovers for minimum fuel/cost.
  3. PCB Manufacturing: Drilling holes in optimal order to minimize drill movement.
  4. DNA Sequencing: Finding the shortest superstring covering all gene fragments.

TSP-DP: O(2^n * n^2) time and O(2^n * n) space.
Sample Output:
  Minimum Cost = 35
  Path: 0 -> 1 -> 3 -> 2 -> 0
*/
