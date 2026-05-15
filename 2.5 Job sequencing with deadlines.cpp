#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of jobs: ";
    cin >> n;

    char job[n];
    int deadline[n], profit[n];

    // Input
    for(int i = 0; i < n; i++) {
        cout << "Enter job id: ";
        cin >> job[i];
        cout << "Enter deadline: ";
        cin >> deadline[i];
        cout << "Enter profit: ";
        cin >> profit[i];
    }

    // Sort jobs by profit in descending order (Bubble Sort)
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(profit[i] < profit[j]) {
                swap(profit[i], profit[j]);
                swap(deadline[i], deadline[j]);
                swap(job[i], job[j]);
            }
        }
    }

    // Find maximum deadline value
    int maxDeadline = 0;
    for(int i = 0; i < n; i++) {
        if(deadline[i] > maxDeadline)
            maxDeadline = deadline[i];
    }

    // Create time slots and mark all as empty (-1)
    int slot[maxDeadline];
    for(int i = 0; i < maxDeadline; i++)
        slot[i] = -1;

    int totalProfit = 0;

    // Greedy job assignment: try to assign each job to the latest free slot
    for(int i = 0; i < n; i++) {
        for(int j = deadline[i] - 1; j >= 0; j--) {
            if(slot[j] == -1) {
                slot[j] = i;
                totalProfit += profit[i];
                break;
            }
        }
    }

    cout << "\nSelected Jobs:\n";
    for(int i = 0; i < maxDeadline; i++) {
        if(slot[i] != -1)
            cout << job[slot[i]] << " ";
    }
    cout << "\nTotal Profit: " << totalProfit;
    return 0;
}

/*
=============================================================================
               VIVA EXPLANATION - JOB SEQUENCING WITH DEADLINES
=============================================================================

PROBLEM STATEMENT:
   Given n jobs, each with:
   - A job ID
   - A deadline (must be completed by this time unit)
   - A profit (earned only if completed before or on deadline)
   Each job takes exactly ONE unit of time. Only one job can run at a time.
   Find the sequence of jobs that MAXIMIZES total profit.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Greedy Algorithm
-----------------------------------------------------------------------------

--- GREEDY STRATEGY ---

   Greedy choice: Among all unscheduled jobs, always pick the job with
   the HIGHEST PROFIT next, and assign it to the LATEST available time
   slot that is still within its deadline.

   Why "latest available slot"?
   - Assigning a job as late as possible keeps earlier slots free for
     other jobs that might have tighter (earlier) deadlines.
   - This avoids unnecessarily blocking time slots.

--- STEP-BY-STEP ALGORITHM ---

   Step 1: Sort all jobs in DESCENDING order of profit.
           (So we always try to fit the most profitable job first.)

   Step 2: Find maxDeadline = maximum deadline among all jobs.
           Create a slot[] array of size maxDeadline, all initialized to -1.
           slot[j] = -1 means time unit (j+1) is free.
           slot[j] = i means job i is scheduled in time unit (j+1).

   Step 3: For each job (in sorted order — highest profit first):
      - Look for a free slot starting from deadline[i]-1 going backwards to 0.
      - If a free slot j is found:
            Assign job i to slot j: slot[j] = i
            Add profit[i] to totalProfit.
            Mark slot filled (it's no longer -1).
            Break inner loop (job is scheduled, move to next).
      - If no free slot found before index 0: job is SKIPPED (cannot fit).

   Step 4: Print all filled slots (selected jobs) and total profit.

--- TRACE EXAMPLE ---

   Jobs: A(deadline=2, profit=100), B(d=1, p=19), C(d=2, p=27),
         D(d=1, p=25), E(d=3, p=15)

   Sorted by profit (desc): A(100), C(27), D(25), B(19), E(15)

   maxDeadline = 3, slot = [-1, -1, -1]

   Job A (d=2, p=100): Try slot 1 (index 1) → free → slot=[−1,A,−1], profit=100
   Job C (d=2, p=27):  Try slot 1 → taken. Try slot 0 → free → slot=[C,A,−1], profit=127
   Job D (d=1, p=25):  Try slot 0 → taken. No more slots → SKIP
   Job B (d=1, p=19):  Try slot 0 → taken → SKIP
   Job E (d=3, p=15):  Try slot 2 → free → slot=[C,A,E], profit=142

   Selected Jobs: C A E
   Total Profit = 142

--- KEY MECHANICS: LATEST SLOT FIRST ---

   When looking for a slot for job i with deadline d:
      - We start searching from slot d-1 (the deadline slot) downward.
      - This keeps slot 0 (earliest) free for jobs with deadline 1.
      - A job with deadline 3 can go in slot 2, 1, or 0 (in that order of preference).

--- SLOT INDEXING ---

   Time is 1-indexed (deadline=1 means by time unit 1).
   Slots are 0-indexed in the array.
   So: deadline d → search from slot[d-1] downward to slot[0].

--- COMPLEXITY ANALYSIS ---

   Step                    | Complexity
   ------------------------|-------------------
   Sorting (Bubble)        | O(n²)
   Finding maxDeadline     | O(n)
   Slot initialization     | O(maxDeadline)
   Greedy assignment       | O(n × maxDeadline)
   Overall                 | O(n²) in worst case

   Space Complexity: O(n + maxDeadline) — for job arrays and slot array.

   Note: With a Union-Find (Disjoint Set) data structure, the slot
   assignment can be done in O(n log n) total.

--- JOB SEQUENCING vs OTHER SCHEDULING PROBLEMS ---

   Problem                  | Objective           | Algorithm
   -------------------------|---------------------|-------------------
   Job Sequencing (this)    | Maximize profit     | Greedy (profit-sort)
   Activity Selection       | Maximize # tasks    | Greedy (finish-time)
   Earliest Deadline First  | Minimize tardiness  | Greedy (deadline-sort)
   Shortest Job First       | Minimize avg wait   | Greedy (duration-sort)

--- KEY VIVA POINTS ---

Q: What is the greedy strategy in Job Sequencing?
A: Sort jobs by profit (descending). For each job, assign it to the
   latest available time slot within its deadline. Skip if no slot free.

Q: Why do we pick the latest available slot (not the earliest)?
A: To preserve earlier time slots for other jobs with tighter (smaller)
   deadlines. If we filled early slots greedily, jobs with deadline=1
   might find no free slot and be excluded.

Q: What does deadline mean here?
A: The job must START and FINISH within `deadline` time units from now.
   Since each job takes 1 unit, deadline=2 means it can run in slot 1 or 2.

Q: What if two jobs have the same profit?
A: They are treated equally. The one encountered first in sorting is tried
   first for slot assignment. Both may or may not get a slot depending on
   available time.

Q: What is the time complexity of this algorithm?
A: O(n²) in this implementation. With efficient sort: O(n log n + n·d)
   where d is the maximum deadline. Using Union-Find for slot search: O(n log n).

Q: Is this algorithm always optimal?
A: Yes, for maximizing total profit when each job takes exactly 1 time unit.
   The greedy approach of highest-profit first with latest-slot assignment
   is proven optimal for this version of the problem.

Q: What does slot[j] = -1 signify?
A: That time slot j+1 is currently free (no job assigned to it yet).
   slot[j] = i means job i (array index) has been placed in time slot j+1.

Q: How is this different from Activity Selection?
A: Activity Selection maximizes the NUMBER of non-overlapping tasks (all
   equal value). Job Sequencing maximizes PROFIT where jobs have
   different values and unit processing time.

=============================================================================
*/
