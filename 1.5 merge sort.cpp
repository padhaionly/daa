#include <iostream>
using namespace std;

void merge(int arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int L[n1], R[n2];

    for(int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for(int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while(i < n1 && j < n2)
    {
        if(L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while(i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while(j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(int arr[], int left, int right)
{
    if(left < right)
    {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int main()
{
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    int arr[n];
    cout << "Enter elements:\n";
    for(int i = 0; i < n; i++)
        cin >> arr[i];

    mergeSort(arr, 0, n - 1);

    cout << "\nSorted array:\n";
    for(int i = 0; i < n; i++)
        cout << arr[i] << " ";

    return 0;
}

/*
=============================================================================
                   VIVA EXPLANATION - MERGE SORT
=============================================================================

PROBLEM STATEMENT:
   Sort an array of n integers using Merge Sort, a classic Divide and
   Conquer algorithm that guarantees O(n log n) time in all cases.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Divide and Conquer (DAC)
-----------------------------------------------------------------------------

--- THREE PHASES OF DIVIDE AND CONQUER IN MERGE SORT ---

   1. DIVIDE:
      Split the array at the midpoint: mid = (left + right) / 2
      This creates two halves: arr[left..mid] and arr[mid+1..right]

   2. CONQUER:
      Recursively apply mergeSort on each half.
      Base case: a single element (left == right) is already sorted.

   3. COMBINE (MERGE):
      Merge the two sorted halves back into one sorted sequence.
      This is the key step — where the actual work happens.

--- STEP-BY-STEP: mergeSort(arr, left, right) ---

   If left >= right → already sorted (base case), return.
   Otherwise:
      mid = (left + right) / 2
      mergeSort(arr, left, mid)       // sort left half
      mergeSort(arr, mid+1, right)    // sort right half
      merge(arr, left, mid, right)    // merge the two halves

--- STEP-BY-STEP: merge(arr, left, mid, right) ---

   1. Create two temporary arrays:
      L[0..n1-1] = copy of arr[left..mid]
      R[0..n2-1] = copy of arr[mid+1..right]

   2. Use three pointers:
      i → current index in L
      j → current index in R
      k → current index in arr (where we write merged output)

   3. Compare L[i] and R[j]:
      - Place the smaller one into arr[k], advance that pointer and k.
      - Repeat until one array is exhausted.

   4. Copy remaining elements of L (if any) into arr.
   5. Copy remaining elements of R (if any) into arr.

--- TRACE EXAMPLE ---

   Array: [38, 27, 43, 3, 9, 82, 10]

   Divide:
   [38,27,43,3] and [9,82,10]

   [38,27] and [43,3] → [27,38] and [3,43] → merge → [3,27,38,43]
   [9,82] and [10]   → [9,82]  and [10]   → merge → [9,10,82]

   Final merge [3,27,38,43] + [9,10,82]:
   Compare 3<9 → [3], 27>9 → [3,9], 27>10 → [3,9,10], 27<82 → [3,9,10,27]
   → [3,9,10,27,38] → [3,9,10,27,38,43] → [3,9,10,27,38,43,82]  ✓

--- RECURSION TREE ---

   Level 0:            [38,27,43,3,9,82,10]          (n=7)
   Level 1:     [38,27,43,3]    [9,82,10]             (n=4, n=3)
   Level 2:   [38,27] [43,3]  [9,82] [10]             (n=2, n=2, n=2, n=1)
   Level 3:  [38][27][43][3]  [9][82]                 (n=1 each — base case)

   Each level does O(n) total work (merging).
   There are O(log n) levels.
   Total: O(n log n)

--- COMPLEXITY ANALYSIS ---

   Recurrence Relation: T(n) = 2·T(n/2) + O(n)

   Solving by Master Theorem (Case 2: a=2, b=2, f(n)=O(n), log₂2=1):
      T(n) = O(n log n)

   Case          | Time Complexity | Reason
   --------------|-----------------|------------------------------------
   Best Case     | O(n log n)      | Always divides and merges equally
   Average Case  | O(n log n)      | Same structure regardless of input
   Worst Case    | O(n log n)      | Even reverse-sorted input: same

   Space Complexity: O(n)
   - Temporary arrays L[] and R[] together hold all n elements at any level.
   - Recursion stack takes O(log n) additional space.

--- MERGE SORT vs QUICKSORT ---

   Property         | Merge Sort        | QuickSort
   -----------------|-------------------|---------------------------
   Worst Case       | O(n log n)        | O(n²) (standard)
   Average Case     | O(n log n)        | O(n log n)
   Space            | O(n) extra        | O(log n) stack only
   Stable           | YES               | NO (standard)
   Best for         | Linked lists, ext | Arrays, in-memory
   Cache behavior   | Poor (copies)     | Better (in-place)

--- KEY VIVA POINTS ---

Q: What is the recurrence relation for Merge Sort?
A: T(n) = 2T(n/2) + O(n). The 2T(n/2) is for two recursive calls on
   halves, and O(n) is for the merge step. Solution: O(n log n).

Q: Why is Merge Sort O(n log n) in ALL cases?
A: Unlike QuickSort, it always divides exactly in half regardless of data.
   So the recursion tree always has log n levels, each with O(n) work.

Q: Why is Merge Sort preferred for Linked Lists?
A: Merge Sort doesn't require random access — it only needs sequential
   traversal and pointer manipulation. QuickSort's partition needs
   random access, making it poor for linked lists.

Q: What does "stable sort" mean? Is Merge Sort stable?
A: Stable means equal elements retain their original relative order.
   Merge Sort is stable because when L[i] == R[j], we pick L[i] first
   (the `L[i] <= R[j]` condition), preserving left-to-right order.

Q: What is the space complexity and why?
A: O(n) because the merge step creates temporary arrays L and R that
   together hold up to n elements. This is the main drawback vs QuickSort.

Q: What is the base case of Merge Sort?
A: When left >= right, meaning the sub-array has 0 or 1 element.
   A single element is trivially sorted, so we return immediately.

=============================================================================
*/
