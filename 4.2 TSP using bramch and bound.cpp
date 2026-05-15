#include <iostream>
#include <climits>
using namespace std;
#define INF INT_MAX
#define MAX 10
int n;
int finalPath[MAX];
bool visited[MAX];
int finalCost = INF;

// copy current path to final path
void copyPath(int currPath[]) {
    for (int i = 0; i < n; i++)
        finalPath[i] = currPath[i];
}

// find minimum edge cost from a city
int firstMin(int graph[MAX][MAX], int i) {
    int min = INF;
    for (int j = 0; j < n; j++) {
        if (i != j && graph[i][j] < min)
            min = graph[i][j];
    }
    return min;
}

// find second minimum edge cost
int secondMin(int graph[MAX][MAX], int i) {
    int first = INF, second = INF;
    for (int j = 0; j < n; j++) {
        if (i == j) continue;
        if (graph[i][j] <= first) {
            second = first;
            first = graph[i][j];
        }
        else if (graph[i][j] <= second) {
            second = graph[i][j];
        }
    }
    return second;
}

// recursive function
void TSPRec(int graph[MAX][MAX], int currBound, int currWeight,
            int level, int currPath[]) {
    if (level == n) {
        if (graph[currPath[level - 1]][currPath[0]] != 0) {
            int currRes = currWeight +
                          graph[currPath[level - 1]][currPath[0]];
            if (currRes < finalCost) {
                finalCost = currRes;
                copyPath(currPath);
            }
        }
        return;
    }
    for (int i = 0; i < n; i++) {
        if (graph[currPath[level - 1]][i] != 0 && !visited[i]) {
            int tempBound = currBound;
            currWeight += graph[currPath[level - 1]][i];
            int boundReduction;
            if (level == 1)
                boundReduction = (firstMin(graph, currPath[level - 1]) +
                                  firstMin(graph, i)) / 2;
            else
                boundReduction = (secondMin(graph, currPath[level - 1]) +
                                  firstMin(graph, i)) / 2;
            currBound -= boundReduction;
            if (currBound + currWeight < finalCost) {
                currPath[level] = i;
                visited[i] = true;
                TSPRec(graph, currBound, currWeight, level + 1, currPath);
            }
            // backtrack
            currWeight -= graph[currPath[level - 1]][i];
            currBound = tempBound;
            for (int j = 0; j < n; j++)
                visited[j] = false;
            for (int j = 0; j < level; j++)
                visited[currPath[j]] = true;
        }
    }
}

// main function
void TSP(int graph[MAX][MAX]) {
    int currPath[MAX];
    int currBound = 0;
    for (int i = 0; i < n; i++)
        currBound += (firstMin(graph, i) + secondMin(graph, i));
    currBound = (currBound % 2 == 0) ? currBound / 2 : currBound / 2 + 1;
    for (int i = 0; i < n; i++)
        visited[i] = false;
    currPath[0] = 0;
    visited[0] = true;
    TSPRec(graph, currBound, 0, 1, currPath);
}

int main() {
    int graph[MAX][MAX];
    cout << "Enter number of cities: ";
    cin >> n;
    cout << "Enter distance matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];
    TSP(graph);
    cout << "\nMinimum Cost = " << finalCost << endl;
    cout << "Path: ";
    for (int i = 0; i < n; i++)
        cout << finalPath[i] << " -> ";
    cout << "0";
    return 0;
}

