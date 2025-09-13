#include <iostream>
#include <string>
using namespace std;

// Muhammad Danial Amin
// 24i-0669
// Assignment #2

void anagramTest() {
    // taking inputs
    int N;
    cin >> N;

    if (N <= 0) {
        //cout << "N must be greater than 0" << endl;
        return;
    }
    else if (N > 100000) {
        //cout << "N must be less than 100000" << endl;
        return;
    }

    string* availableWords = new string[N];
    cin.ignore();
    for (int i = 0; i < N; i++) {
        getline(cin, availableWords[i]);

        // Checking if string length is valid
        if (availableWords[i].length() < 1 || availableWords[i].length() > 20) {
            delete[] availableWords;
            //cout << "String length must be between 1 and 20" << endl;
            return;
        }
    }

    int Q;
    cin >> Q;

    if (Q <= 0) {
        //cout << "Q must be greater than 0" << endl;
        delete[] availableWords;
        return;
    }
    else if (Q > 100000) {
        //cout << "Q must be less than 100000" << endl;
        delete[] availableWords;
        return;
    }

    string* anagramsList = new string[Q];
    cin.ignore();
    for (int i = 0; i < Q; i++) {
        cin >> anagramsList[i];

        // Checking if string length is valid
        if (anagramsList[i].length() < 1 || anagramsList[i].length() > 20) {
            //cout << "String length must be between 1 and 20" << endl;
            delete[] availableWords;
            delete[] anagramsList;
            return;
        }
    }

    // anagram logic
    for (int i = 0;i < Q;i++) {
        // countOfAnagram stores how many times the anagram is present in availableWords
        int countOfAnagram = 0;
        // calculating length of anagram
        int lengthOfAnagram = 0;
        while (anagramsList[i][lengthOfAnagram] != '\0') {
            lengthOfAnagram++;
        }

        // creating frequency array of the anagram
        int frequencyArrayAnagram[26] = { 0 };
        for (int k = 0; k < lengthOfAnagram; k++) {
            frequencyArrayAnagram[anagramsList[i][k] - 97] += 1; // availableWords[k] gets the character of the available word then I will convert it into a number by subtracting from 97 which is the ascii of 'a'. That's the index of that character inside frequencyArray.
        }

        for (int j = 0;j < N;j++) { // comparing anagram with each availableWord
            if (anagramsList[i].length() > availableWords[j].length()) {
                continue;
            }
            int frequencyArrayWord[26] = { 0 };
            for (int k = 0; k < lengthOfAnagram; k++) {
                frequencyArrayWord[availableWords[j][k] - 97] += 1;
            }

            // subtracting each element of both frequency arrays and if any subtraction results in any result other than 0 then that means it's not an anagram
            bool isAnagram = 1;
            for (int k = 0; k < 26; k++) {
                if (frequencyArrayWord[k] - frequencyArrayAnagram[k] != 0) {
                    isAnagram = 0;
                    break;
                }
            }

            if (isAnagram) {
                countOfAnagram++;
            }
        }
        if (countOfAnagram == 0) cout << -1 << endl;
        else cout << countOfAnagram << endl;
    }

    delete[] availableWords;
    delete[] anagramsList;
}

int main() {
    // Write C++ code here
    anagramTest();

    return 0;
}