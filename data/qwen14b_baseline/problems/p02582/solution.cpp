#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;

    int max_rainy_days = 0;
    int current_streak = 0;

    for (char c : S) {
        if (c == 'R') {
            current_streak++;
            if (current_streak > max_rainy_days) {
                max_rainy_days = current_streak;
            }
        } else {
            current_streak = 0;
        }
    }

    std::cout << max_rainy_days << std::endl;
    return 0;
}
