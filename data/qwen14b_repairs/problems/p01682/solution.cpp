#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>

using namespace std;

const int MOD = 1000000007;

int parseNumber(const string& str, int& pos) {
    int num = 0;
    while (pos < str.size() && isdigit(str[pos])) {
        num = num * 10 + (str[pos] - '0');
        pos++;
    }
    return num;
}

int parseExpr(const string& str, int& pos);

int parseTerm(const string& str, int& pos) {
    if (str[pos] == 'S') {
        pos += 2; // skip "S<"
        int innerValue = parseExpr(str, pos);
        pos++; // skip ">"
        return (innerValue * innerValue) % MOD;
    } else {
        return parseNumber(str, pos);
    }
}

int parseExpr(const string& str, int& pos) {
    int result = parseTerm(str, pos);
    while (pos < str.size() && str[pos] == '>') {
        pos += 2; // skip ">>"
        int rightTerm = parseTerm(str, pos);
        result = (result >> rightTerm);
    }
    return result;
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line == "#") break;
        int pos = 0;
        cout << parseExpr(line, pos) << endl;
    }
    return 0;
}
