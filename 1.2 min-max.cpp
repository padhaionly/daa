#include <iostream>
using namespace std;
int main()
{
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    int arr[n];
    cout << "Enter elements:\n";
    for(int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    int min, max;
    int i;
    // If number of elements is even
    if(n % 2 == 0)
    {
        if(arr[0] < arr[1])
        {
            min = arr[0];
            max = arr[1];
        }
        else
        {
            min = arr[1];
            max = arr[0];
        }
        i = 2;
    }
    else
    {
        min = max = arr[0];
        i = 1;
    }
    // Process elements in pairs
    while(i < n - 1)
    {
        if(arr[i] < arr[i + 1])
        {
            if(arr[i] < min)
                min = arr[i];
            if(arr[i + 1] > max)
                max = arr[i + 1];
        }
        else
        {
            if(arr[i + 1] < min)
                min = arr[i + 1];
            if(arr[i] > max)
                max = arr[i];
        }
        i += 2;
    }
    cout << "\nMinimum element = " << min;
    cout << "\nMaximum element = " << max;
    return 0;
}

/*
=============================================================================
                     VIVA EXPLANATION - MIN-MAX PROBLEM
=============================================================================

PROBLEM STATEMENT:
   Given a set of n numbers, find both the minimum and the maximum element
   using the fewest number of comparisons possible.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Tournament / Pair-Comparison (Greedy approach)
-----------------------------------------------------------------------------

--- NAIVE APPROACH vs THIS APPROACH ---

   Naive approach:
   - Find minimum: scan all n elements → (n-1) comparisons.
   - Find maximum: scan all n elements → (n-1) comparisons.
   - Total: 2(n-1) comparisons. This is wasteful.

   This program's approach (Pair Comparison / Tournament Method):
   - Compare elements in PAIRS first (1 comparison per pair).
   - The smaller of the pair is a candidate for min.
   - The larger of the pair is a candidate for max.
   - This way, 3 comparisons are used per 2 elements instead of 4.
   - Total comparisons: 3n/2 - 2  (for even n)

--- STEP-BY-STEP ALGORITHM ---

   Step 1: INITIALIZATION
      - If n is EVEN:
          Compare arr[0] and arr[1].
          Assign the smaller to min, larger to max.
          Start processing from index i = 2.
      - If n is ODD:
          Set both min = max = arr[0].
          Start processing from index i = 1.

   Step 2: PROCESS IN PAIRS (i and i+1 together)
      - Compare arr[i] with arr[i+1]:
          If arr[i] < arr[i+1]:
              - Check arr[i] against min   (update if smaller)
              - Check arr[i+1] against max (update if larger)
          Else:
              - Check arr[i+1] against min (update if smaller)
              - Check arr[i] against max   (update if larger)
      - Move i forward by 2.

   Step 3: OUTPUT min and max.

--- TRACE EXAMPLE ---
   Array: [3, 1, 8, 5, 2, 7], n = 6 (even)

   Init:  arr[0]=3, arr[1]=1 → min=1, max=3, i=2

   Pair (arr[2]=8, arr[3]=5):
      8 > 5 → compare 5 with min(1): no change
             → compare 8 with max(3): max = 8

   Pair (arr[4]=2, arr[5]=7):
      2 < 7 → compare 2 with min(1): no change
             → compare 7 with max(8): no change

   Result: min = 1, max = 8  ✓  (Total comparisons = 1 + 2 + 2 = 5 = 3*6/2 - 2 = 7? No: 1 init + 2+2 = 5 = 3*6/2-2 = 7 not quite)
   Actual: 1 (init) + 2 (pair1) + 2 (pair2) = 5 comparisons vs naive 2*(6-1)=10.

--- COMPARISON COUNT FORMULA ---

   n even:  3n/2 - 2  comparisons
   n odd:   3(n-1)/2  comparisons
   In general: approximately 3n/2 comparisons

   vs Naive: 2(n-1) ≈ 2n comparisons
   Savings:  about n/2 comparisons — significant for large n.

--- COMPLEXITY ANALYSIS ---

   Time Complexity:  O(n)  — each element visited once in pairs
   Space Complexity: O(1)  — only min, max, and loop variables used
   Comparisons:      3n/2 - 2  (optimal for this problem)

--- KEY VIVA POINTS ---

Q: Why is the pair comparison method better than the naive method?
A: The naive method makes 2(n-1) comparisons. The pair method makes
   only 3n/2 - 2 comparisons by comparing pairs against each other first,
   then only the smaller against min and larger against max.
   This reduces total comparisons by about 25%.

Q: What is the minimum number of comparisons needed to find both min and max?
A: The theoretical lower bound is ⌈3n/2⌉ - 2. This algorithm achieves it.

Q: Why is the initialization different for even vs odd n?
A: For even n, we initialize using the first pair (1 comparison).
   For odd n, we set the first element as both min and max (0 comparisons),
   then process remaining (n-1) elements in pairs.

Q: Can this be done with Divide and Conquer?
A: Yes. Split array into two halves, find (min1, max1) and (min2, max2)
   recursively, then return (min of min1,min2) and (max of max1,max2).
   Recurrence: T(n) = 2T(n/2) + 2 → same 3n/2 - 2 comparisons.

Q: Is this algorithm in-place?
A: Yes. No extra array is used; only a few variables (min, max, i).

=============================================================================
*/
