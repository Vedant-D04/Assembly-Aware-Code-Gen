#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

pair<int, int> findRecurringPart(int x, int y) {
    vector<int> remainders;
    unordered_map<int, int> remainderIndex;
    int quotient = 0;
    
    while (x != 0) {
        if (remainderIndex.find(x) != remainderIndex.end()) {
            // Recurring part found
            int start = remainderIndex[x];
            return {start, remainders.size() - start};
        }
        
        remainderIndex[x] = remainders.size();
        x *= 10;
        quotient = x / y;
        remainders.push_back(quotient);
        x %= y;
    }
    
    // No recurring part
    return {remainders.size(), 0};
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
