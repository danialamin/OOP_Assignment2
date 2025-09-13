#include <iostream>
#include <string>
using namespace std;

// Muhammad Danial Amin
// 24i-0669
// Assignment #2

// Function to perform long division on a large number stored as a string and return the remainder
int getRemainder(string dividend, int divisor) {
    int remainder = 0;
    for (size_t i = 0; i < dividend.size(); i++) {
        char digit = dividend[i];
        remainder = (remainder * 10 + (digit - '0')) % divisor;
    }
    return remainder;
}

int main() {
    // handling inputs
    int n, q;

    cin >> n;
    cin >> q;

    int arr[n][n];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (!(cin >> arr[i][j])) { // Check if input fails
                cout << "Impossible" << endl;
                return 0;
            }
        }
    }

    // After input, check if count is correct
    int temp;
    if (cin >> temp) {
        cout << "Impossible" << endl;
        return 0;
    }

    // doing some checks
    if (n == 1) {
        cout << arr[0][0] << endl << arr[0][0] % q << endl;
        return 0;
    }
    else if (n == 0) {
        cout << endl << endl;
        return 0;
    }
    else if (n < 0) {
        return 0;
    }

    // now the tough part, traversing the array diagonally
    int totalNumberOfDiagonals = n * 2 - 1;

    // determining the magnitude of the first element
    string dividend = to_string(arr[0][0]); // using string instead of integer
    cout << arr[0][0] << " ";
    bool BlTr = 0; // stands for Bottom-left to Top-Right
    for (int i = 1; i < totalNumberOfDiagonals; i++) { // i is the diagonal number
        if (i < n) { // elements in diagonal increase till the n'th diagonal
            if (BlTr) { // bottom-left to top-right traversal
                for (int j = i; j >= 0; j--) { // j is the j'th element of the relevant diagonal
                    cout << arr[j][i - j] << " ";
                    dividend += to_string(arr[j][i - j]);
                }
            }
            else { // top-right to bottom-left traversal
                for (int j = 0; j < i + 1; j++) { // j is the j'th element of the relevant diagonal
                    cout << arr[j][i - j] << " ";
                    dividend += to_string(arr[j][i - j]);
                }
            }
        }
        else { // if elements in diagonal are decreasing
            if (BlTr) { // bottom-left to top-right traversal
                for (int j = 0; j < (totalNumberOfDiagonals - i); j++) {
                    if (i == totalNumberOfDiagonals - 1) { // the lastest element doesn't have space at the end
                        cout << arr[i - (j + (i - n + 1))][j + (i - n + 1)]; // don't ask me how much time it took to make this :(
                    }
                    else {
                        cout << arr[i - (j + (i - n + 1))][j + (i - n + 1)] << " ";
                    }
                    dividend += to_string(arr[i - (j + (i - n + 1))][j + (i - n + 1)]);
                }
            }
            else { // top-right to bottom-left traversal
                for (int j = (totalNumberOfDiagonals - i - 1); j >= 0; j--) {
                    cout << arr[i - (j + (i - n + 1))][j + (i - n + 1)] << " ";
                    dividend += to_string(arr[i - (j + (i - n + 1))][j + (i - n + 1)]);
                }
            }
        }

        BlTr = !BlTr;
    }

    cout << endl << getRemainder(dividend, q) << endl;

    return 0;
}
