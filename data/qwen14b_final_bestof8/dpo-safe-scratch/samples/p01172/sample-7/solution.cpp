#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    int x, y;
    while (cin >> x >> y) {
        if (x == 0 && y == 0) break;
        
        unordered_map<int, int> remainder_positions;
        int quotient = x / y;
        int remainder = x % y;
        
        string decimal_part = "";
        int non_repeating_length = 0;
        int repeating_length = 0;
        
        while (remainder != 0) {
            if (remainder_positions.find(remainder) != remainder_positions.end()) {
                non_repeating_length = remainder_positions[remainder];
                repeating_length = decimal_part.length() - non_repeating_length;
                break;
            }
            
            remainder_positions[remainder] = decimal_part.length();
            remainder *= 10;
            int digit = remainder / y;
            decimal_part += to_string(digit);
            remainder %= y;
        }
        
        cout << non_repeating_length << " " << repeating_length << endl;
    }
    
    return 0;
}
