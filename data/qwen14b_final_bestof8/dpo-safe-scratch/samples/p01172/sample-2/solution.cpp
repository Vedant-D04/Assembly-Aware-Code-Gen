#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    while (true) {
        int x, y;
        cin >> x >> y;
        if (x == 0 && y == 0) break;
        
        // Calculate non-recurring part
        int non_recurring = 0;
        while (x < y) {
            x *= 10;
            non_recurring++;
        }
        
        unordered_map<int, int> seen;
        int recurring_start = -1;
        int recurring_length = 0;
        
        while (x != 0) {
            if (seen.find(x) != seen.end()) {
                recurring_start = seen[x];
                recurring_length = seen.size() - recurring_start;
                break;
            }
            seen[x] = seen.size();
            x %= y;
            x *= 10;
        }
        
        cout << non_recurring - (recurring_start == -1 ? 0 : recurring_start) << " " << recurring_length << endl;
    }
    return 0;
}
