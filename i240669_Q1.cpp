// Muhammad Danial Amin
// i240669
// assignment 2

class stringy {
	char* ptr;
	int length;
public:
	int getLength()const {
		return length;
	}
	const char* getPtr()const {
		return this->ptr;
	}
	int len() {
		if (length == 0)
			return 0;
		return length - 1;
	}
	// default constructor
	stringy() {
		ptr = nullptr;
		length = 0;
	}
	// parametrized constructor
	stringy(const char* str) {
		int length = 0;
		while (str[length] != '\0') {
			length++;
		}
		length++; // for null terminator

		// storing in ptr
		ptr = new char[length];
		for (int i = 0; i < length; i++) {
			ptr[i] = str[i];
		}

		this->length = length;
	}

	// copy constructor
	stringy(const stringy& copy) {
		this->length = copy.length;

		this->ptr = new char[copy.length];

		//Copying the values
		for (int i = 0; i < length; i++) {
			this->ptr[i] = copy.ptr[i];
		}
	}

	// equailty operator overloading for result[i] = StringObject; in split function
	stringy& operator=(const stringy& other) {
		if (ptr != nullptr) {
			delete[] ptr;
		}

		// Allocating new memory and copy data
		length = other.length;
		ptr = new char[length];
		for (int i = 0; i < length; i++) {
			ptr[i] = other.ptr[i];
		}
		return *this;
	}

	// add functions

	stringy add(const stringy& str2) {
		// Create a temporary array with enough space for the current string
		char* temp = new char[this->length];
		// Copy current string to temp
		for (int i = 0; i < this->length; i++) {
			temp[i] = this->ptr[i];
		}
		// Store the original length
		int tempLength = this->length;

		// Calculate new length (combining both strings, -1 because we'll have only one null terminator)
		int newLength = this->length + str2.getLength() - 1;

		// Create a new String object to return
		stringy result;
		result.length = newLength;
		result.ptr = new char[newLength];

		// Copy the original string (without null character) to the result
		for (int i = 0; i < tempLength - 1; i++) {
			result.ptr[i] = temp[i];
		}
		// Copying str2's content (including null character) to the result
		for (int i = 0; i < str2.getLength(); i++) {
			result.ptr[tempLength - 1 + i] = str2.getPtr()[i];
		}
		delete[] temp;
		return result;
	}

	stringy add(const char* str2) {
		// Creating a temporary array to store current string
		char* temp = new char[this->length + 1];
		// Copy current string to temp
		for (int i = 0; i < this->length; i++) {
			temp[i] = this->ptr[i];
		}
		temp[this->length] = '\0';
		// Storing the original length
		int tempLength = this->length;

		// Calculating the length of str2
		int str2Length = 0;
		while (str2[str2Length] != '\0') {
			str2Length++;
		}
		str2Length++; // for null character

		// Calculating new length (-1 because we'll have only one null terminator)
		int newLength = this->length + str2Length - 1;

		// Creating a new String object to return
		stringy result;
		result.length = newLength;
		result.ptr = new char[newLength];

		// Copying the original string (without null character)
		for (int i = 0; i < tempLength - 1; i++) {
			result.ptr[i] = temp[i];
		}
		// Copy str2's content (including null character)
		for (int i = 0; i < str2Length; i++) {
			result.ptr[tempLength - 1 + i] = str2[i];
		}
		delete[] temp;
		return result;
	}

