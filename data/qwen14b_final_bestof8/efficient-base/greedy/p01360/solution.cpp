#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string input;
    while (cin >> input && input != "#") {
        int n = input.size();
        int violations = 0;
        char prev = '0'; // Initial value to indicate no previous step

        for (int i = 0; i < n; ++i) {
            if (input[i] == prev) {
                ++violations;
                prev = '0'; // Reset previous step after violation
            } else {
                prev = input[i];
            }
        }

        cout << violations << '\n';
    }

    return 0;
}
