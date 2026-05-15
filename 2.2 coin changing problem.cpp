#include <iostream>
using namespace std;

int main()
{
    int n;
    cout << "Enter number of denominations: ";
    cin >> n;

    int coins[n];
    cout << "Enter coin denominations:\n";
    for(int i = 0; i < n; i++)
        cin >> coins[i];

    int V;
    cout << "Enter amount to be paid: ";
    cin >> V;

    // Sort coins in descending order (Bubble Sort)
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(coins[i] < coins[j])
            {
                int temp = coins[i];
                coins[i] = coins[j];
                coins[j] = temp;
            }
        }
    }

    int count = 0;
    cout << "\nCoins used:\n";
    for(int i = 0; i < n; i++)
    {
        while(V >= coins[i])
        {
            V -= coins[i];
            cout << coins[i] << " ";
            count++;
        }
    }

    cout << "\n\nMinimum number of coins = " << count;
    return 0;
}

/*
=============================================================================
               VIVA EXPLANATION - COIN CHANGING PROBLEM (GREEDY)
=============================================================================

PROBLEM STATEMENT:
   Given a set of coin denominations and a target amount V, find the
   minimum number of coins needed to make exactly V using the greedy method.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Greedy Algorithm
-----------------------------------------------------------------------------

--- GREEDY STRATEGY ---

   The greedy choice: Always use the LARGEST coin denomination possible
   that does not exceed the remaining amount. Subtract it and repeat.

   Why this works (for standard denominations):
   - For canonical coin systems like {1, 5, 10, 25, 50} or {1, 2, 5, 10...},
     always picking the largest coin that fits gives the fewest coins.
   - This works because larger coins are multiples or well-related to
     smaller ones — the greedy choice never needs to be undone.

   IMPORTANT: Greedy does NOT always work for arbitrary denominations!
   Example: coins = {1, 3, 4}, amount = 6
   Greedy: 4+1+1 = 3 coins.
   Optimal: 3+3   = 2 coins. ← Greedy FAILS here.
   For arbitrary denominations, use Dynamic Programming.

--- STEP-BY-STEP ALGORITHM ---

   Step 1: Sort coin denominations in DESCENDING order (largest first).

   Step 2: Initialize count = 0 and iterate through sorted coins.

   Step 3: For each coin denomination coins[i]:
      - While V >= coins[i]:
           Use one coin of this denomination.
           Subtract coins[i] from V.
           Print the coin used.
           Increment count.

   Step 4: Move to the next (smaller) denomination.

   Step 5: Repeat until V = 0. Print total count.

--- TRACE EXAMPLE ---

   Denominations: {1, 5, 10, 25}, Amount V = 41

   Sorted (desc): {25, 10, 5, 1}

   Step: coins[0]=25: 41>=25 → use 25, V=16, count=1
                       16<25  → stop
   Step: coins[1]=10: 16>=10 → use 10, V=6,  count=2
                        6<10  → stop
   Step: coins[2]=5:   6>=5  → use 5,  V=1,  count=3
                        1<5   → stop
   Step: coins[3]=1:   1>=1  → use 1,  V=0,  count=4

   Coins used: 25 10 5 1
   Minimum number of coins = 4  ✓

--- TRACE WHERE GREEDY FAILS ---

   Denominations: {1, 3, 4}, Amount = 6
   Sorted (desc): {4, 3, 1}

   Greedy: use 4 → V=2, use 1 → V=1, use 1 → V=0. Count = 3.
   Optimal: use 3 → V=3, use 3 → V=0. Count = 2. ← DP gives this.

   So greedy fails for non-canonical coin systems.

--- COMPLEXITY ANALYSIS ---

   Step                | Complexity
   --------------------|-------------------
   Sorting (Bubble)    | O(n²)
   Greedy loop         | O(V/min_coin * n)
   Overall             | O(n²) sorting dominates for typical input

   Space Complexity: O(n)  — for the coins array

   Note: The inner `while` loop runs at most V/coins[i] times for each
   denomination, bounded by V in total. So greedy selection is O(n + V).

--- GREEDY vs DYNAMIC PROGRAMMING FOR COIN CHANGE ---

   Property             | Greedy           | Dynamic Programming
   ---------------------|------------------|-----------------------
   Works for            | Canonical systems | Any denomination set
   Time Complexity      | O(n log n + V)   | O(n × V)
   Space Complexity     | O(n)             | O(V) or O(n × V)
   Always optimal?      | NO               | YES
   Implementation       | Simple           | More complex

--- KEY VIVA POINTS ---

Q: What is the greedy strategy in the coin change problem?
A: At each step, use the largest coin denomination that does not exceed
   the remaining amount. This minimizes the number of coins used
   (for canonical coin systems).

Q: When does the greedy approach fail for coin change?
A: When coin denominations are not canonical (not multiples of each other
   in a structured way). Example: coins={1,3,4}, V=6: greedy gives 3 coins,
   but optimal is 2 coins (3+3). Use DP for arbitrary denominations.

Q: What coin systems guarantee greedy works?
A: Standard currency systems (e.g., Indian ₹ or US cents) where each
   denomination is roughly a multiple of the smaller ones.

Q: What is the time complexity of this code?
A: O(n²) due to bubble sort. With efficient sort: O(n log n + V).

Q: What data structure is typically used in a DP coin change solution?
A: A 1D DP array dp[0..V] where dp[j] = minimum coins to make amount j.
   Fill it bottom-up: dp[j] = min(dp[j], dp[j-coins[i]] + 1).

Q: Can this greedy give a non-optimal answer?
A: Yes — if the denomination set is arbitrary. The code works correctly
   only for canonical denomination sets like standard currency.

=============================================================================
*/
