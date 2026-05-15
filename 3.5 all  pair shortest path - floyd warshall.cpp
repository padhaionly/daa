#include <iostream>
using namespace std;
#define INF 99999
int main() {
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;
    int dist[n][n];
    cout << "Enter adjacency matrix (enter 99999 for INF):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> dist[i][j];
    // Floyd Warshall Algorithm
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }
    cout << "\nShortest Distance Matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << dist[i][j] << " ";
        cout << endl;
    }
    return 0;
}

/*
========================================================
  ALL-PAIRS SHORTEST PATH - FLOYD WARSHALL ALGORITHM
========================================================

WHAT IS THE PROBLEM?
  Given a weighted directed graph with n vertices, find the SHORTEST PATH
  between EVERY PAIR of vertices (i, j).
  Unlike Dijkstra (single source), Floyd-Warshall solves for ALL sources at once.

ALGORITHM - STEP BY STEP:
  Step 1: Initialize dist[][] with the input adjacency matrix.
          dist[i][j] = edge weight if edge exists, else INF (99999).
          dist[i][i] = 0 for all i (distance from vertex to itself = 0).
  Step 2: For each intermediate vertex k (0 to n-1):
            For each source vertex i (0 to n-1):
              For each destination vertex j (0 to n-1):
                Check if going through k gives a shorter path:
                  if dist[i][k] + dist[k][j] < dist[i][j]
                    dist[i][j] = dist[i][k] + dist[k][j]
  Step 3: After all k iterations, dist[i][j] = shortest path from i to j.

THE CORE IDEA:
  At each iteration of k, we ask:
  "Is the path from i -> j shorter if we go THROUGH vertex k?"
  We progressively allow more intermediate vertices (0, 1, 2, ..., n-1).
  After k iterations, dist[i][j] has the shortest path using vertices {0..k}.

RECURRENCE RELATION:
  dist_k[i][j] = min(dist_{k-1}[i][j],  dist_{k-1}[i][k] + dist_{k-1}[k][j])
  (Can be computed in-place since each k only reads dist[i][k] and dist[k][j]
   which are not updated within the same k iteration.)

EXAMPLE:
  Graph:  0->1 (3), 0->3 (7), 1->0 (8), 1->2 (2), 2->0 (5), 2->3 (1), 3->0 (2)
  After Floyd-Warshall, dist[0][3] might reduce from 7 to 6 (via 0->1->2->3 = 3+2+1=6).

NEGATIVE CYCLES:
  Floyd-Warshall can DETECT negative cycles:
  If dist[i][i] < 0 after the algorithm, there is a negative cycle involving i.

TIME COMPLEXITY:  O(n^3)
  Three nested loops each running n times.

SPACE COMPLEXITY: O(n^2)
  The dist[][] matrix.

VIVA QUESTIONS & ANSWERS:
  Q: What is the difference between Dijkstra and Floyd-Warshall?
  A: Dijkstra: Single-source shortest path; O((V+E)logV) with priority queue;
               does NOT work with negative edges.
     Floyd-Warshall: All-pairs shortest path; O(V^3); works with negative edges
               (but not negative cycles); simpler to implement.

  Q: Can Floyd-Warshall handle negative edge weights?
  A: YES, but NOT negative weight cycles. If a negative cycle exists,
     the algorithm will detect it (dist[i][i] becomes negative).

  Q: Why do we use 99999 instead of INT_MAX for infinity?
  A: To avoid integer overflow when adding two "infinity" values
     (INF + INF would overflow INT_MAX, giving a wrong negative number).

  Q: What does dist[i][j] represent after the algorithm?
  A: The shortest distance (minimum cost path) from vertex i to vertex j
     considering all intermediate vertices.

  Q: What does each iteration of k mean?
  A: In iteration k, we check if vertex k can serve as a useful intermediate
     node to shorten any path i -> j. After all iterations, all possible
     intermediates have been considered.

  Q: Is Floyd-Warshall a DP algorithm?
  A: YES. It uses dynamic programming where each sub-problem is the shortest
     path between a pair using a limited set of intermediate vertices.

  Q: What is the order of loops and does it matter?
  A: YES, the outermost loop MUST be k (intermediate vertex). If k is inner,
     the algorithm gives wrong results because we need all paths through
     {0..k-1} to be final before using k as intermediate.

REAL-WORLD APPLICATIONS:
  1. GPS / Navigation: Shortest path between every pair of locations.
  2. Network Routing: Shortest data path between every pair of routers.
  3. Social Network Analysis: Closeness and influence measurement between users.
  4. Airline / Railway Optimization: Cheapest route between all station pairs.
  5. Campus Layout Planning: Shortest walking paths between all buildings.

INF = 99999 (represents no direct edge)
O(n^3) - TC
O(n^2) - SC
*/
