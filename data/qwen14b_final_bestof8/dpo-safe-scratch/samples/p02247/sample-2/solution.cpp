#include <iostream>
#include <string>

using namespace std;

void naiveStringSearch(const string& text, const string& pattern) {
    int n = text.length();
    int m = pattern.length();

    for (int i = 0; i <= n - m; ++i) {
        int j;
        for (j = 0; j < m; ++j) {
            if (text[i + j] != pattern[j]) {
                break;
            }
        }
        if (j == m) { // pattern found at index i
            cout << i << endl;
        }
    }
}

int main() {
    string text, pattern;
    cin >> text >> pattern;
    naiveStringSearch(text, pattern);
    return 0;
}
