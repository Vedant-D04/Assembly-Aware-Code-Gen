#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();
    int maxLength = 0;
    int currentLength = 0;

    for (int i = 0; i < n; ++i) {
        if (s[i] == 'A' || s[i] == 'C' || s[i] == 'G' || s[i] == 'T') {
            ++currentLength;
        } else {
            if (currentLength > maxLength) {
                maxLength = currentLength;
            }
            currentLength = 0;
        }
    }

    // Check the last sequence
    if (currentLength > maxLength) {
        maxLength = currentLength;
    }

    cout << maxLength << '\n';

    return 0;
}
