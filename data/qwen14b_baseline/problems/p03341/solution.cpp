#include <iostream>
#include <string>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::string S;
    std::cin >> S;

    int countE = 0, countW = 0;

    // Count the number of 'E' and 'W' in the string
    for (char c : S) {
        if (c == 'E') {
            countE++;
        } else {
            countW++;
        }
    }

    // The minimum number of changes needed is the smaller of the two counts
    int minChanges = std::min(countE, countW);

    std::cout << minChanges << std::endl;

    return 0;
}
