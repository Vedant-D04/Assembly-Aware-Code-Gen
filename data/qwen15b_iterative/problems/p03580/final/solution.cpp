#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    vector<int> tokens(n);
    for (int i = 0; i < n; ++i) {
        tokens[i] = s[i] == '1';
    }

    int count = 0;
    for (int i = 0; i + 2 < n; ++i) {
        if (tokens[i] && tokens[i + 1] && !tokens[i + 2]) {
            count++;
        }
    }

    cout << count << endl;

    return 0;
}
