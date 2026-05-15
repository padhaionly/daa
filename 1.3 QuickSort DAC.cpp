#include <iostream>
#include <ctime>
using namespace std;

void swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

// Insertion sort (used for small groups of up to 5 elements)
void insertionSort(int arr[], int left, int right)
{
    for(int i = left + 1; i <= right; i++)
    {
        int key = arr[i];
        int j = i - 1;
        while(j >= left && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Find median of a small group
int findMedian(int arr[], int left, int n)
{
    insertionSort(arr, left, left + n - 1);
    return arr[left + n/2];
}

// Median of Medians pivot selection
int medianOfMedians(int arr[], int left, int right)
{
    int n = right - left + 1;
    if(n <= 5)
        return findMedian(arr, left, n);
    int medians[(n+4)/5];
    for(int i = 0; i < n/5; i++)
        medians[i] = findMedian(arr, left + i*5, 5);
    if(n % 5 != 0)
        medians[n/5] = findMedian(arr, left + (n/5)*5, n%5);
    int size = (n+4)/5;
    return medianOfMedians(medians, 0, size - 1);
}

// Partition using chosen pivot
int partition(int arr[], int left, int right, int pivot)
{
    for(int i = left; i <= right; i++)
    {
        if(arr[i] == pivot)
        {
            swap(arr[i], arr[right]);
            break;
        }
    }
    int i = left;
    for(int j = left; j < right; j++)
    {
        if(arr[j] <= pivot)
        {
            swap(arr[i], arr[j]);
            i++;
        }
    }
    swap(arr[i], arr[right]);
    return i;
}

// Quick Sort using Median of Medians
void quickSort(int arr[], int left, int right)
{
    if(left < right)
    {
        int pivot = medianOfMedians(arr, left, right);
        int pos = partition(arr, left, right, pivot);
        quickSort(arr, left, pos - 1);
        quickSort(arr, pos + 1, right);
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
    clock_t start = clock();
    quickSort(arr, 0, n - 1);
    clock_t end = clock();
    cout << "\nSorted array:\n";
    for(int i = 0; i < n; i++)
        cout << arr[i] << " ";
    double time_taken = double(end - start) / CLOCKS_PER_SEC;
    cout << "\n\nTime taken: " << time_taken << " seconds";
    return 0;
}

/*
=============================================================================
              VIVA EXPLANATION - QUICKSORT (DIVIDE AND CONQUER)
                      with Median of Medians Pivot
=============================================================================

PROBLEM STATEMENT:
   Sort an array of n integers using QuickSort based on the
   Divide and Conquer paradigm, with an optimized pivot selection strategy
   (Median of Medians) to guarantee O(n log n) worst-case performance.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Divide and Conquer (DAC)
-----------------------------------------------------------------------------

--- OVERVIEW OF STANDARD QUICKSORT ---

   Standard QuickSort:
   1. Choose a pivot element (e.g., last element, first, or random).
   2. Partition the array so that all elements ≤ pivot are on the left,
      and all elements > pivot are on the right.
   3. Recursively sort the left and right sub-arrays.

   Problem with standard QuickSort:
   - If pivot is always the smallest or largest, one partition has 0 elements
     and the other has n-1 → worst case O(n²) (e.g., already sorted array).

--- THIS PROGRAM'S SOLUTION: MEDIAN OF MEDIANS ---

   To avoid worst case, a carefully chosen pivot is used:
   the MEDIAN OF MEDIANS. This guarantees a balanced split every time.

--- STEP-BY-STEP: MEDIAN OF MEDIANS ALGORITHM ---

   Step 1: Divide the array into groups of 5 elements.
           (Last group may have fewer than 5.)

   Step 2: Sort each group using Insertion Sort (fast for ≤5 elements).
           Find the median (middle element) of each group.

   Step 3: Collect all the medians into a new array.

   Step 4: Recursively find the median of those medians.
           This element is the pivot.

   Why this works: The chosen pivot is guaranteed to be between the
   30th and 70th percentile of the data, so each partition always
   has between 30% and 70% of elements. This ensures O(n log n) always.

--- STEP-BY-STEP: PARTITION (Lomuto-style) ---

   Given array segment [left..right] and pivot value:
   1. Find the pivot in the array and move it to arr[right].
   2. Set i = left (pointer for elements ≤ pivot).
   3. For each j from left to right-1:
      - If arr[j] ≤ pivot: swap arr[i] and arr[j], increment i.
   4. Swap arr[i] with arr[right] (place pivot at final position).
   5. Return i (pivot's final index).
   After partition: arr[left..i-1] ≤ pivot, arr[i]=pivot, arr[i+1..right] > pivot.

--- FUNCTIONS IN THIS CODE ---

   swap(a, b)             : Swaps two integers by reference.
   insertionSort(arr, l, r): Sorts a small segment [l..r]. Used within groups.
   findMedian(arr, l, n)  : Sorts n elements from index l, returns middle.
   medianOfMedians(arr,l,r): Recursively finds the good pivot.
   partition(arr, l, r, p): Partitions [l..r] around pivot p.
   quickSort(arr, l, r)   : Recursively applies DAC to sort the array.

--- TRACE EXAMPLE ---
   Array: [9, 3, 7, 1, 5], n=5
   medianOfMedians → group of 5 → sort → [1,3,5,7,9] → median = 5 (pivot)
   partition around 5:
      [3, 1] | [5] | [9, 7]
   Recurse left [3,1]: pivot=1 or 3 → sorted [1,3]
   Recurse right [9,7]: pivot=7 or 9 → sorted [7,9]
   Final: [1, 3, 5, 7, 9]

--- COMPLEXITY ANALYSIS ---

   Method               | Best     | Average  | Worst    | Space
   ---------------------|----------|----------|----------|----------
   Standard QuickSort   | O(nlogn) | O(nlogn) | O(n²)    | O(log n)
   QuickSort+Median/Med | O(nlogn) | O(nlogn) | O(nlogn) | O(log n)

   Recurrence with Median of Medians:
      T(n) = T(7n/10) + T(n/5) + O(n)  → resolves to O(n log n)

   Note: Median of Medians adds overhead (finding pivot takes O(n)),
   so constant factors are larger. In practice, randomized QuickSort
   is often preferred, but Median of Medians is theoretically optimal.

--- KEY VIVA POINTS ---

Q: What is the Divide and Conquer strategy?
A: Break the problem into smaller sub-problems of the same type (Divide),
   solve each sub-problem recursively (Conquer), and combine results (Combine).
   QuickSort: Divide by partitioning, Conquer by recursing, no Combine step.

Q: Why does standard QuickSort have O(n²) worst case?
A: If the pivot is always the largest or smallest element (e.g., sorted array
   with last-element pivot), each partition produces one sub-array of size n-1
   and one of size 0 → n recursive calls → O(n²) total work.

Q: How does Median of Medians fix this?
A: It selects a pivot guaranteed to split the array such that each side has
   at least 30% of elements. This ensures a balanced recursion tree of
   depth O(log n), giving worst-case O(n log n).

Q: Why group into 5s specifically?
A: Groups of 5 give the right balance — small enough for insertion sort to be
   fast (O(1) effectively), and the math shows the pivot lies in [30%, 70%].
   Groups of 3 don't give tight enough guarantees; groups of 7 work but add
   more overhead without benefit.

Q: What is the recurrence relation for QuickSort?
A: Standard (avg): T(n) = 2T(n/2) + O(n) → O(n log n)
   With Median of Medians: T(n) = T(7n/10) + T(n/5) + O(n) → O(n log n)

Q: Is QuickSort stable?
A: No. Equal elements may change their relative order during partitioning.
   Merge Sort is stable; QuickSort is not (in standard form).

Q: What does clock_t measure here?
A: It measures CPU time consumed by the sorting process, using clock()
   before and after, then dividing by CLOCKS_PER_SEC to get seconds.

=============================================================================
*/
