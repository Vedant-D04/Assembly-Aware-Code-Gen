#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

int evaluate(const vector<string>& lines, int& index) {
    char op = lines[index][0];
    index++;
    if (op >= '0' && op <= '9') {
        return op - '0';
    }
    
    int result = 0;
    if (op == '+') {
        while (index < lines.size() && lines[index][0] != '*') {
            result += evaluate(lines, index);
        }
    } else if (op == '*') {
        result = 1;
        while (index < lines.size()) {
            result *= evaluate(lines, index);
        }
    }
    return result;
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line == "0") break;
        
        int n = stoi(line);
        vector<string> lines;
        for (int i = 0; i < n; ++i) {
            getline(cin, line);
            lines.push_back(line);
        }
        
        int index = 0;
        cout << evaluate(lines, index) << endl;
    }
    return 0;
}
