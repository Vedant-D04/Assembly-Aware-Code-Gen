#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    int x, y;
    while (cin >> x >> y) {
        if (x == 0 && y == 0) break;

        unordered_map<int, int> seen;
        int integer_part = x / y;
        int remainder = x % y;
        string decimal_part = "";
        int start_loop = -1;
        int loop_length = 0;

        int pos = 0;
        while (remainder != 0) {
            if (seen.find(remainder) != seen.end()) {
                start_loop = seen[remainder];
                loop_length = pos - start_loop;
                break;
            }
            seen[remainder] = pos;
            remainder *= 10;
            decimal_part += char('0' + remainder / y);
            remainder %= y;
            pos++;
        }

        int non_repeating_length = (start_loop == -1) ? decimal_part.size() : start_loop;
        cout << non_repeating_length << " " << loop_length << endl;
    }
}
