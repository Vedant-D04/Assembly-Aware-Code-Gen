#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;
    
    string result(N, ' ');
    
    // Try assigning the first animal as a sheep
    result[0] = 'S';
    
    for (int i = 1; i < N; ++i) {
        if (result[i-1] == 'S') {
            if (s[i-1] == 'o') {
                result[i] = 'S';
            } else {
                result[i] = 'W';
            }
        } else { // result[i-1] == 'W'
            if (s[i-1] == 'o') {
                result[i] = 'W';
            } else {
                result[i] = 'S';
            }
        }
    }
    
    // Check consistency for the last animal with the first animal
    if ((result[N-1] == 'S' && result[0] == 'S' && s[N-1] == 'x') ||
        (result[N-1] == 'S' && result[0] == 'W' && s[N-1] == 'o') ||
        (result[N-1] == 'W' && result[0] == 'S' && s[N-1] == 'o') ||
        (result[N-1] == 'W' && result[0] == 'W' && s[N-1] == 'x')) {
        cout << "-1" << endl;
        return 0;
    }
    
    cout << result << endl;
    return 0;
}
