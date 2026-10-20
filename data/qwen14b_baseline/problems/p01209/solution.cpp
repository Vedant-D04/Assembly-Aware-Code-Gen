#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int convertToDecimal(const string& num, int base) {
    int result = 0;
    for (char c : num) {
        if (c >= '0' && c <= '9') {
            result = result * base + (c - '0');
        } else {
            result = result * base + (c - 'A' + 10);
        }
    }
    return result;
}

int countTrailingZeros(int n, int m) {
    int count = 0;
    for (int i = n; i <= m; i *= n) {
        count += m / i;
    }
    return count;
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line == "0 0") break;
        
        int pos = line.find(' ');
        int base = stoi(line.substr(0, pos));
        string numStr = line.substr(pos + 1);
        
        int m = convertToDecimal(numStr, base);
        int trailingZeros = countTrailingZeros(base, m);
        
        cout << trailingZeros << endl;
    }
    return 0;
}
