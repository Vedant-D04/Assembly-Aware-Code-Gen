#include <iostream>
#include <vector>

// Function to reverse the digits of a number
int reverse(int num) {
    int reversed = 0;
    while (num > 0) {
        reversed = reversed * 10 + num % 10;
        num /= 10;
    }
    return reversed;
}

// Function to check if a number satisfies the condition rev(N) = N + D
bool isValid(int N, int D) {
    return reverse(N) == N + D;
}

int main() {
    int D;
    std::cin >> D;

    // Count the number of valid N
    int count = 0;
    for (int i = 1; i <= 1e9; ++i) {
        if (isValid(i, D)) {
            ++count;
        }
    }

    std::cout << count << std::endl;

    return 0;
}
