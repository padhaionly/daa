#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;
void sortArray(int arr[], int n)
{
    int temp;
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
int linearSearch(int arr[], int n, int key)
{
    for(int i = 0; i < n; i++)
    {
        if(arr[i] == key)
            return i;
    }
    return -1;
}
int binarySearch(int arr[], int n, int key)
{
    int low = 0, high = n - 1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(arr[mid] == key)
            return mid;
        else if(key < arr[mid])
            high = mid - 1;
        else
            low = mid + 1;
    }
    return -1;
}
int modifiedBinarySearch(int arr[], int n, int key)
{
    int low = 0, high = n - 1;
    while(low <= high)
    {
        int mid = low + rand() % (high - low + 1);
        if(arr[mid] == key)
            return mid;
        else if(key < arr[mid])
            high = mid - 1;
        else
            low = mid + 1;
    }
    return -1;
}
int main()
{
    srand(time(0));
    int n, key;
    cout<<"Enter size of array : ";
    cin>>n;
    int *arr = new int[n];
    cout<<"Enter array elements : "<<endl;
    for(int i = 0; i < n; i++)
    {
        cin>>arr[i];
    }
    sortArray(arr, n);
    cout<<"\nSorted array is : ";
    for(int i = 0; i < n; i++)
    {
        cout<<arr[i]<<" ";
    }
    cout<<"\n\nEnter element to search : ";
    cin>>key;
    int result;
    result = linearSearch(arr, n, key);
    cout<<"\nLinear Search : ";
    if(result != -1)
        cout<<"Element found at position "<<result + 1;
    else
        cout<<"Element not found";
    result = binarySearch(arr, n, key);
    cout<<"\nBinary Search : ";
    if(result != -1)
        cout<<"Element found at position "<<result + 1;
    else
        cout<<"Element not found";
    result = modifiedBinarySearch(arr, n, key);
    cout<<"\nModified Binary Search : ";
    if(result != -1)
        cout<<"Element found at position "<<result + 1;
    else
        cout<<"Element not found";
    delete[] arr;
    return 0;
}

/*
=============================================================================
                     VIVA EXPLANATION - LINEAR & BINARY SEARCH
=============================================================================

PROBLEM STATEMENT:
   Given an array of elements, search for a given key using:
   1. Linear Search
   2. Binary Search
   3. Modified (Randomized) Binary Search
   Compare their efficiencies.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Brute Force (Linear) & Divide and Conquer (Binary)
-----------------------------------------------------------------------------

--- FUNCTIONS IN THIS CODE ---

1. sortArray(arr, n):
   - Uses Bubble Sort to sort the array before searching.
   - Binary Search REQUIRES a sorted array to work correctly.
   - Compares adjacent elements and swaps them if out of order.
   - Runs (n-1) passes, each time bubbling the largest unsorted element to end.

2. linearSearch(arr, n, key):
   - Scans the array from index 0 to n-1 one by one.
   - Returns the index if key is found, else returns -1.
   - Does NOT require a sorted array.
   - Simple but slow for large arrays.

3. binarySearch(arr, n, key):
   - Works only on SORTED arrays.
   - Maintains two pointers: low = 0, high = n-1.
   - Calculates mid = (low + high) / 2 each iteration.
   - If arr[mid] == key   → found, return mid.
   - If key < arr[mid]    → search LEFT half: high = mid - 1.
   - If key > arr[mid]    → search RIGHT half: low = mid + 1.
   - Halves the search space each step → very fast.

4. modifiedBinarySearch(arr, n, key):
   - Same as Binary Search but mid is chosen RANDOMLY within [low, high].
   - mid = low + rand() % (high - low + 1)
   - Avoids worst-case on sorted/nearly-sorted data.
   - srand(time(0)) ensures different random sequence each run.
   - Practical performance is similar to standard binary search.

--- STEP-BY-STEP BINARY SEARCH TRACE ---
   Array: [2, 5, 8, 12, 16, 23, 38, 56, 72, 91], Key = 23
   Step 1: low=0, high=9, mid=4 → arr[4]=16 < 23 → low = 5
   Step 2: low=5, high=9, mid=7 → arr[7]=56 > 23 → high = 6
   Step 3: low=5, high=6, mid=5 → arr[5]=23 == 23 → FOUND at index 5

--- COMPLEXITY ANALYSIS ---

   Algorithm          | Best Case | Average Case | Worst Case | Space
   -------------------|-----------|--------------|------------|-------
   Linear Search      |   O(1)    |    O(n)      |   O(n)     | O(1)
   Binary Search      |   O(1)    |   O(log n)   |  O(log n)  | O(1)
   Modified Bin. Srch |   O(1)    |   O(log n)   |  O(log n)  | O(1)
   Bubble Sort (pre)  |   O(n)    |   O(n²)      |   O(n²)    | O(1)

   - Best case for both Linear and Binary: key is found at first check.
   - Linear Worst: key is at last position or not present → checks all n.
   - Binary Worst: O(log n) — after each step the range is halved.
     For n=1024, at most log₂(1024) = 10 comparisons needed.

--- KEY VIVA POINTS ---

Q: Why do we need to sort the array before Binary Search?
A: Binary Search uses the sorted order to decide whether to go left or right.
   If unsorted, we cannot reliably eliminate half the array each step.

Q: What is the difference between Linear and Binary Search?
A: Linear Search checks each element one by one — O(n).
   Binary Search divides the array in half each time — O(log n).
   Binary Search is faster but requires the array to be sorted first.

Q: What is the advantage of Modified Binary Search?
A: By picking a random pivot instead of always the middle, it avoids
   predictable worst-case patterns and behaves well in practice.

Q: When should you prefer Linear Search over Binary Search?
A: When the array is small, unsorted, or when sorting overhead outweighs
   the benefit. Also, Linear Search works on linked lists; Binary does not.

Q: What is the recurrence for Binary Search?
A: T(n) = T(n/2) + O(1)
   Solving by Master Theorem → T(n) = O(log n)

=============================================================================
*/
