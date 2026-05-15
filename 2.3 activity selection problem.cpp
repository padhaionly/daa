#include <iostream>
#include <algorithm>
using namespace std;

// Comparator to sort according to finish time
bool compare(int f1, int f2) {
    return f1 < f2;
}

int main() {
    int n;
    cout << "Enter number of activities: ";
    cin >> n;

    int start[n], finish[n];

    // Taking input
    for(int i = 0; i < n; i++) {
        cout << "Enter start time of activity " << i+1 << ": ";
        cin >> start[i];
        cout << "Enter finish time of activity " << i+1 << ": ";
        cin >> finish[i];
    }

    // Sorting activities according to finish time (Bubble Sort)
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(finish[i] > finish[j]) {
                swap(finish[i], finish[j]);
                swap(start[i], start[j]);
            }
        }
    }

    cout << "\nSelected Activities:\n";

    // First activity is always selected
    int i = 0;
    cout << "(" << start[i] << ", " << finish[i] << ")\n";

    for(int j = 1; j < n; j++) {
        if(start[j] >= finish[i]) {
            cout << "(" << start[j] << ", " << finish[j] << ")\n";
            i = j;
        }
    }

    return 0;
}

/*
=============================================================================
               VIVA EXPLANATION - ACTIVITY SELECTION PROBLEM
=============================================================================

PROBLEM STATEMENT:
   Given n activities, each with a start time and finish time, select the
   maximum number of non-overlapping activities that can be performed by
   a single person (or machine). Two activities overlap if one starts
   before the other finishes.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Greedy Algorithm
-----------------------------------------------------------------------------

--- GREEDY STRATEGY ---

   The greedy choice: Among all activities that are compatible with the
   previously selected activity, always pick the one with the
   EARLIEST FINISH TIME.

   Intuition: By finishing earlier, we leave the maximum time slot open
   for future activities, allowing more activities to be selected.

   This greedy choice is provably OPTIMAL — proven using an exchange argument:
   Any solution that doesn't pick the earliest-finishing activity can be
   transformed (by swapping) into one that does, without reducing the count.

--- STEP-BY-STEP ALGORITHM ---

   Step 1: Sort all activities by their FINISH TIME (ascending).
           (Here, bubble sort is used. Efficient sort = O(n log n))

   Step 2: Always select the FIRST activity (earliest finish time).
           Set i = 0 (index of the last selected activity).

   Step 3: For each remaining activity j (from 1 to n-1):
      - If start[j] >= finish[i]:
           Activity j is COMPATIBLE (starts after last one finishes).
           Select it: print it, update i = j.
      - Otherwise: activity j OVERLAPS with i → skip it.

   Step 4: Print all selected activities.

--- COMPATIBILITY CONDITION ---

   Two activities A (start=s1, finish=f1) and B (start=s2, finish=f2) are
   COMPATIBLE (non-overlapping) if:
       s2 >= f1  (B starts at or after A finishes)
   or  s1 >= f2  (A starts at or after B finishes)

   In this code, we always check: start[j] >= finish[i]
   where i is the LAST selected activity.

--- TRACE EXAMPLE ---

   Activities (start, finish):
   (1,4), (3,5), (0,6), (5,7), (3,9), (5,9), (6,10), (8,11), (8,12), (2,14)

   After sorting by finish time:
   (1,4), (3,5), (0,6), (5,7), (3,9), (5,9), (6,10), (8,11), (8,12), (2,14)

   Select (1,4): i=0 (finish=4)

   j=1: (3,5) — start=3 < finish=4 → SKIP (overlaps)
   j=2: (0,6) — start=0 < finish=4 → SKIP
   j=3: (5,7) — start=5 >= finish=4 → SELECT, i=3 (finish=7)
   j=4: (3,9) — start=3 < finish=7 → SKIP
   j=5: (5,9) — start=5 < finish=7 → SKIP
   j=6: (6,10)— start=6 < finish=7 → SKIP
   j=7: (8,11)— start=8 >= finish=7 → SELECT, i=7 (finish=11)
   j=8: (8,12)— start=8 < finish=11→ SKIP
   j=9: (2,14)— start=2 < finish=11→ SKIP

   Selected: (1,4), (5,7), (8,11) → 3 activities (maximum possible)

--- COMPLEXITY ANALYSIS ---

   Step              | Complexity
   ------------------|-------------------
   Sorting (Bubble)  | O(n²)
   Sorting (Efficient)| O(n log n)
   Greedy selection  | O(n)
   Overall           | O(n²) / O(n log n) with efficient sort

   Space Complexity: O(n)  — for start[] and finish[] arrays

--- KEY VIVA POINTS ---

Q: What is the greedy choice in Activity Selection?
A: Always pick the activity with the earliest finish time that is
   compatible with the last selected activity.

Q: Why does sorting by finish time give the optimal solution?
A: Earlier finish time leaves more room for future activities. If we
   picked an activity finishing later, we might block more activities.
   Formally proven by the "exchange argument" — any optimal solution
   can be converted to one using earliest-finish without losing activities.

Q: What if two activities have the same finish time?
A: Both can be considered; we pick the one that fits. Sorting handles this.

Q: What does "compatible" mean?
A: Two activities are compatible if they don't overlap.
   start[j] >= finish[i] means activity j starts after i finishes.

Q: Is this problem solvable optimally with Dynamic Programming?
A: Yes, but DP gives the same O(n log n) result and is more complex.
   Greedy is simpler and equally optimal here.

Q: What if the same machine must handle all activities?
A: That's exactly this problem — one machine (or person), maximize count.
   If multiple machines are allowed, you'd use interval graph coloring.

Q: Why is the first activity always selected?
A: After sorting, the first activity has the globally earliest finish time.
   Not selecting it can never give a better result — we can always swap
   the first selected activity with it without reducing the total count.

Q: What real-world problems does Activity Selection model?
A: Scheduling tasks on a single CPU, booking meeting rooms, assigning
   time slots in a timetable, scheduling jobs on a single machine.

=============================================================================
*/
