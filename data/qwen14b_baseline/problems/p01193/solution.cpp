#include <iostream>
#include <string>
#include <cctype>

using namespace std;

int main() {
    string input;
    while (getline(cin, input)) {
        int R1 = 0, R2 = 0;
        char R3 = '\0';
        bool error = false;

        for (char ch : input) {
            if (isdigit(ch)) {
                R2 = R2 * 10 + (ch - '0');
                if (R2 > 9999) {
                    error = true;
                    break;
                }
            } else if (ch == '+' || ch == '-' || ch == '*') {
                if (R3 != '\0') {
                    if (R3 == '+') {
                        R1 += R2;
                    } else if (R3 == '-') {
                        R1 -= R2;
                    } else if (R3 == '*') {
                        R1 *= R2;
                    }
                    if (R1 < 0 || R1 > 9999) {
                        error = true;
                        break;
                    }
                } else {
                    R1 = R2;
                }
                R2 = 0;
                R3 = ch;
            } else if (ch == '=') {
                if (R3 != '\0') {
                    if (R3 == '+') {
                        R1 += R2;
                    } else if (R3 == '-') {
                        R1 -= R2;
                    } else if (R3 == '*') {
                        R1 *= R2;
                    }
                    if (R1 < 0 || R1 > 9999) {
                        error = true;
                    }
                }
                break;
            }
        }

        if (error) {
            cout << "E" << endl;
        } else {
            cout << R1 << endl;
        }
    }
    return 0;
}
