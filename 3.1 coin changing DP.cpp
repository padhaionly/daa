#include <iostream>
using namespace std;
int main() {
    int n, V;
    cout << "Enter number of coin types: ";
    cin >> n;
    int coin[n];
    cout << "Enter coin denominations:\n";
    for(int i = 0; i < n; i++)
        cin >> coin[i];
    cout << "Enter amount: ";
    cin >> V;
    int dp[V+1];
    dp[0] = 0;
    for(int i = 1; i <= V; i++)
        dp[i] = 100000;   // large number
    for(int i = 1; i <= V; i++) {
        for(int j = 0; j < n; j++) {
            if(coin[j] <= i) {
                if(dp[i] > dp[i - coin[j]] + 1)
                    dp[i] = dp[i - coin[j]] + 1;
            }
        }
    }
    cout << "Minimum coins (DP): " << dp[V];
    return 0;
}

/*
========================================================
          COIN CHANGE - DYNAMIC PROGRAMMING
========================================================

WHAT IS THIS PROBLEM?
  Given a set of coin denominations and a target amount V,
  find the MINIMUM number of coins needed to make exactly V.
  You can use each coin any number of times (unbounded).

ALGORITHM - STEP BY STEP:
  Step 1: Create a dp[] array of size V+1.
          dp[i] = minimum coins needed to make amount i.
  Step 2: Set dp[0] = 0 (zero coins needed for amount 0).
          Set all dp[1..V] = infinity (large number = 100000).
  Step 3: For each amount i from 1 to V:
            For each coin denomination coin[j]:
              If coin[j] <= i (coin fits in current amount):
                dp[i] = min(dp[i], dp[i - coin[j]] + 1)
                (i.e., use 1 coin of type j, then optimally solve remainder)
  Step 4: dp[V] = answer (minimum coins to make amount V).

WHY DYNAMIC PROGRAMMING?
  Greedy fails here! Example: coins = {1, 3, 4}, V = 6
    Greedy picks 4 first -> 4+1+1 = 3 coins (WRONG)
    DP finds: 3+3 = 2 coins (CORRECT)
  DP tries all combinations and stores best sub-results, avoiding re-computation.

RECURRENCE RELATION:
  dp[i] = min(dp[i - coin[j]] + 1)   for all coin[j] <= i

EXAMPLE TRACE: coins = {1, 3, 4}, V = 6
  dp[0]=0, dp[1]=1(1), dp[2]=2(1+1), dp[3]=1(3), dp[4]=1(4),
  dp[5]=2(4+1), dp[6]=2(3+3)
  Answer = 2

TIME COMPLEXITY:  O(n * V)
  n = number of coin types, V = target amount
  We fill V cells, and for each cell we check n coins.

SPACE COMPLEXITY: O(V)
  We only use the dp[] array of size V+1.

VIVA QUESTIONS & ANSWERS:
  Q: Why not use greedy for coin change?
  A: Greedy always picks the largest coin first, which does not always give
     the minimum count. For example with coins {1,3,4} and amount 6,
     greedy gives 4+1+1=3 coins but DP finds 3+3=2 coins.

  Q: What does dp[i] store?
  A: dp[i] stores the minimum number of coins required to make amount i.

  Q: Why is dp[0] = 0?
  A: Zero coins are needed to make an amount of zero.

  Q: What does dp[i] = dp[i - coin[j]] + 1 mean?
  A: It means: use one coin of denomination coin[j], and optimally solve
     the remaining amount (i - coin[j]). The +1 counts the current coin.

  Q: What is the difference between Coin Change (min coins) and 0/1 Knapsack?
  A: Coin Change allows reuse of coins (unbounded), and minimizes count.
     0/1 Knapsack uses each item at most once, and maximizes value.

  Q: What if amount cannot be formed?
  A: dp[V] remains 100000 (infinity), indicating no valid combination exists.

REAL-WORLD APPLICATIONS:
  1. ATM cash dispensing: Minimize number of currency notes given.
  2. Vending machines: Give minimum change to a customer.
  3. Financial systems: Breaking amounts into denominations efficiently.

O(nV) - Time Complexity, V = targeted amount
*/
