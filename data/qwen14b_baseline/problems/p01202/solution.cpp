#include <iostream>
#include <string>

bool isNaturalScore(const std::string& score) {
    if (score.empty()) return true;

    char lastStep = ' ';
    char currentFoot = 'L'; // Start with left foot

    for (char arrow : score) {
        if (arrow == lastStep) {
            return false; // Same panel stepped on consecutively
        }

        if ((currentFoot == 'L' && (arrow == 'L' || arrow == 'R')) ||
            (currentFoot == 'R' && (arrow == 'U' || arrow == 'D'))) {
            return false; // Legs crossing or upper body not facing forward
        }

        // Alternate feet
        currentFoot = (currentFoot == 'L') ? 'R' : 'L';
        lastStep = arrow;
    }

    return true;
}

int main() {
    int numDataSets;
    std::cin >> numDataSets;

    while (numDataSets--) {
        std::string score;
        std::cin >> score;
        if (isNaturalScore(score)) {
            std::cout << "Yes\n";
        } else {
            std::cout << "No\n";
        }
    }

    return 0;
}
