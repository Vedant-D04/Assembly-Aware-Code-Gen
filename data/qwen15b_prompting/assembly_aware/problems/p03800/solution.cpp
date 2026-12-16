#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    vector<char> t(N);
    bool odd = true; // True if the number of sheep is odd

    for (int i = 0; i < N; ++i) {
        char answer = s[i];
        if (answer == 'o') {
            if (odd) {
                t[i] = 'S';
                odd = false;
            } else {
                t[i] = 'W';
                odd = true;
            }
        } else {
            if (odd) {
                t[i] = 'W';
                odd = false;
            } else {
                t[i] = 'S';
                odd = true;
            }
        }
    }

    if (odd) {
        cout << "-1" << endl;
    } else {
        for (char c : t) {
            cout << c;
        }
        cout << endl;
    }

    return 0;
}