	stringy add(const int& num) {
		// Check if the current string is a valid number
		bool isNumber = true;
		for (int i = 0; i < this->length - 1; i++) { // Exclude null terminator
			if (this->ptr[i] < '0' || this->ptr[i] > '9') {
				isNumber = false;
				break;
			}
		}

		if (!isNumber) {
			// Create a temp String with "NaN"
			stringy temp("NaN");
			temp.length = 4;
			return temp;
		}
		else {
			// Convert this->ptr to an integer
			int val = 0;
			for (int i = 0; i < this->length - 1; i++) { // Exclude null terminator
				val = val * 10 + (this->ptr[i] - '0');
			}

			val += num;

			// Finding the length of val
			int valLength = 0;
			int tempVal = val;

			// Special case for val = 0
			if (val == 0) {
				valLength = 1;
			}
			else {
				while (tempVal != 0) {
					tempVal /= 10;
					valLength++;
				}
			}

			// Creating a temporary char array to store the result
			char* tempCharArray = new char[valLength + 1]; // +1 for null terminator
			tempCharArray[valLength] = '\0';

			// Convert val to char array
			tempVal = val;
			for (int i = valLength - 1; i >= 0; i--) {
				tempCharArray[i] = (tempVal % 10) + '0';
				tempVal /= 10;
			}

			// Create temp String object with the result
			stringy temp;
			temp.ptr = new char[valLength + 1];
			temp.length = valLength + 1; // Include null terminator

			// Copy tempCharArray to temp.ptr
			for (int i = 0; i <= valLength; i++) {
				temp.ptr[i] = tempCharArray[i];
			}

			delete[] tempCharArray;

			return temp;
		}
	}

	// remove member functions
	stringy remove(const stringy& str2) {
		// Array to store indices where str2 is found in this->ptr
		int* removeArray = new int[this->length];
		int removeArrayLength = 0;
		// Find all occurrences of str2 in this->ptr
		for (int i = 0; i < this->length; i++) {
			bool match = true;
			// Check if str2 matches at position i
			for (int j = 0; j < str2.getLength() - 1; j++) { // -1 to exclude null terminator
				if (this->ptr[i + j] != str2.getPtr()[j]) {
					match = false;
					break;
				}
			}
			// If we found a match, store the index
			if (match) {
				removeArray[removeArrayLength] = i;
				removeArrayLength++;
				// Skip to the end of the current match
				i += str2.getLength() - 2; // -2 to account for the increment in the for loop
			}
		}

		// Creating the new String object to return
		stringy result;

		// If no occurrences found, return copy of original
		if (removeArrayLength == 0) {
			delete[] removeArray;

			// Create a copy of current string
			result.length = this->length;
			result.ptr = new char[this->length];
			for (int i = 0; i < this->length; i++) {
				result.ptr[i] = this->ptr[i];
			}
			return result;
		}

		// Storing current string in temp array
		char* temp = new char[this->length];
		for (int i = 0; i < this->length; i++) {
			temp[i] = this->ptr[i];
		}

		// Calculating new length for result
		int newLength = this->length - removeArrayLength * (str2.getLength() - 1);

		// the result object
		result.length = newLength;
		result.ptr = new char[newLength];

		// Copying characters, skipping the matches
		int newIndex = 0; // newIndex stores the appropriate index of the new result.ptr
		for (int i = 0; i < this->length; i++) {
			bool skip = false;
			// Check if current index is part of any match
			for (int j = 0; j < removeArrayLength; j++) {
				if (i >= removeArray[j] && i < removeArray[j] + str2.getLength() - 1) {
					skip = true;
					break;
				}
			}
			if (skip) continue;
			// If not part of a match, copy character
			result.ptr[newIndex] = temp[i];
			newIndex++;
		}

		delete[] removeArray;
		delete[] temp;
		return result;
	}

