#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    int rockWins = 0;
    int paperWins = 0;
    int ties = 0;

    for (char c : s) {
        if (c == 'p') {
            paperWins++;
            if (rockWins > paperWins) {
                rockWins--;
                ties++;
            }
        } else {
            rockWins++;
            if (paperWins > rockWins) {
                paperWins--;
                ties++;
            }
        }
    }

    int maxScore = rockWins - paperWins + ties;
    std::cout << maxScore << std::endl;

    return 0;
}
