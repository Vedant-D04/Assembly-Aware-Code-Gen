#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringPart(int x, int y) {
    std::unordered_map<int, int> remainderIndex;
    std::vector<int> digits;
    
    int nonRepeatingCount = 0;
    while (x > 0) {
        if (remainderIndex.find(x) != remainderIndex.end()) {
            break;
        }
        
        remainderIndex[x] = nonRepeatingCount;
        x *= 10;
        digits.push_back(x / y);
        x %= y;
        nonRepeatingCount++;
    }
    
    int repeatingLength = 0;
    if (x > 0) {
        repeatingLength = nonRepeatingCount - remainderIndex[x];
    }
    
    return {nonRepeatingCount - repeatingLength, repeatingLength};
}

int main() {
    int x, y;
    while (std::cin >> x >> y && (x != 0 || y != 0)) {
        auto result = findRecurringPart(x, y);
        std::cout << result.first << " " << result.second << std::endl;
    }
    
    return 0;
}
