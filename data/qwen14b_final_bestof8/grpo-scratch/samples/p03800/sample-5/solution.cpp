#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    string t(N, ' ');
    
    // Try to assign 'S' to the first animal
    t[0] = 'S';
    bool possible = true;
    
    for (int i = 1; i < N; ++i) {
        if (s[i - 1] == 'o') {
            // Both neighbors should be the same
            if (t[i - 1] == 'S') {
                t[i] = 'S';
            } else {
                t[i] = 'W';
            }
        } else {
            // Neighbors should be different
            if (t[i - 1] == 'S') {
                t[i] = 'W';
            } else {
                t[i] = 'S';
            }
        }
        
        // Check consistency with the next animal
        if (i < N - 1) {
            if (s[i] == 'o') {
                if (t[i] != t[i + 1]) {
                    possible = false;
                    break;
                }
            } else {
                if (t[i] == t[i + 1]) {
                    possible = false;
                    break;
                }
            }
        }
    }
    
    // Check the last and first animal for circular consistency
    if (possible) {
        if (s[N - 1] == 'o') {
            if (t[N - 1] != t[0]) {
                possible = false;
            }
        } else {
            if (t[N - 1] == t[0]) {
                possible = false;
            }
        }
    }
    
    if (possible) {
        cout << t << endl;
    } else {
        cout << "-1" << endl;
    }

    return 0;
}
