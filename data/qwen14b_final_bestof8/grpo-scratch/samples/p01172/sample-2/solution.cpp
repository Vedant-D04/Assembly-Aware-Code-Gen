#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

pair<int, int> findRecurringPart(int x, int y) {
    vector<int> remainders;
    unordered_map<int, int> remainderIndex;
    
    int quotient = 0;
    int remainder = x % y;
    
    // Find the non-repeating part
    int nonRepeatingLength = 0;
    while (remainder != 0 && remainderIndex.find(remainder) == remainderIndex.end()) {
        remainderIndex[remainder] = remainders.size();
        remainders.push_back(remainder);
        remainder *= 10;
        int digit = remainder / y;
        quotient = quotient * 10 + digit;
        remainder %= y;
        nonRepeatingLength++;
    }
    
    if (remainder == 0) {
        return {nonRepeatingLength, 0};
    }
    
    // Find the repeating part
    int repeatingStart = remainderIndex[remainder];
    int repeatingLength = remainders.size() - repeatingStart;
    
    return {repeatingStart, repeatingLength};
}

int main() {
    int x, y;
    while (cin >> x >> y) {
        if (x == 0 && y == 0) break;
        auto result = findRecurringPart(x, y);
        cout << result.first << " " << result.second << endl;
    }
    return 0;
}
