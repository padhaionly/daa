#include <iostream>
using namespace std;
int main() {
    int n, m;
    cout << "Enter number of items: ";
    cin >> n;
    int weight[n], value[n];
    cout << "Enter weights of items:\n";
    for(int i = 0; i < n; i++)
        cin >> weight[i];
    cout << "Enter values of items:\n";
    for(int i = 0; i < n; i++)
        cin >> value[i];
    cout << "Enter capacity of knapsack: ";
    cin >> m;
    int dp[n+1][m+1];
    // Initialize table
    for(int i = 0; i <= n; i++) {
        for(int w = 0; w <= m; w++) {
            if(i == 0 || w == 0)
                dp[i][w] = 0;
            else if(weight[i-1] <= w) {
                int include = value[i-1] + dp[i-1][w - weight[i-1]];
                int exclude = dp[i-1][w];
                dp[i][w] = max(include, exclude);
            }
            else
                dp[i][w] = dp[i-1][w];
        }
    }
    cout << "\nMaximum Profit: " << dp[n][m];
    return 0;
}

/*
========================================================
          0/1 KNAPSACK - DYNAMIC PROGRAMMING
========================================================

WHAT IS THE PROBLEM?
  Given n items each with a weight and a value, and a knapsack of capacity m,
  select items such that:
    - Total weight does NOT exceed capacity m
    - Total value is MAXIMIZED
  CONSTRAINT: Each item can be taken AT MOST ONCE (0 = exclude, 1 = include).
  This is why it is called "0/1" Knapsack.

ALGORITHM - STEP BY STEP:
  Step 1: Build a 2D DP table dp[n+1][m+1].
          dp[i][w] = maximum value using first i items with capacity w.
  Step 2: Base cases:
            dp[0][w] = 0 for all w (no items = no value)
            dp[i][0] = 0 for all i (zero capacity = no items fit)
  Step 3: For each item i (1 to n) and each capacity w (1 to m):
            CASE A - Item is too heavy (weight[i-1] > w):
              dp[i][w] = dp[i-1][w]  (cannot include item, skip it)
            CASE B - Item can fit (weight[i-1] <= w):
              include = value[i-1] + dp[i-1][w - weight[i-1]]
              exclude = dp[i-1][w]
              dp[i][w] = max(include, exclude)
  Step 4: Answer = dp[n][m]

RECURRENCE RELATION:
  dp[i][w] = dp[i-1][w]                              if weight[i] > w
  dp[i][w] = max(dp[i-1][w], value[i] + dp[i-1][w-weight[i]])  otherwise

EXAMPLE TRACE:
  Items: weight={2,3,4}, value={3,4,5}, capacity=5
  dp table (rows=items, cols=capacity):
       0  1  2  3  4  5
  i=0: 0  0  0  0  0  0
  i=1: 0  0  3  3  3  3   (item1: w=2,v=3)
  i=2: 0  0  3  4  4  7   (item2: w=3,v=4)
  i=3: 0  0  3  4  5  7   (item3: w=4,v=5)
  Maximum Profit = dp[3][5] = 7 (item1 + item2)

WHY DP AND NOT GREEDY?
  Greedy (pick by value/weight ratio) does not always give optimal answer
  because items cannot be split (0/1 constraint).
  Example: items (w=3,v=4) and (w=4,v=5), capacity=5
    Greedy picks (w=3,v=4) and cannot fit the other -> value=4
    DP tries both and finds value=4 is max here (same), but in general
    DP handles cases where greedy fails by trying all combinations.

TIME COMPLEXITY:  O(n * m)
  Fill n*m cells in the DP table.

SPACE COMPLEXITY: O(n * m)
  The entire DP table is stored.

VIVA QUESTIONS & ANSWERS:
  Q: Why is it called 0/1 Knapsack?
  A: Because each item is either fully taken (1) or not taken (0).
     You cannot take a fraction of an item.

  Q: What is the difference between 0/1 Knapsack and Fractional Knapsack?
  A: 0/1 Knapsack: Items are indivisible; solved by DP; may not fill capacity fully.
     Fractional Knapsack: Items can be broken into fractions; solved by Greedy
     (sort by value/weight ratio and take greedily); always optimal.

  Q: What does dp[i][w] represent?
  A: Maximum total value achievable using the first i items with weight capacity w.

  Q: What happens when weight[i-1] > w?
  A: The item is too heavy to include, so we carry forward the best value
     from previous items: dp[i][w] = dp[i-1][w].

  Q: How do you trace back which items were selected?
  A: Start at dp[n][m]. If dp[i][w] != dp[i-1][w], item i was included.
     Move to dp[i-1][w - weight[i-1]] and repeat.

  Q: Can 0/1 Knapsack be solved in less than O(nm) space?
  A: Yes. Using a 1D dp array of size m+1 and iterating capacity from m to 0
     (right to left) ensures each item is used at most once. Space = O(m).

REAL-WORLD APPLICATIONS:
  1. Resource allocation: Assign tasks with limited CPU/memory.
  2. Budget planning: Select projects with limited budget for max return.
  3. Cargo loading: Load items in a ship/plane for maximum value within weight limit.
  4. Inventory management: Choose products to stock for maximum profit.

TC = SC = O(n*m)
n = number of items, m = knapsack capacity
*/
