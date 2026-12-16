#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    while (cin >> s && s != "#") {
        int n = s.size();
        int violations = 0;
        char prev = '0'; // Start with an invalid character
        bool lastLeft = false; // Track if the last step was with the left foot

        for (int i = 0; i < n; ++i) {
            char dir = s[i];
            if (dir == prev) continue; // Skip consecutive same directions

            // Determine if the current direction is on the left or right side
            bool isLeft = (dir == '1' || dir == '2' || dir == '3' || dir == '4' || dir == '7');

            // Check if the same foot is used consecutively
            if (isLeft == lastLeft) {
                violations++;
            }

            // Update the last used foot
            lastLeft = isLeft;
            prev = dir;
        }

        cout << violations << '\n';
    }

    return 0;
}