	stringy remove(const char* str2) {
		// First calculating the length of str2
		int str2Length = 0;
		while (str2[str2Length] != '\0') {
			str2Length++;
		}
		str2Length++; // Including null terminator
		// Array to store indices where str2 is found in this->ptr
		int* removeArray = new int[this->length];
		int removeArrayLength = 0;
		// Find all occurrences of str2 in this->ptr
		for (int i = 0; i < this->length; i++) {
			bool match = true;
			// Check if str2 matches at position i
			for (int j = 0; j < str2Length - 1; j++) { // -1 to exclude null terminator
				if (this->ptr[i + j] != str2[j]) {
					match = false;
					break;
				}
			}
			// If we found a match, store the index
			if (match) {
				removeArray[removeArrayLength] = i;
				removeArrayLength++;
				// Skip to the end of the current match
				i += str2Length - 2; // -2 to account for the increment in the for loop
			}
		}

		// Create new String object to return
		stringy result;

		// If no occurrences found, return a copy of the original
		if (removeArrayLength == 0) {
			delete[] removeArray;

			// Create a copy of the current string
			result.length = this->length;
			result.ptr = new char[this->length];
			for (int i = 0; i < this->length; i++) {
				result.ptr[i] = this->ptr[i];
			}
			return result;
		}

		// Storing current string in temp array
		char* temp = new char[this->length];
		for (int i = 0; i < this->length; i++) {
			temp[i] = this->ptr[i];
		}

		// Calculating new length
		int newLength = this->length - removeArrayLength * (str2Length - 1);

		// Setting up the result object
		result.length = newLength;
		result.ptr = new char[newLength];

		// Copy characters, skipping the matches
		int newIndex = 0;
		for (int i = 0; i < this->length; i++) {
			bool skip = false;
			// Check if current index is part of any match
			for (int j = 0; j < removeArrayLength; j++) {
				if (i >= removeArray[j] && i < removeArray[j] + str2Length - 1) {
					skip = true;
					break;
				}
			}

			if (skip) continue;

			result.ptr[newIndex] = temp[i];
			newIndex++;
		}

		delete[] removeArray;
		delete[] temp;
		return result;
	}

	stringy remove(const int& num) {
		int intRep = 0, sign = 1, startIndex = 0; // intRep stores this->ptr in num format
		if (ptr[0] == '-') {
			sign = -1;
			startIndex = 1;
		}
		for (int i = startIndex; i < length - 1; i++) {
			if (ptr[i] < 48 || ptr[i] > 57) { // if any letter is not a number return NaN
				stringy temp;
				temp.ptr = new char[4] {'N', 'a', 'N', '\0'};
				temp.length = 4;
				return temp;
			}
		}
		// converting this->ptr to int datatype and storing in intRep
		for (int i = startIndex; i < length - 1; i++) {
			intRep = intRep * 10 + (ptr[i] - '0');
		}
		intRep *= sign;
		intRep -= num;
		int tempNum = intRep, size = (tempNum == 0) ? 1 : 0;
		bool isNegative = tempNum < 0;
		if (isNegative) tempNum = -tempNum;
		// getting the size of intRep
		while (tempNum) {
			size++;
			tempNum /= 10;
		}
		if (isNegative) size++;
		stringy temp;
		temp.ptr = new char[size + 1];
		temp.length = size + 1;
		temp.ptr[size] = '\0';
		tempNum = (intRep < 0) ? -intRep : intRep;
		for (int i = size - 1; i >= 0; i--) { // converting intRep to string and sotring in temp.ptr
			temp.ptr[i] = (tempNum % 10) + '0';
			tempNum /= 10;
		}
		if (isNegative) temp.ptr[0] = '-';
		return temp;
	}

	// equal member functions
	bool equal(const stringy& str2) const {
		// First check if lengths are equal
		if (this->length != str2.getLength()) {
			return 0;
		}

		// Compare character by character
		for (int i = 0; i < this->length; i++) {
			if (this->ptr[i] != str2.getPtr()[i]) {
				return 0;
			}
		}

		// If we reached here, strings are equal
		return 1;
	}
	bool equal(const char* str2) const {
		// First calculate the length of str2
		int str2Length = 0;
		while (str2[str2Length] != '\0') {
			str2Length++;
		}
		str2Length++; // Include the null terminator

		// Check if lengths are equal
		if (this->length != str2Length) {
			return 0;
		}

		// Compare character by character
		for (int i = 0; i < this->length; i++) {
			if (this->ptr[i] != str2[i]) {
				return 0;
			}
		}

		// If we reached here, strings are equal
		return 1;
	}

	bool operator!() {
		if (this->ptr[0] == '\0') return 1;
		else return false;
	}

