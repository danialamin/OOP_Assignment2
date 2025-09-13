#include <iostream>
#include <cmath>
using namespace std;

// Muhammad Danial Amin
// 24i-0669
// Assignment #2

/*
  by rearranging the sum of arithmetic difference formula, we get k=(1+(1+8n)^0.5)/2
  where k is the term number were the sum will be equal to n. Now we will use the
  property that k should be an integer, to deduce if n is part of the seqence. 
  For k to be an integer 1+8n should be a perfect square AND (1+8n)0.5+1 should be
  an even number. if these two conditions are fulfiled then n is part of the 
  sum of arithmetic difference.
*/

bool isSumOfArithmeticDifference(long long n) {
    long long x = 1 + 8 * n;
    long long sqrt_x = sqrt(x);

    return (sqrt_x * sqrt_x == x) && (((1 + sqrt_x) % 2 == 0) || ((1 - sqrt_x) % 2 == 0));
}

int main() {
    // taking inputs and checking the limits
    int t;
    cin >> t;

    if (t < 1 || t > 100) {
        return 0;
    }

    long long n;
    for (int i = 0; i < t; i++) {
        cin >> n;

        if (n < 1 || n > 1000000000000000000LL) {
            return 0;
        }

        if (isSumOfArithmeticDifference(n)) {
            cout << "yes" << endl;
        }
        else {
            cout << "no" << endl;
        }
    }

    return 0;
}
