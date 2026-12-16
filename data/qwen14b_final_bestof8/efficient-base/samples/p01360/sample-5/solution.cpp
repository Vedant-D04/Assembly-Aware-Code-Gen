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
        char prev_foot = 'L'; // Start with left foot
        char prev_dir = input[0];

        for (int i = 1; i < n; ++i) {
            if (input[i] == prev_dir) {
                continue; // Same direction, no change needed
            }

            // Check if we need to switch feet
            if (prev_foot == 'L') {
                if (input[i] == 1 || input[i] == 7 || input[i] == 3 || input[i] == 9) {
                    // Left foot cannot move to these positions
                    violations++;
                    prev_foot = 'R';
                } else {
                    prev_foot = 'R';
                }
            } else {
                if (input[i] == 3 || input[i] == 9 || input[i] == 1 || input[i] == 7) {
                    // Right foot cannot move to these positions
                    violations++;
                    prev_foot = 'L';
                } else {
                    prev_foot = 'L';
                }
            }

            prev_dir = input[i];
        }

        cout << violations << '\n';
    }

    return 0;
}