	void addnew(const stringy& str2) { //appends a new string into the same string
		// Create a temporary array with enough space for the current string
		char* temp = new char[this->length];

		// Copy current string to temp
		for (int i = 0; i < this->length; i++) {
			temp[i] = this->ptr[i];
		}

		// Store the original length
		int tempLength = this->length;

		// Update the length (combining both strings, -1 because we'll have only one null terminator)
		this->length = this->length + str2.getLength() - 1;

		// Deleting the current ptr
		if (this->ptr != nullptr) {
			delete[] this->ptr;
		}

		// for the combined string
		this->ptr = new char[this->length];

		// Copy the original string (without null character)
		for (int i = 0; i < tempLength - 1; i++) {
			this->ptr[i] = temp[i];
		}

		// Copying str2's content (including null character)
		for (int i = 0; i < str2.getLength(); i++) {
			this->ptr[tempLength - 1 + i] = str2.getPtr()[i];
		}

		delete[] temp;
	}

	void addnew(const char* str2) {
		// Create a temporary array to store current string
		char* temp = new char[this->length + 1];

		// Copy current string to temp
		for (int i = 0; i < this->length; i++) {
			temp[i] = this->ptr[i];
		}
		temp[this->length] = '\0';

		// Store the original length
		int tempLength = this->length;

		// Calculate the length of str2
		int str2Length = 0;
		while (str2[str2Length] != '\0') {
			str2Length++;
		}
		str2Length++; // for null terminator

		// Update the length (combining both strings, -1 because we'll have only one null terminator)
		this->length = this->length + str2Length - 1;

		// Delete the current ptr if it's not nullptr
		if (this->ptr != nullptr) {
			delete[] this->ptr;
		}

		// Allocate new memory for the combined string
		this->ptr = new char[this->length];

		// Copy the original string (without null character)
		for (int i = 0; i < tempLength - 1; i++) {
			this->ptr[i] = temp[i];
		}

		// Copy str2's content (including null character)
		for (int i = 0; i < str2Length; i++) {
			this->ptr[tempLength - 1 + i] = str2[i];
		}

		delete[] temp;
	}

	void removesub(const stringy& str2) { // removes the substring from the same string
		// Array to store indices where str2 is found in this->ptr
		int* removeArray = new int[this->length];
		int removeArrayLength = 0;

		// Find all occurrences of str2 in this->ptr
		for (int i = 0; i < this->length; i++) {
			bool match = true;

			// Check if str2 matches at position i
			for (int j = 0; j < str2.getLength() - 1; j++) { // -1 to exclude null terminator
				if (this->ptr[i + j] != str2.getPtr()[j]) {
					match = false;
					break;
				}
			}

			// If we found a match, store the index
			if (match) {
				removeArray[removeArrayLength] = i;
				removeArrayLength++;
				// Skip to the end of the current match
				i += str2.getLength() - 2; // -2 to account for the increment in the for loop
			}
		}

		// If no occurrences found, return unchanged
		if (removeArrayLength == 0) {
			delete[] removeArray;
		}

		// Storing current string in temp array
		char* temp = new char[this->length];
		for (int i = 0; i < this->length; i++) {
			temp[i] = this->ptr[i];
		}

		// Calculating new length of this->ptr
		int newLength = this->length - removeArrayLength * (str2.getLength() - 1);

		// Deleting current ptr and allocating new memory
		if (this->ptr != nullptr) {
			delete[] this->ptr;
		}
		this->ptr = new char[newLength];

		// Copy characters, skipping the matches
		int newIndex = 0; // newIndex stores the appropriate index of the new this->ptr
		for (int i = 0; i < this->length; i++) {
			bool skip = false;

			// Check if current index is part of any match
			for (int j = 0; j < removeArrayLength; j++) {
				if (i >= removeArray[j] && i < removeArray[j] + str2.getLength() - 1) {
					skip = true;
					break;
				}
			}

			if (skip) continue;

			// If not part of a match, copy character
			this->ptr[newIndex] = temp[i];
			newIndex++;
		}

		this->length = newLength;

		delete[] removeArray;
		delete[] temp;
	}

