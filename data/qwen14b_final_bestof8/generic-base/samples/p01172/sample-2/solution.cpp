#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

pair<int, int> findRecurringPart(int x, int y) {
    vector<int> remainders;
    unordered_map<int, int> seen;
    int non_repeating = 0;
    int repeating_length = 0;

    while (x != 0) {
        if (seen.count(x)) {
            repeating_length = remainders.size() - seen[x];
            break;
        }
        seen[x] = remainders.size();
        x *= 10;
        remainders.push_back(x / y);
        x %= y;
        if (non_repeating == 0 && remainders[0] != 0)
            non_repeating = remainders.size();
    }

    return {non_repeating, repeating_length};
}

int main() {
    int x, y;
    while (cin >> x >> y) {
        if (x == 0 && y == 0) break;
        auto [non_repeating, repeating_length] = findRecurringPart(x, y);
        cout << non_repeating << " " << repeating_length << "\n";
    }
    return 0;
}
