#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    string result(N, ' ');

    for (int i = 0; i < N; ++i) {
        if (s[i] == 'o') {
            if (result[i] == ' ') {
                result[i] = 'S';
                result[(i + 1) % N] = (result[(i + 1) % N] == ' ' ? 'S' : result[(i + 1) % N]);
                result[(i - 1 + N) % N] = (result[(i - 1 + N) % N] == ' ' ? 'S' : result[(i - 1 + N) % N]);
            } else {
                if (result[(i + 1) % N] == ' ' && result[(i - 1 + N) % N] == ' ') {
                    result[(i + 1) % N] = result[i];
                    result[(i - 1 + N) % N] = result[i];
                } else if (result[(i + 1) % N] != ' ' && result[(i - 1 + N) % N] != ' ' &&
                           (result[(i + 1) % N] != result[i] || result[(i - 1 + N) % N] != result[i])) {
                    cout << "-1\n";
                    return 0;
                } else if (result[(i + 1) % N] == ' ') {
                    result[(i + 1) % N] = result[i];
                } else if (result[(i - 1 + N) % N] == ' ') {
                    result[(i - 1 + N) % N] = result[i];
                }
            }
        } else {
            if (result[i] == ' ') {
                result[i] = 'W';
                result[(i + 1) % N] = (result[(i + 1) % N] == ' ' ? 'W' : result[(i + 1) % N]);
                result[(i - 1 + N) % N] = (result[(i - 1 + N) % N] == ' ' ? 'W' : result[(i - 1 + N) % N]);
            } else {
                if (result[(i + 1) % N] == ' ' && result[(i - 1 + N) % N] == ' ') {
                    result[(i + 1) % N] = (result[i] == 'S' ? 'W' : 'S');
                    result[(i - 1 + N) % N] = (result[i] == 'S' ? 'W' : 'S');
                } else if (result[(i + 1) % N] != ' ' && result[(i - 1 + N) % N] != ' ' &&
                           (result[(i + 1) % N] == result[i] || result[(i - 1 + N) % N] == result[i])) {
                    cout << "-1\n";
                    return 0;
                } else if (result[(i + 1) % N] == ' ') {
                    result[(i + 1) % N] = (result[i] == 'S' ? 'W' : 'S');
                } else if (result[(i - 1 + N) % N] == ' ') {
                    result[(i - 1 + N) % N] = (result[i] == 'S' ? 'W' : 'S');
                }
            }
        }
    }

    for (char c : result) {
        if (c == ' ') {
            cout << "-1\n";
            return 0;
        }
    }

    cout << result << "\n";
    return 0;
}
