#include <iostream>
#include <string>

using namespace std;

string solve(int N, const string& s) {
    string result(N, 'S'); // Initialize all as sheep

    for (int i = 0; i < N; ++i) {
        char left = result[(i + N - 1) % N];
        char right = result[(i + 1) % N];
        char answer = s[i];

        if ((left == right && answer == 'x') || (left != right && answer == 'o')) {
            result[i] = 'W'; // Change to wolf if current assignment is inconsistent
        }
    }

    // Verify the solution
    for (int i = 0; i < N; ++i) {
        char left = result[(i + N - 1) % N];
        char right = result[(i + 1) % N];
        char answer = s[i];

        if ((left == right && answer == 'x') || (left != right && answer == 'o')) {
            return "-1"; // No valid assignment
        }
    }

    return result;
}

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    cout << solve(N, s) << endl;

    return 0;
}