	void removesub(const char* str2) {
		// First calculating the length of str2
		int str2Length = 0;
		while (str2[str2Length] != '\0') {
			str2Length++;
		}
		str2Length++; // Including null terminator

		// Array to store indices where str2 is found in this->ptr
		int* removeArray = new int[this->length];
		int removeArrayLength = 0;

		// Find all occurrences of str2 in this->ptr
		for (int i = 0; i < this->length; i++) {
			bool match = true;

			// Check if str2 matches at position i
			for (int j = 0; j < str2Length - 1; j++) { // -1 to exclude null terminator
				if (this->ptr[i + j] != str2[j]) {
					match = false;
					break;
				}
			}

			// If we found a match, store the index
			if (match) {
				removeArray[removeArrayLength] = i;
				removeArrayLength++;
				// Skip to the end of the current match
				i += str2Length - 2; // -2 to account for the increment in the for loop
			}
		}

		// If no occurrences found, return unchanged
		if (removeArrayLength == 0) {
			delete[] removeArray;
		}

		// Store current string in temp array
		char* temp = new char[this->length];
		for (int i = 0; i < this->length; i++) {
			temp[i] = this->ptr[i];
		}

		// Calculating new length
		int newLength = this->length - removeArrayLength * (str2Length - 1);

		// Deleting current ptr and allocating new memory
		if (this->ptr != nullptr) {
			delete[] this->ptr;
		}
		this->ptr = new char[newLength];

		// Copy characters, skipping the matches
		int newIndex = 0;
		for (int i = 0; i < this->length; i++) {
			bool skip = false;

			// Check if current index is part of any match
			for (int j = 0; j < removeArrayLength; j++) {
				if (i >= removeArray[j] && i < removeArray[j] + str2Length - 1) {
					skip = true;
					break;
				}
			}

			if (skip) continue;

			this->ptr[newIndex] = temp[i];
			newIndex++;
		}

		this->length = newLength;

		delete[] removeArray;
		delete[] temp;
	}

	// slice member functions


	// changing case member functions
	stringy lower() {
		stringy temp(*this);
		for (int i = 0; i < this->length - 1; i++) {
			if (this->ptr[i] >= 65 && this->ptr[i] <= 90) { // if upper-case then add 32
				temp.ptr[i] += 32;
			}
		}
		return temp;
	}

	stringy upper() {
		stringy temp(*this);
		for (int i = 0; i < this->length - 1; i++) {
			if (this->ptr[i] >= 97 && this->ptr[i] <= 122) { // if lower-case then subtract 32
				temp.ptr[i] -= 32;
			}
		}
		return temp;
	}

	stringy title() {
		stringy temp = *this;

		if (ptr[0] >= 97 && ptr[0] <= 122) {
			temp.ptr[0] -= 32;
		}

		for (int i = 1; i < length - 1; i++) {
			if (ptr[i - 1] == ' ' && ptr[i] >= 97 && ptr[i] <= 122) { // if letter has a space behid and the letter's lower-case then capitalize it
				temp.ptr[i] -= 32;
			}
			else if (ptr[i - 1] != ' ' && ptr[i] >= 65 && ptr[i] <= 90) { // if letter does not have a space behind it and the letter is upper-case then make it lower-case
				temp.ptr[i] += 32;
			}
		}
		return temp;
	}

	stringy swapcase() {
		stringy temp = *this;
		for (int i = 0; i < this->length - 1; i++) {
			if (this->ptr[i] >= 97 && this->ptr[i] <= 122) {
				temp.ptr[i] -= 32;
			}
			else if (this->ptr[i] >= 65 && this->ptr[i] <= 90) {
				temp.ptr[i] += 32;
			}
		}
		return temp;
	}

