#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    int rockCount = 0;
    int paperCount = 0;
    int score = 0;

    for (char c : s) {
        if (c == 'g') {
            rockCount++;
        } else {
            paperCount++;
        }

        // Ensure the condition (※) is satisfied
        if (paperCount > rockCount) {
            paperCount--;
        }

        // Calculate the score based on the current state
        if (rockCount > paperCount) {
            score += 1;
        } else if (paperCount > rockCount) {
            score -= 1;
        }
    }

    std::cout << score << std::endl;

    return 0;
}
