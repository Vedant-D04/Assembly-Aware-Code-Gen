#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

pair<int, int> solve(int x, int y) {
    int non_repeating = 0;
    int repeating = 0;
    unordered_map<int, int> seen;
    vector<int> remainder_positions;
    
    while (x != 0) {
        if (seen.find(x) != seen.end()) {
            repeating = remainder_positions.size() - seen[x];
            break;
        }
        seen[x] = remainder_positions.size();
        remainder_positions.push_back(x);
        x *= 10;
        non_repeating++;
        if (x < y) {
            non_repeating--;
            x *= 10;
        }
        x %= y;
    }
    
    return {non_repeating, repeating};
}

int main() {
    int x, y;
    while (cin >> x >> y) {
        if (x == 0 && y == 0) break;
        auto result = solve(x, y);
        cout << result.first << " " << result.second << endl;
    }
    return 0;
}