/*
========================================================
    TSP USING BRANCH AND BOUND (B&B)
========================================================

WHAT IS BRANCH AND BOUND?
  Branch and Bound is an algorithm design paradigm for solving optimization problems.
  It systematically explores a search tree (branching) but PRUNES branches that
  cannot possibly lead to a better solution than the best found so far (bounding).
  It guarantees an OPTIMAL solution while being faster than brute force in practice.

KEY CONCEPTS:
  currBound  = Lower bound estimate on the cost of completing the tour from current state.
  currWeight = Actual cost of the path chosen so far.
  finalCost  = Best (minimum) complete tour cost found so far.
  Pruning condition: if currBound + currWeight >= finalCost, prune this branch.

HOW IS THE LOWER BOUND (currBound) COMPUTED?
  For a TSP lower bound, we use the fact that each city needs AT LEAST
  2 edges (one to enter, one to leave). So the minimum possible cost from any city
  is at least (first_min + second_min) / 2.

  Initial bound = Sum over all cities of (firstMin(city) + secondMin(city)) / 2
  This is a lower bound because every Hamiltonian cycle must use at least
  one edge into and one edge out of each city.

  As we FIX an edge (choose city i -> city j), the bound is REDUCED by:
    (secondMin(current_city) + firstMin(next_city)) / 2
    (secondMin because one edge from current city is now fixed;
     firstMin for the next city since we just entered it)

ALGORITHM - STEP BY STEP:
  Step 1: Compute initial lower bound using firstMin and secondMin of all cities.
  Step 2: Start at city 0 (visited[0] = true, currPath[0] = 0).
  Step 3: In TSPRec(graph, currBound, currWeight, level, currPath):
            BASE CASE: level == n (all cities visited)
              Add cost to return to city 0.
              If total < finalCost, update finalCost and save path.
            RECURSIVE CASE: Try each unvisited city i:
              a) Add edge weight to currWeight.
              b) Reduce currBound based on bound formula.
              c) PRUNE if currBound + currWeight >= finalCost (no improvement possible).
              d) If not pruned: recurse deeper (level+1).
              e) BACKTRACK: restore currWeight, currBound, visited[].
  Step 4: After TSP() returns, finalCost and finalPath hold the optimal tour.

DIFFERENCE FROM TSP-DP (BITMASK):
  TSP-DP:          Computes and stores ALL sub-problems. Top-down with memoization.
                   Space = O(2^n * n). Always fills entire DP table.
  TSP-B&B:         Explores sub-problems but PRUNES bad branches.
                   Does NOT guarantee to fill the full tree; skips branches early.
                   Can be much faster in practice but has same worst-case complexity.

TIME COMPLEXITY:  O(n^2 * 2^n) worst case (same as DP), but much better in practice.
SPACE COMPLEXITY: O(n^2) for recursion stack and path arrays.

VIVA QUESTIONS & ANSWERS:
  Q: What is Branch and Bound?
  A: A technique that divides the problem into sub-problems (branching) and
     uses lower bound estimates to eliminate sub-problems that cannot yield
     a better solution than the current best (bounding/pruning).

  Q: What is the lower bound used in this code?
  A: For each city, the minimum cost to enter and leave is at least
     (firstMin + secondMin) / 2. Summing this for all cities gives the
     initial lower bound. It is updated (reduced) as edges are fixed.

  Q: Why use secondMin instead of firstMin when reducing the bound?
  A: When we have already fixed one edge going out of a city, that city
     now must use the SECOND cheapest edge as its outgoing edge (the first
     is already committed). Hence secondMin.

  Q: What is the pruning condition and why does it work?
  A: If currBound + currWeight >= finalCost, we know that even in the BEST
     possible completion from this state, we cannot do better than finalCost.
     So this branch is abandoned without further exploration.

  Q: How is backtracking done in B&B?
  A: We restore currWeight by subtracting the added edge, restore currBound
     to its saved value (tempBound), and reset visited[] to reflect only the
     cities in currPath up to the current level.

  Q: What is the difference between B&B and backtracking?
  A: Backtracking (like N-Queens): prunes based on FEASIBILITY (constraint violation).
     Branch and Bound: prunes based on OPTIMALITY (cost lower bound comparison).
     B&B is used for optimization problems; backtracking for constraint satisfaction.

  Q: Compare TSP-DP and TSP-B&B.
  A: DP solves and stores all 2^n * n sub-problems (top-down memoization).
     B&B prunes the search tree and does not explore all states.
     DP is better when most sub-problems are useful; B&B is better when
     the pruning is aggressive (many branches cut early).

REAL-WORLD APPLICATIONS:
  1. Delivery Routing: Courier companies finding optimal city visit order.
  2. Airline Route Planning: Optimal flight paths across cities.
  3. PCB Manufacturing: Drill head visiting all holes with minimum travel.
  4. Vehicle Routing Problems: Fleet management and logistics optimization.

Sample Output (4 cities):
  Minimum Cost = 39
  Path: 0 -> 1 -> 2 -> 3 -> 0

DP vs B&B Summary:
  DP:  Solve and store all subproblems (guaranteed complete)
  B&B: Explore smartly and prune bad paths early (faster in practice)
*/
