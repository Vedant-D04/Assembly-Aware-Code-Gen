#include <iostream>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;
    
    string result(N, ' ');
    
    // Check for impossible cases
    if (s[0] == s[N-1] && s[0] != s[1]) {
        cout << -1 << endl;
        return 0;
    }
    
    // Assign the first animal
    result[0] = 'S';
    
    // Propagate the assignments based on the responses
    for (int i = 1; i < N; ++i) {
        if (s[i-1] == 'o') {
            if (result[i-1] == 'S') {
                result[i] = 'S';
            } else {
                result[i] = 'W';
            }
        } else {
            if (result[i-1] == 'S') {
                result[i] = 'W';
            } else {
                result[i] = 'S';
            }
        }
    }
    
    // Check consistency for the last animal
    if ((s[N-1] == 'o' && result[N-1] != result[0]) || (s[N-1] == 'x' && result[N-1] == result[0])) {
        cout << -1 << endl;
        return 0;
    }
    
    cout << result << endl;
    return 0;
}
