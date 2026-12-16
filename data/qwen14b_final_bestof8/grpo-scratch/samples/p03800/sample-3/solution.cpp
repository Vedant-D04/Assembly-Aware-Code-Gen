#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    vector<char> result(N);

    // Try assigning the first animal as a sheep
    result[0] = 'S';
    for (int i = 1; i < N; ++i) {
        if (s[i-1] == 'o') {
            result[i] = result[i-1];
        } else {
            result[i] = (result[i-1] == 'S') ? 'W' : 'S';
        }
    }

    // Check if the last animal's answer is consistent
    if ((s[N-1] == 'o' && result[0] != result[N-1]) || 
        (s[N-1] == 'x' && result[0] == result[N-1])) {
        // Try assigning the first animal as a wolf
        result[0] = 'W';
        for (int i = 1; i < N; ++i) {
            if (s[i-1] == 'o') {
                result[i] = result[i-1];
            } else {
                result[i] = (result[i-1] == 'S') ? 'W' : 'S';
            }
        }

        // Check again if the last animal's answer is consistent
        if ((s[N-1] == 'o' && result[0] != result[N-1]) || 
            (s[N-1] == 'x' && result[0] == result[N-1])) {
            cout << "-1" << endl;
        } else {
            for (char c : result) {
                cout << c;
            }
            cout << endl;
        }
    } else {
        for (char c : result) {
            cout << c;
        }
        cout << endl;
    }

    return 0;
}
