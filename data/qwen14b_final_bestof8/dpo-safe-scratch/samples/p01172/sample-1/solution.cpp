#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

pair<int, int> findRecurringCycle(int numerator, int denominator) {
    vector<int> remainderPositions;
    unordered_map<int, int> seenRemainders;
    int position = 0;
    int remainder = numerator % denominator;

    while (remainder != 0) {
        if (seenRemainders.find(remainder) != seenRemainders.end()) {
            int start = seenRemainders[remainder];
            return {start, position - start};
        }
        seenRemainders[remainder] = position;
        remainder *= 10;
        remainderPositions.push_back(remainder / denominator);
        remainder %= denominator;
        position++;
    }

    return {0, 0};
}

int main() {
    int x, y;
    while (cin >> x >> y && !(x == 0 && y == 0)) {
        auto [nonRepeating, repeating] = findRecurringCycle(x, y);
        cout << nonRepeating << " " << repeating << endl;
    }
    return 0;
}
