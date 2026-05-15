#include <iostream>
#include <cmath>
using namespace std;

// Function to count digits
int countDigits(long long num)
{
    int count = 0;
    while(num != 0)
    {
        count++;
        num /= 10;
    }
    return count;
}

// Karatsuba multiplication function
long long karatsuba(long long x, long long y)
{
    // Base case: single digit multiplication
    if(x < 10 || y < 10)
        return x * y;

    int n = max(countDigits(x), countDigits(y));
    int m = n / 2;

    // Compute 10^m (the split point)
    long long power = 1;
    for(int i = 0; i < m; i++)
        power *= 10;

    // Split x into a and b: x = a * 10^m + b
    long long a = x / power;
    long long b = x % power;

    // Split y into c and d: y = c * 10^m + d
    long long c = y / power;
    long long d = y % power;

    // Three recursive multiplications (instead of four)
    long long ac   = karatsuba(a, c);
    long long bd   = karatsuba(b, d);
    long long adbc = karatsuba(a + b, c + d) - ac - bd;

    // Combine: x*y = ac*10^(2m) + adbc*10^m + bd
    return ac * power * power + adbc * power + bd;
}

int main()
{
    long long num1, num2;
    cout << "Enter first large number: ";
    cin >> num1;
    cout << "Enter second large number: ";
    cin >> num2;
    long long result = karatsuba(num1, num2);
    cout << "Product = " << result;
    return 0;
}

/*
=============================================================================
           VIVA EXPLANATION - LARGE INTEGER MULTIPLICATION (KARATSUBA)
=============================================================================

PROBLEM STATEMENT:
   Multiply two large integers efficiently using the Karatsuba algorithm,
   which reduces the number of recursive multiplications from 4 to 3
   using the Divide and Conquer technique.

-----------------------------------------------------------------------------
ALGORITHM DESIGN PARADIGM: Divide and Conquer (DAC)
-----------------------------------------------------------------------------

--- WHY NOT SIMPLE MULTIPLICATION? ---

   The standard grade-school multiplication of two n-digit numbers
   requires O(n²) single-digit operations — very slow for large numbers
   (like in cryptography with 1000+ digit numbers).

   Karatsuba (1960) showed we can do it in O(n^1.585) time.

--- CORE MATHEMATICAL IDEA ---

   Split each number at the midpoint (m = n/2 digits from the right):

       x = a * 10^m + b       (a = upper half, b = lower half)
       y = c * 10^m + d       (c = upper half, d = lower half)

   Then:
       x * y = (a*10^m + b)(c*10^m + d)
             = ac * 10^(2m) + (ad + bc) * 10^m + bd

   Naive approach needs 4 multiplications: ac, ad, bc, bd.

   Karatsuba's trick to compute (ad + bc) using only ONE extra multiply:
       (a+b)(c+d) = ac + ad + bc + bd
       Therefore: ad + bc = (a+b)(c+d) - ac - bd

   So we only need 3 recursive multiplications:
       1. ac          = karatsuba(a, c)
       2. bd          = karatsuba(b, d)
       3. adbc        = karatsuba(a+b, c+d) - ac - bd

   Final result:  ac * 10^(2m)  +  adbc * 10^m  +  bd

--- STEP-BY-STEP TRACE ---

   Multiply 1234 × 5678

   n = 4, m = 2, power = 100

   Split: a=12, b=34, c=56, d=78

   ac   = karatsuba(12, 56)
          n=2, m=1, power=10
          a=1,b=2,c=5,d=6
          ac=5, bd=12, adbc=karatsuba(3,11)-5-12 = 33-17 = 16
          = 5*100 + 16*10 + 12 = 672

   bd   = karatsuba(34, 78)
          n=2, m=1, power=10
          a=3,b=4,c=7,d=8
          ac=21, bd=32, adbc=karatsuba(7,15)-21-32 = 105-53 = 52
          = 21*100 + 52*10 + 32 = 2652

   adbc = karatsuba(12+34, 56+78) - 672 - 2652
        = karatsuba(46, 134) - 3324
        = 6164 - 3324 = 2840

   Result = 672 * 10000 + 2840 * 100 + 2652
          = 6720000 + 284000 + 2652
          = 7006652   ✓  (1234 × 5678 = 7006652)

--- FUNCTIONS IN THIS CODE ---

   countDigits(num):
      Counts the number of digits in num by dividing by 10 repeatedly.
      Used to find where to split the number.

   karatsuba(x, y):
      Base case: if either number is single digit, return x*y directly.
      Otherwise: split, recurse 3 times, combine using the formula above.

--- COMPLEXITY ANALYSIS ---

   Recurrence Relation:
      T(n) = 3·T(n/2) + O(n)

   Solving by Master Theorem (Case 1: log₂3 ≈ 1.585 > 1):
      T(n) = O(n^log₂3) = O(n^1.585)

   Comparison:
      Algorithm              | Time Complexity
      -----------------------|----------------
      Grade-School Multiply  | O(n²)
      Karatsuba              | O(n^1.585)
      Schonhage–Strassen     | O(n log n log log n)
      Harvey–Hoeven (2019)   | O(n log n)

   For n = 1000 digits: n² = 1,000,000 vs n^1.585 ≈ 15,000 operations!

--- KEY VIVA POINTS ---

Q: What is the key idea behind Karatsuba's algorithm?
A: It reduces 4 recursive multiplications (needed naively) to just 3,
   by computing (ad+bc) as (a+b)(c+d) - ac - bd. This saves one
   multiplication at each level of recursion, leading to O(n^1.585).

Q: What is the recurrence for Karatsuba and how do you solve it?
A: T(n) = 3T(n/2) + O(n).
   By Master Theorem, a=3, b=2, f(n)=O(n), log_b(a)=log₂3≈1.585.
   Since f(n) = O(n^(log₂3 - ε)), Case 1 applies → T(n) = O(n^log₂3).

Q: What is the base case in this implementation?
A: When either x or y is a single digit (< 10), we multiply directly.

Q: Why does power = 10^m act as a split point?
A: Dividing by 10^m gives the upper half (a or c), and taking modulo
   gives the lower half (b or d). This mimics splitting an n-digit number
   into two n/2-digit halves.

Q: What is Divide and Conquer?
A: A paradigm where a problem is split into smaller sub-problems of the
   same type, solved recursively, and results are combined.
   Karatsuba: Divide (split digits), Conquer (3 recursive calls),
   Combine (ac*10^2m + adbc*10^m + bd).

=============================================================================
*/
