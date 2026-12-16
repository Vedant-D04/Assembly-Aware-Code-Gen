#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

pair<int, int> findRecurringPart(int x, int y) {
    vector<int> remainders;
    unordered_map<int, int> remainderIndex;
    
    int nonRecurringCount = 0;
    while (x != 0) {
        if (remainderIndex.find(x) != remainderIndex.end()) {
            break;
        }
        remainderIndex[x] = remainders.size();
        x *= 10;
        remainders.push_back(x / y);
        x %= y;
        if (x == 0) {
            break;
        }
    }
    
    if (x == 0) {
        return {nonRecurringCount, 0};
    } else {
        int start = remainderIndex[x];
        return {start, remainders.size() - start};
    }
}

int main() {
    int x, y;
    while (cin >> x >> y) {
        if (x == 0 && y == 0) {
            break;
        }
        auto result = findRecurringPart(x, y);
        cout << result.first << " " << result.second << endl;
    }
    return 0;
}
