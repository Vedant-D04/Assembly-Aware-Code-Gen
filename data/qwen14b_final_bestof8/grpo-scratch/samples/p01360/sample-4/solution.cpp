#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string input;
    while (cin >> input && input != "#") {
        int n = input.size();
        vector<int> steps(n);
        for (int i = 0; i < n; ++i) {
            steps[i] = input[i] - '0';
        }

        int violations = 0;
        bool useLeftFoot = true; // Start with left foot

        for (int i = 1; i < n; ++i) {
            if (useLeftFoot) {
                // Check if the current step is valid for the left foot
                if (steps[i] == steps[i - 1] + 3 || steps[i] == steps[i - 1] - 3 ||
                    steps[i] == steps[i - 1] + 1 || steps[i] == steps[i - 1] - 1 ||
                    steps[i] == 5) {
                    useLeftFoot = !useLeftFoot; // Switch to right foot
                } else {
                    ++violations; // Violate the natural footstep style
                    useLeftFoot = !useLeftFoot; // Switch to right foot
                }
            } else {
                // Check if the current step is valid for the right foot
                if (steps[i] == steps[i - 1] + 3 || steps[i] == steps[i - 1] - 3 ||
                    steps[i] == steps[i - 1] + 1 || steps[i] == steps[i - 1] - 1 ||
                    steps[i] == 5) {
                    useLeftFoot = !useLeftFoot; // Switch to left foot
                } else {
                    ++violations; // Violate the natural footstep style
                    useLeftFoot = !useLeftFoot; // Switch to left foot
                }
            }
        }

        cout << violations << endl;
    }
    return 0;
}
