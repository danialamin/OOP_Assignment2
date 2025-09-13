#include <iostream>
using namespace std;

// Muhammad Danial Amin
// 24i-0669
// Assignment #2

class Line;  // Forward declaration
class Column;  // Forward declaration
class Page; // Forward declaration

// Forward declarations of friend functions
istream& operator >> (istream& strm, Line& l1);
istream& operator >> (istream& strm, Column& c);
istream& operator >> (istream& strm, Page& p1);

class Line { // default constructor, parametrized constructor, equality operator, operator >>
private:
    char* charArray;
    int m;
public:
    // default constructor
    Line() {
        charArray = nullptr;
        m = 0;
    }
    // parametrized constructor
    Line(int m) {
        charArray = new char[m + 1];
        this->m = m;
    }
    // equality operator
    Line& operator = (const Line& l2) {
        if (this->charArray != nullptr) {
            delete[] charArray;
            charArray = nullptr;
        }
        charArray = new char[l2.m + 1];
        this->m = l2.m;
        // copying values
        for (int i = 0; i < m; i++) {
            this->charArray[i] = l2.charArray[i];
        }
        charArray[m] = '\0';
        return *this;
    }
    // >> operator overloading for cin
    friend istream& operator >> (istream&, Line&);

    // Helper methods
    int getSize() const { return m; }
    char* getArray() const { return charArray; }
    void setChar(int index, char c) {
        if (index < m) charArray[index] = c;
    }
    void setNull(int index) {
        if (index < m + 1) charArray[index] = '\0';
    }

    // destructor
    ~Line() {
        if (charArray != nullptr)
            delete[] charArray;
    }
};

class Column {
private:
    Line* lines; // array of n lines
    int currentLine; // index of current line (can't exceed n)
    int n; // total number of lines
    int m; // the total characters in one line
    int totalCharacters; // total characters in Column
public:
    // default constructor
    Column() {
        lines = nullptr;
        currentLine = 0;
        n = 0;
        m = 0;
        totalCharacters = 0;
    }
    // parametrized construcor
    Column(int n, int m) {
        lines = new Line[n];
        for (int i = 0; i < n; i++) {
            lines[i] = Line(m); // using the equality operator over here
        }

        currentLine = 0;
        this->n = n;
        this->totalCharacters = n * m;
        this->m = m;
    }
    // equality overloading
    Column& operator= (Column c2) {
        if (this->lines != nullptr)
            delete[] lines;
        lines = new Line[c2.n];
        for (int i = 0; i < c2.n; i++) {
            lines[i] = c2.lines[i];
        }
        this->currentLine = c2.currentLine;
        this->n = c2.n;
        this->totalCharacters = c2.totalCharacters;
        this->m = c2.m;

        return *this;
    }

    // >> overloadin for cin
    friend istream& operator >> (istream&, Column&);

    // += overloading
    Column& operator+=(const char* str) {
        int lineIndex = currentLine;
        int charIndex = 0;

        // Process each character in the input string
        for (int i = 0; str[i] != '\0'; i++) {
            // If we've filled the current line, move to the next one if available
            if (charIndex >= lines[lineIndex].getSize()) {
                lines[lineIndex].setNull(charIndex);

                lineIndex++;
                if (lineIndex >= n) { // We've run out of lines
                    break;
                }
                charIndex = 0;
            }

            // Add character to the current line
            lines[lineIndex].setChar(charIndex, str[i]);
            charIndex++;
        }

        if (lineIndex < n) {
            lines[lineIndex].setNull(charIndex);
            setCurrentLine(lineIndex + 1); // Move to next line for future inputs
        }
        else {
            // This case handles when we've completely filled the last line
            setCurrentLine(n);
        }

        return *this;
    }


    // helper methods
    Line& getLine(int index) { return lines[index]; }
    int getCurrentLine() { return currentLine; }
    int getTotalLines() { return n; }
    void setCurrentLine(int line) { currentLine = line; }
    int getTotalCharacters() { return totalCharacters; }
    int getM() { return m; }

    // destructor to delete heap memory :)
    ~Column() {
        if (lines != nullptr)
            delete[] lines;
        lines = nullptr;
    }
};

class Page {
private:
    Column* colArray;
    int currentCol;
public:
    // default constructor
    Page() {
        colArray = nullptr;
        currentCol = 0;
    }
    // parametrized constructor
    Page(int n, int m) {
        colArray = new Column[2];
        for (int i = 0; i < 2; i++) {
            colArray[i] = Column(n, m);
        }
        currentCol = 0;
    }
    // Friend operator for cin
    friend istream& operator>>(istream& strm, Page& page);

