#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int n = s.size();
    int m = t.size();

    // If t is longer than s repeated 100 times, it's impossible
    if (m > 100 * n) {
        cout << -1 << endl;
        return 0;
    }

    // Try to find the minimum i
    for (int i = 1; i <= 100; ++i) {
        string concatenated = "";
        for (int j = 0; j < i; ++j) {
            concatenated += s;
        }

        // Check if t is a subsequence of concatenated
        int j = 0;
        for (char c : concatenated) {
            if (c == t[j]) {
                ++j;
            }
            if (j == m) {
                cout << i * n << endl;
                return 0;
            }
        }
    }

    // If we reach here, t is not a subsequence of any prefix of s repeated up to 100 times
    cout << -1 << endl;
    return 0;
}