	// startswith and endswith member functions
	bool startsWith(const char* str2) {
		// storing length of str2 in i
		int i = 0;
		while (str2[i] != '\0') {
			i++;
		}
		
		bool sameStart = true;
		for (int j = 0; j < i; j++) {
			if (ptr[j] != str2[j]) {
				sameStart = false;
				break;
			}
		}

		return sameStart;
	}

	bool startsWith(stringy& str2) {
		// just passing str2.ptr's value to bool startsWith(const char*);
		return startsWith(str2.ptr);
	}

	bool endsWith(const char* str2) {
		// storing length of str2 in i
		int i = 0;
		while (str2[i] != '\0') {
			i++;
		}

		bool sameEnd = true;
		for (int j = this->length - 2; j > (this->length - 2) - i; j--) {
			if (ptr[j] != str2[j - (length - 1 - i)]) {
				sameEnd = false;
				break;
			}
		}

		return sameEnd;
	}

	bool endsWith(stringy& str2) {
		// just passing str2.ptr's value to bool endsWith(const char*);
		return endsWith(str2.ptr);
	}

	// joining and splitting
	stringy join(const char* characterArg) {
		stringy temp;
		temp.length = (this->length - 1) * 2;
		temp.ptr = new char[temp.length + 1];

		int tempIndex = 0;
		for (int i = 0; i < this->length - 1; i++) {
			temp.ptr[tempIndex++] = this->ptr[i];

			if (i < this->length - 2) {
				int j = 0;
				while (characterArg[j] != '\0') {
					temp.ptr[tempIndex++] = characterArg[j++];
				}
			}
		}

		temp.ptr[tempIndex] = '\0';
		return temp;
	}

	stringy join(stringy& str2) {
		return join(str2.ptr);
	}

	stringy* split(const char* character, int& size) {
		// checking how many times character appears
		int count = 1; // if there's no character then the size of resulting length array will be 1
		for (int i = 0; i < this->length - 1; i++) {
			if (ptr[i] == *character) count++;
		}
		stringy* result = new stringy[count];
		int startingIndexOfDivision = 0;
		// storing the divisions in result
		for (int i = 0; i < count; i++) {
			// creating temp String
			stringy temp;
			// calculating the length of the division
			int j = startingIndexOfDivision;
			while (j < length - 1 && this->ptr[j] != *character) { // Artificial Intelligence
				j++;
			}
			temp.ptr = new char[j - startingIndexOfDivision + 1];
			// storing values inside division of the correct letters from ptr
			for (int k = startingIndexOfDivision; k < j; k++) {
				temp.ptr[k - startingIndexOfDivision] = this->ptr[k];
			}
			temp.ptr[j - startingIndexOfDivision] = '\0';
			temp.length = j - startingIndexOfDivision + 1;
			result[i] = temp; // assignment operator will be called here for which i had to make it from scratch :(
			startingIndexOfDivision = j + 1; // to skip the character
		}
		size = count;
		return result;
	}

	stringy* split(stringy& str2, int& size) {
		return split(str2.ptr, size);
	}

	// replace function
	stringy replace(const char* string1, const char* string2) {
		stringy temp;
		// finding lengths of string1 and string2
		int length1 = 0;
		while (string1[length1] != '\0') {
			length1++;
		}

		int length2 = 0;
		while (string2[length2] != '\0') {
			length2++;
		}

		int count = 0;// count stores how many times string1 repeats in this->ptr
		for (int i = 0; i < this->length-1; i++) {
			bool match = true;
			for (int j = 0; j < length1; j++) {
				if (this->ptr[i + j] != string1[j]) {
					match = false;
					break;
				}
			}
			if (match) {
				count++;
				i += length1;
			}
		}

		// newLength will have the lengths of string2 included in palce of string1
		int newLength = (this->length) - count * length1 + count * length2;
		temp.ptr = new char[newLength];
		temp.length = newLength;

		int tempIndex = 0;
		int i = 0;
		while (i < this->length) {
			bool match = true;
			// checking if string1 appears in this->ptr and storing boolean result in variable match
			for (int j = 0; j < length1; j++) {
				if (this->ptr[i + j] != string1[j]) {
					match = false;
					break;
				}
			}

			if (match) { // if string1 appears then add string2 in temp.ptr
				for (int j = 0; j < length2; j++) {
					temp.ptr[tempIndex++] = string2[j];
				}
				i += length1;
				continue;
			}

			temp.ptr[tempIndex++] = this->ptr[i++];
		}

		return temp;
	}