    // helper functions
    Column* getColArray() {
        return colArray;
    }

    // Destructor
    ~Page() {
        if (colArray != nullptr)
            delete[] colArray;
        colArray = nullptr;
    }
};

// implementing the page >> operator
istream& operator >> (istream& strm, Page& p1) {
    char* Input = new char[999];
    strm >> Input;

    if (p1.currentCol == 0) {
        p1.colArray[0] += Input;
        // finding the size of Input and determining if new column is needed
        int length = 0;
        while (Input[length] != '\0') {
            length++;
        }

        if ((p1.colArray[0].getCurrentLine()) * p1.colArray[0].getM() + length > p1.colArray[0].getTotalCharacters() * ((p1.colArray[0].getTotalLines() - 1) / static_cast<double>(p1.colArray[0].getTotalLines()))) {
            p1.currentCol++;
        }

        // finding remaining characters and adding to next column
        if ((p1.colArray[0].getCurrentLine()) * p1.colArray[0].getM() + length >= p1.colArray[0].getTotalCharacters()) {
            char* remainingCharacters = new char[length - p1.colArray[0].getTotalCharacters() + 1];
            for (int a = 0; a < length - p1.colArray[0].getTotalCharacters(); a++) {
                remainingCharacters[a] = Input[p1.colArray[0].getTotalCharacters() + a];
            }
            // cout<< "remainingCharacters "<< remainingCharacters<< endl;
            remainingCharacters[length - p1.colArray[0].getTotalCharacters()] = '\0';

            p1.colArray[1] += remainingCharacters;
            delete[] remainingCharacters;
        }
    }
    else {
        p1.colArray[1] += Input;
    }

    delete[] Input;
    Input = nullptr;

    return strm;
}


// implementing the column >> operator
istream& operator >> (istream& strm, Column& c) {
    char nextChar;
    int lineIndex = c.currentLine; // Start from current line
    int charIndex = 0;

    while (lineIndex < c.n && strm.get(nextChar)) {
        if (nextChar == '\n') {
            // Move to the next line
            c.lines[lineIndex].setNull(charIndex); // Null-terminate current line
            lineIndex++;
            charIndex = 0;
            if (lineIndex >= c.n) break; // Stop if out of lines
            continue;
        }
        if (charIndex < c.lines[lineIndex].getSize()) {
            c.lines[lineIndex].setChar(charIndex, nextChar);
            charIndex++;
        }
        else {
            // Move to the next line if full
            c.lines[lineIndex].setNull(charIndex);
            lineIndex++;
            charIndex = 0;
            if (lineIndex >= c.n) break; // Stop if out of lines
            c.lines[lineIndex].setChar(charIndex, nextChar);
            charIndex++;
        }
    }

    if (lineIndex < c.n) {
        c.lines[lineIndex].setNull(charIndex);
    }

    c.setCurrentLine(lineIndex); // Store last used line index
    return strm;
}

// implementing the line >> operator
istream& operator >> (istream& strm, Line& l1) {
    char c;
    int i = 0;

    // Read characters until we hit the line limit or newline
    while (i < l1.m && strm.get(c) && c != '\n') {
        l1.charArray[i++] = c;
    }

    // Null-terminate the string
    if (i < l1.m + 1) {
        l1.charArray[i] = '\0';
    }

    return strm;
}

int main() {
    int linesPerColumn = 3;
    int charsPerLine = 5;

    Page pageObject(linesPerColumn, charsPerLine);

    cout << "Enter text for the page: " << endl;
    cin >> pageObject;

    // Output the stored data for verification
    cout << "Stored Page Data: " << endl;
    for (int col = 0; col < 2; col++) {
        for (int line = 0; line < pageObject.getColArray()[col].getCurrentLine(); line++) {
            cout << pageObject.getColArray()[col].getLine(line).getArray() << endl;
        }
        cout << "--- Column End ---" << endl;
    }

    cout << "Enter text for the page: " << endl;
    cin >> pageObject;

    // Output the stored data for verification
    cout << "Stored Page Data: " << endl;
    for (int col = 0; col < 2; col++) {
        for (int line = 0; line < pageObject.getColArray()[col].getCurrentLine(); line++) {
            cout << pageObject.getColArray()[col].getLine(line).getArray() << endl;
        }
        cout << "--- Column End ---" << endl;
    }


    return 0;
}