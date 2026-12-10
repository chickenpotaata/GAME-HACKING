// 3-1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdio>

char read_from(char *buffer, int index){
	int arraySize = sizeof(buffer) / sizeof(char);

	if (index < 0 || index > arraySize) {
		return '0';
	}
	return buffer[index];
}
bool write_to(char *buffer, int index, char value) {
	int arraySize = sizeof(buffer) / sizeof(char);

	if (index < 0 || index > arraySize) {
		return false;
	}
	buffer[index] = value;
	return true;
}

int main() {
	char lower[] = "abc?e";
	char upper[] = "ABC?E";
	char* upper_ptr = upper;  // Equivalent: &upper[0]

	lower[3] = 'd';  // lower now contains a b c d e \0
	upper_ptr[3] = 'D'; // upper now contains A B C D E \0

	char letter_d = lower[3];  // letter_d equals 'd'
	char letter_D = upper_ptr[3]; // letter_D equals 'D'

	printf("lower: %s\nupper: %s\n", lower, upper);

	// the safe way to write and do this
	char letter_lower = read_from(lower, 0);
	char letter_upper = read_from(upper, 0);
	
	printf("%c\n", letter_lower);
	printf("%c\n", letter_upper);
	printf("lower: %s\nupper: %s\n", lower, upper);

	write_to(lower, 0, 'c');
	write_to(upper, 0, 'C');

	printf("lower: %s\nupper: %s\n", lower, upper);

}