	stringy replace(stringy& str1, stringy& str2) {
		return replace(str1.ptr, str2.ptr);
	}

	// slice function
	stringy slice(const char* slicingString) {
		stringy temp;
		//getting length of this->ptr
		int numbers[3] = { -999,-999,1 }; // default value for step will be 1
		int numbersIndex = 0;

		int i = 0;
		while (slicingString[i] != '\0') { // -11:20:-2
			if (slicingString[i] == ':') numbersIndex++;
			else if (slicingString[i] == '-') { // if negative number
				if (slicingString[i + 2] >= 48 && slicingString[i + 2] <= 57) { // if it's a 2 digit number
					numbers[numbersIndex] = -1 * ((slicingString[i + 1] - '0') * 10 + (slicingString[i + 2] - '0'));
					i += 2;
				}
				else { // if it's a 1 digit number
					numbers[numbersIndex] = -1 * (slicingString[i + 1] - '0');
					i++;
				}
			}
			else if (slicingString[i] >= 48 && slicingString[i] <= 57) { // if positive number
				if (slicingString[i + 1] >= 48 && slicingString[i + 1] <= 57) { // if it's a 2 digit number
					numbers[numbersIndex] = (slicingString[i] - '0') * 10 + (slicingString[i + 1] - '0');
					i++;
				}
				else { // if it's a 1 digit number
					numbers[numbersIndex] = slicingString[i] - '0';
				}
			}
			i++;
		}

		// if numbers[0] or numbers[1] is unchanged ie -999 set them default values based on the step
		if (numbers[2] > 0) { // if step positive
			if (numbers[0] == -999) {
				numbers[0] = 0;
			}
			if (numbers[1] == -999) {
				numbers[1] = this->length - 1;
			}
		}
		else { // if step negative
			if (numbers[0] == -999) {
				numbers[0] = this->length - 2;
			}
		}

		// converting negative numbers to positive
		if (numbers[0] < 0) {
			numbers[0] = (this->length - 1) + numbers[0];
		}
		if (numbers[1] < 0 && numbers[1] != -999) {
			numbers[1] = (this->length - 1) + numbers[1];
		}

		if (numbers[2] == 0) { // fool-proof code
			return temp;
		}

		if (numbers[2] < 0) { // if step is negative
			int length = 0;
			if (numbers[1] == -999) numbers[1] = -1;
			for (int a = numbers[0]; a > numbers[1]; a += numbers[2]) {
				length++;
			}
			length++; // for null character
			temp.ptr = new char[length];
			temp.length = length;
			int tempIndex = 0;
			// copying values into temp.ptr
			for (int a = numbers[0]; a > numbers[1]; a += numbers[2]) {
				temp.ptr[tempIndex] = this->ptr[a];
				tempIndex++;
			}
			temp.ptr[length - 1] = '\0';
		}
		else { // if step is positive
			int length = 0;
			for (int a = numbers[0]; a < numbers[1]; a += numbers[2]) {
				length++;
			}
			length++; // for null character
			temp.ptr = new char[length];
			temp.length = length;
			int tempIndex = 0;
			// copying values into temp.ptr
			for (int a = numbers[0]; a < numbers[1]; a += numbers[2]) {
				temp.ptr[tempIndex] = this->ptr[a];
				tempIndex++;
			}
			temp.ptr[length - 1] = '\0';
		}
		return temp;
	}

	stringy slice(const stringy& str2) {
		return slice(str2.ptr);
	}

	// destructor
	~stringy() {
		if (ptr!=nullptr)
			delete[] ptr;
		ptr = nullptr;
		length = 0;
	}
};