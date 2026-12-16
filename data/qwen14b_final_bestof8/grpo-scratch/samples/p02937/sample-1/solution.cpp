#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int len_s = s.size();
    int len_t = t.size();

    // Initialize the index for t
    int j = 0;

    // Iterate over each character in t
    for (int i = 0; i < len_t; ++i) {
        // Find the next occurrence of t[i] in s starting from the current position
        while (j < len_s && s[j] != t[i]) {
            ++j;
        }
        // If we have reached the end of s without finding the character, return -1
        if (j == len_s) {
            cout << -1 << endl;
            return 0;
        }
        // Move to the next character in s
        ++j;
    }

    // Calculate the minimum i
    int min_i = (j + len_t - 1) / len_s;
    cout << min_i * len_s << endl;

    return 0;
}
