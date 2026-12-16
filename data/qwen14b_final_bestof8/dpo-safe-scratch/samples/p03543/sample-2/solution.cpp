#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;

    // Convert the integer to a string to easily access each digit
    string strN = to_string(N);

    // Check for three or more consecutive same digits
    if (strN[0] == strN[1] && strN[1] == strN[2]) {
        cout << "Yes" << endl;
    } else if (strN[1] == strN[2] && strN[2] == strN[3]) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
