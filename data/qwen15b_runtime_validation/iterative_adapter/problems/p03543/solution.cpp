#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    // Check if the number has three or more consecutive same digits
    if (n >= 1000 && n <= 9999) {
        string numStr = to_string(n);
        for (size_t i = 0; i < numStr.length() - 2; ++i) {
            if (numStr[i] == numStr[i + 1] && numStr[i + 1] == numStr[i + 2]) {
                cout << "Yes" << endl;
                return 0;
            }
        }
    }

    cout << "No" << endl;
    return 0;
}
