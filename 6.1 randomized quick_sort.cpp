#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

// Function to swap two numbers
void swap(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// Partition Function
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for(int j = low; j < high; j++) {
        if(arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// Randomized Partition
int randomPartition(int arr[], int low, int high) {
    int random = low + rand() % (high - low + 1);
    swap(arr[random], arr[high]);
    return partition(arr, low, high);
}

// Randomized Quick Sort
void randomizedQuickSort(int arr[], int low, int high) {
    if(low < high) {
        int pivot = randomPartition(arr, low, high);
        randomizedQuickSort(arr, low, pivot - 1);
        randomizedQuickSort(arr, pivot + 1, high);
    }
}

int main() {
    srand(time(0));
    int n;
    cout<<"Enter number of elements : ";
    cin>>n;
    int *arr = new int[n];
    cout<<"Enter array elements : "<<endl;
    for(int i = 0; i < n; i++) {
        cin>>arr[i];
    }
    randomizedQuickSort(arr, 0, n - 1);
    cout<<"\nSorted array is : ";
    for(int i = 0; i < n; i++) {
        cout<<arr[i]<<" ";
    }
    delete[] arr;
    return 0;
}

/*
========================================================
        RANDOMIZED QUICK SORT
========================================================

WHAT IS QUICK SORT?
  Quick Sort is a DIVIDE AND CONQUER sorting algorithm.
  It selects a PIVOT element and PARTITIONS the array such that:
    - All elements LESS than pivot are to its LEFT.
    - All elements GREATER than pivot are to its RIGHT.
  Then it recursively sorts the left and right sub-arrays.

WHAT IS RANDOMIZED QUICK SORT?
  In standard Quick Sort, the pivot is always the last (or first) element.
  This causes WORST CASE O(n^2) for already sorted or reverse sorted arrays.
  RANDOMIZED Quick Sort picks a RANDOM element as pivot each time,
  making it statistically unlikely to always hit the worst case.
  Expected time complexity becomes O(n log n) regardless of input order.

FUNCTIONS IN THIS CODE:
  1. swap(a, b): Swaps two integers by reference.

  2. partition(arr, low, high):
       Uses arr[high] as pivot.
       Rearranges elements: all < pivot go left, all >= pivot go right.
       Returns final position of pivot.

  3. randomPartition(arr, low, high):
       Picks a RANDOM index in [low, high].
       Swaps that element with arr[high] (makes it the pivot).
       Calls partition() as normal.

  4. randomizedQuickSort(arr, low, high):
       Calls randomPartition to get pivot position.
       Recursively sorts arr[low..pivot-1] and arr[pivot+1..high].

ALGORITHM - STEP BY STEP:
  Step 1: If low >= high, sub-array has 0 or 1 element — already sorted. Return.
  Step 2: Call randomPartition:
            a) Generate random index in [low, high].
            b) Swap arr[random] with arr[high].
            c) Now call partition with arr[high] as pivot.
  Step 3: In partition:
            Set pivot = arr[high], i = low-1.
            For j from low to high-1:
              If arr[j] < pivot: swap arr[i+1] and arr[j], increment i.
            Swap arr[i+1] with arr[high] (put pivot in final position).
            Return i+1 (pivot's final index).
  Step 4: Recurse on left sub-array (low to pivot-1).
  Step 5: Recurse on right sub-array (pivot+1 to high).

PARTITION EXAMPLE TRACE:
  arr = [3, 6, 8, 10, 1, 2, 1], low=0, high=6, pivot=arr[6]=1
  i = -1
  j=0: arr[0]=3 >= 1, skip.
  j=1: arr[1]=6 >= 1, skip.
  j=2: arr[2]=8 >= 1, skip.
  j=3: arr[3]=10 >= 1, skip.
  j=4: arr[4]=1 >= 1, skip. (NOT strictly less)
  j=5: arr[5]=2 >= 1, skip.
  Swap arr[0] with arr[6]: [1, 6, 8, 10, 1, 2, 3]
  Pivot is now at index 0. Left: empty. Right: [6,8,10,1,2,3].

WHY RANDOMIZATION AVOIDS WORST CASE:
  Standard Quick Sort worst case: sorted array with last element as pivot.
  Each partition splits into [n-1] and [0], giving O(n^2) total.
  Random pivot: expected split is roughly n/4 to 3n/4 on average.
  Probability of repeatedly picking the worst pivot is astronomically small.
  EXPECTED time is O(n log n) for ALL inputs.

TIME COMPLEXITY:
  Best Case:    O(n log n) — pivot always splits evenly.
  Average Case: O(n log n) — randomization ensures this for all inputs.
  Worst Case:   O(n^2) — theoretically possible but extremely unlikely with randomization.

SPACE COMPLEXITY: O(log n) average for recursion stack depth.
  Worst case stack depth: O(n) (if always unbalanced split).

VIVA QUESTIONS & ANSWERS:
  Q: Why is randomization added to Quick Sort?
  A: Standard Quick Sort degrades to O(n^2) on sorted, reverse-sorted, or
     adversarially crafted inputs (when pivot is always the smallest or largest).
     Randomization makes the expected time O(n log n) regardless of input,
     because no adversary can predict which element will be chosen as pivot.

  Q: What is the role of the partition function?
  A: It rearranges the array so all elements less than pivot come before it
     and all elements greater come after it. It returns the final index of the pivot.

  Q: What does i represent in the partition function?
  A: i tracks the boundary between elements smaller than pivot (left of i)
     and elements greater than or equal to pivot (right of i).

  Q: What is the difference between Randomized and Deterministic Quick Sort?
  A: Deterministic: Always picks last (or first) element as pivot. Susceptible to
                    O(n^2) on sorted inputs.
     Randomized:    Picks pivot randomly. Expected O(n log n) for ALL inputs.
                    No adversarial input can guarantee worst case.

  Q: Is Randomized Quick Sort always better than Merge Sort?
  A: Not always. Merge Sort guarantees O(n log n) worst case and is stable.
     Quick Sort (even randomized) has O(n^2) worst case (rare but possible).
     However, Quick Sort has better cache performance (in-place) and lower
     constants, making it faster in practice for most inputs.

  Q: Why is srand(time(0)) called in main?
  A: To seed the random number generator with the current time, ensuring
     different random sequences on each program run.

  Q: Is Quick Sort a stable sort?
  A: NO. Quick Sort is NOT stable. Equal elements may change their relative order.
     (Merge Sort and Insertion Sort are stable.)

  Q: What is the space complexity and why?
  A: O(log n) average case for the recursion call stack.
     Each recursive call uses O(1) space, and average recursion depth is O(log n).
     Worst case stack depth is O(n) (completely unbalanced partition).

COMPARISON WITH OTHER SORTING ALGORITHMS:
  Quick Sort (Randomized): O(n log n) avg, O(n^2) worst, O(log n) space, NOT stable, in-place.
  Merge Sort:              O(n log n) all cases, O(n) space, STABLE, not in-place.
  Heap Sort:               O(n log n) all cases, O(1) space, NOT stable, in-place.
  Insertion Sort:          O(n^2) worst, O(n) best, O(1) space, STABLE, good for small/nearly sorted.

REAL-WORLD APPLICATIONS:
  1. Standard library sorting: Many C++ implementations use Intro Sort
     (Quick Sort + Heap Sort + Insertion Sort hybrid).
  2. Database query optimization: Sorting records efficiently.
  3. Operating system task scheduling: Ordering processes by priority.
  4. General purpose sorting: Used widely where average-case performance matters.

TC: Best/Average = O(n log n), Worst = O(n^2) [extremely rare with randomization]
SC: O(log n) average (recursion stack)
*/
