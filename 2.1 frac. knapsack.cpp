#include <iostream>
using namespace std;

int main()
{
    int n;
    cout << "Enter number of items: ";
    cin >> n;

    float weight[n], value[n], ratio[n];

    cout << "Enter weights of items:\n";
    for(int i = 0; i < n; i++)
        cin >> weight[i];

    cout << "Enter values of items:\n";
    for(int i = 0; i < n; i++)
        cin >> value[i];

    float W;
    cout << "Enter capacity of knapsack: ";
    cin >> W;

    // Calculate value-to-weight ratio for each item
    for(int i = 0; i < n; i++)
        ratio[i] = value[i] / weight[i];

    // Sort items in descending order of ratio (Bubble Sort)
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(ratio[i] < ratio[j])
            {
                swap(ratio[i], ratio[j]);
                swap(weight[i], weight[j]);
                swap(value[i], value[j]);
            }
        }
    }

    float totalProfit = 0;
    for(int i = 0; i < n; i++)
    {
        if(W >= weight[i])
        {
            // Take the whole item
            totalProfit += value[i];
            W -= weight[i];
        }
        else
        {
            // Take fraction of the item
            totalProfit += ratio[i] * W;
            break;
        }
    }

    cout << "\nMaximum Profit = " << totalProfit;
    return 0;
}

/*
=============================================================================
               VIVA EXPLANATION - FRACTIONAL KNAPSACK PROBLEM
=============================================================================

PROBLEM STATEMENT:
   Given n items each with a weight and value, and a knapsack of capacity W,
   determine the maximum total value that can be placed in the knapsack.
   Unlike 0/1 Knapsack, fractions of items are allowed.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Greedy Algorithm
-----------------------------------------------------------------------------

--- GREEDY STRATEGY ---

   The greedy choice: At each step, pick the item with the
   HIGHEST value-to-weight ratio (value per unit weight).

   Why this works: Since we can take fractions, taking items with
   the highest value-density first always leads to the optimal solution.
   This greedy choice is provably optimal for the fractional version.

--- STEP-BY-STEP ALGORITHM ---

   Step 1: Compute ratio[i] = value[i] / weight[i] for each item.
           This is the "value density" or profit per unit weight.

   Step 2: Sort items in DESCENDING order of ratio.
           (Item with highest value per kg comes first.)
           Here, Bubble Sort is used — O(n²). In exams, O(n log n) sort
           like merge/quick sort is preferred.

   Step 3: Initialize totalProfit = 0, remaining capacity = W.

   Step 4: Iterate through sorted items:
      - If the whole item fits (W >= weight[i]):
           Add full value[i] to totalProfit.
           Subtract weight[i] from remaining W.
      - If item does NOT fully fit (W < weight[i]):
           Take a FRACTION of it: fraction = W / weight[i]
           Add ratio[i] * W (= value * fraction) to totalProfit.
           The knapsack is now full → break.

   Step 5: Print totalProfit.

--- TRACE EXAMPLE ---

   Items: [(w=10, v=60), (w=20, v=100), (w=30, v=120)], W = 50

   Ratios: 60/10=6, 100/20=5, 120/30=4

   Sorted by ratio (desc): Item1(r=6), Item2(r=5), Item3(r=4)

   Step 1: Take Item1 fully: profit=60,  W=50-10=40
   Step 2: Take Item2 fully: profit=160, W=40-20=20
   Step 3: Item3 weighs 30 > 20 → take fraction 20/30:
           profit += 4 * 20 = 80 → profit = 240

   Maximum Profit = 240 ✓

--- COMPLEXITY ANALYSIS ---

   Step                | Complexity
   --------------------|--------------------
   Compute ratios      | O(n)
   Sort (Bubble Sort)  | O(n²)    [practical in this code]
   Sort (efficient)    | O(n log n) [exam answer]
   Greedy selection    | O(n)
   Overall             | O(n²) here / O(n log n) with efficient sort

   Space Complexity: O(n)  — three arrays: weight[], value[], ratio[]

--- FRACTIONAL vs 0/1 KNAPSACK ---

   Property           | Fractional Knapsack | 0/1 Knapsack
   -------------------|---------------------|------------------
   Items allowed      | Fractions OK        | Whole items only
   Algorithm          | Greedy              | Dynamic Programming
   Time Complexity    | O(n log n)          | O(nW)
   Optimal substructure | Yes               | Yes
   Greedy works?      | YES (provably)      | NO
   Difficulty         | Easy               | Harder (DP needed)

--- KEY VIVA POINTS ---

Q: Why is the Greedy approach optimal for Fractional Knapsack?
A: Because we can take any fraction, it's always best to take as much
   as possible of the highest-ratio item first. This never needs to be
   reconsidered — the locally optimal choice is globally optimal.
   Proof: If we didn't take the highest-ratio item first, we could swap
   some fraction of it with a lower-ratio fraction and increase profit.

Q: Why doesn't Greedy work for 0/1 Knapsack?
A: In 0/1 Knapsack, you must take the whole item or none. The highest
   ratio item might leave wasted capacity that could be filled better
   by other combinations. Dynamic Programming is needed instead.

Q: What is the greedy choice here?
A: Always pick the item with the maximum value-to-weight ratio next.

Q: What does the ratio represent?
A: Value per unit weight — the "profit density". It tells us how much
   profit we get per kilogram of weight we use.

Q: What happens if no item fits partially (all fit fully)?
A: The loop ends naturally without hitting the `else` branch, and
   we get the optimal profit from a subset of items.

Q: What is the time complexity with an efficient sorting algorithm?
A: O(n log n) for sorting + O(n) for greedy = O(n log n) overall.

=============================================================================
*/
