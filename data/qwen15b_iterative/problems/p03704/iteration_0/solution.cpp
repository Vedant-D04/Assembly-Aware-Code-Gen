#include <iostream>
#include <string>

// Function to reverse the digits of a number
int reverseNumber(int num) {
    int reversed = 0;
    while (num > 0) {
        reversed = reversed * 10 + num % 10;
        num /= 10;
    }
    return reversed;
}

// Function to check if a number satisfies the condition rev(N) = N + D
bool isValidNumber(int num, int D) {
    return reverseNumber(num) == num + D;
}

int main() {
    int D;
    std::cin >> D;

    // Count the number of valid numbers
    int count = 0;
    for (int i = 1; i <= 1000000000; ++i) {
        if (isValidNumber(i, D)) {
            count++;
        }
    }

    // Print the result
    std::cout << count << std::endl;

    return 0;
}
