#include <iostream>
#include <string>
#include <vector>

using namespace std;

char getCharAtPosition(const string& s, int pos) {
    if (pos < 0 || pos >= s.size()) return '0';
    return s[pos];
}

int main() {
    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        
        string decompressed;
        int num = 0;
        bool inNumber = false;
        for (char c : s) {
            if (isdigit(c)) {
                num = num * 10 + (c - '0');
                inNumber = true;
            } else if (c == '(') {
                int openCount = 1;
                string subseq;
                while (openCount != 0) {
                    char next = *++s.rbegin();
                    if (next == '(') openCount++;
                    else if (next == ')') openCount--;
                    subseq += next;
                }
                reverse(subseq.begin(), subseq.end());
                s.resize(s.size() - subseq.size() - 1); // remove the closing parenthesis
                for (int j = 0; j < num; ++j) {
                    decompressed += getCharAtPosition(subseq, j);
                }
                num = 0;
                inNumber = false;
            } else {
                if (inNumber) {
                    for (int j = 0; j < num; ++j) {
                        decompressed += c;
                    }
                    num = 0;
                } else {
                    decompressed += c;
                }
                inNumber = false;
            }
        }
        
        cout << getCharAtPosition(decompressed, i) << endl;
    }
    return 0;
}
