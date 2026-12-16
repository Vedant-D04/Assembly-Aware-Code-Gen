#include <iostream>
#include <string>

int main() {
    int N;
    std::string s;
    std::cin >> N >> s;

    int operations = 0;

    // Iterate through the string in steps of 3
    for (int i = 0; i <= N - 3; ++i) {
        if (s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            // Perform the operation
            operations++;
            // Update the string after the operation
            s[i] = '0';
            s[i + 2] = '0';
            s[i + 1] = '1';
            // Move the index forward to avoid overlapping operations
            i += 2;
        }
    }

    std::cout << operations << std::endl;

    return 0;
}
