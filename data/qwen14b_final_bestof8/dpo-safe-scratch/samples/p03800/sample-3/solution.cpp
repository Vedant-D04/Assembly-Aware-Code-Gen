#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;
    
    vector<char> ans(N, 'S');
    bool possible = true;
    
    for(int i = 0; i < N; ++i) {
        char left = ans[i];
        char right = ans[(i + 1) % N];
        
        if(s[i] == 'o') {
            if(left != right) {
                possible = false;
                break;
            }
        } else {
            if(left == right) {
                // Change the right one to be different from the left one
                ans[(i + 1) % N] = (right == 'S') ? 'W' : 'S';
            }
        }
    }
    
    if(!possible) {
        cout << "-1" << endl;
    } else {
        for(char c : ans) {
            cout << c;
        }
        cout << endl;
    }
    
    return 0;
}
