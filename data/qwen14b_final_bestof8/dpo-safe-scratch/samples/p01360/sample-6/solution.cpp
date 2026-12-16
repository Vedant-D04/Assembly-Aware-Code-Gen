#include <iostream>
#include <string>
using namespace std;

int main() {
    string input;
    while (cin >> input && input != "#") {
        int n = input.size();
        int violations = 0;
        char prevFoot = 'L'; // Start with left foot
        for (int i = 1; i < n; ++i) {
            if (input[i] == input[i-1]) {
                violations++;
                continue;
            }
            // Check if we need to switch feet
            if ((prevFoot == 'L' && (input[i] - input[i-1] == 2 || input[i] - input[i-1] == -6)) ||
                (prevFoot == 'R' && (input[i] - input[i-1] == -2 || input[i] - input[i-1] == 6))) {
                violations++;
            }
            // Switch foot
            prevFoot = (prevFoot == 'L') ? 'R' : 'L';
        }
        cout << violations << endl;
    }
    return 0;
}
