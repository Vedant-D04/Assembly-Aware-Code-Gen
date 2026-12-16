#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    string result(N, ' ');

    // Check if the first and last animals have conflicting answers
    if ((s[0] == 'o' && s[N-1] == 'o') || (s[0] == 'x' && s[N-1] == 'x')) {
        cout << "-1\n";
        return 0;
    }

    // Assign species based on the first animal's answer
    if (s[0] == 'o') {
        result[0] = 'S';
        result[N-1] = 'S';
    } else {
        result[0] = 'W';
        result[N-1] = 'W';
    }

    // Propagate the assignment
    for (int i = 1; i < N-1; ++i) {
        if (s[i] == 'o') {
            if (result[i-1] == 'S')
                result[i] = 'S';
            else
                result[i] = 'W';
        } else {
            if (result[i-1] == 'S')
                result[i] = 'W';
            else
                result[i] = 'S';
        }
    }

    // Verify the assignment
    for (int i = 0; i < N; ++i) {
        char left = result[(i-1+N)%N];
        char right = result[(i+1)%N];
        char current = result[i];
        if ((current == 'S' && left == right) || (current == 'W' && left != right)) {
            continue;
        } else {
            cout << "-1\n";
            return 0;
        }
    }

    cout << result << "\n";
    return 0;
}
