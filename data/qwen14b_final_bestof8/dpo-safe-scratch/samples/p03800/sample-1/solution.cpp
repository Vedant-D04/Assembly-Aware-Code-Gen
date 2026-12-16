#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;
    
    string result(N, ' ');
    
    // Check for consistency
    bool consistent = true;
    for(int i = 0; i < N && consistent; ++i) {
        char left = (i == 0 ? s[N-1] : s[i-1]);
        char right = (i == N-1 ? s[0] : s[i+1]);
        
        if(left == 'o' && right == 'o') {
            if(s[i] != 'o') consistent = false;
        }
        else if(left == 'o' && right == 'x') {
            if(s[i] != 'x') consistent = false;
        }
        else if(left == 'x' && right == 'o') {
            if(s[i] != 'x') consistent = false;
        }
        else { // left == 'x' && right == 'x'
            if(s[i] != 'o') consistent = false;
        }
    }
    
    if(!consistent) {
        cout << "-1" << endl;
        return 0;
    }
    
    // Assign species
    result[0] = 'S'; // Assume the first animal is a sheep
    for(int i = 0; i < N; ++i) {
        if(s[i] == 'o') {
            result[i] = result[(i+N-1)%N];
            result[(i+1)%N] = result[i];
        }
        else { // s[i] == 'x'
            result[i] = (result[(i+N-1)%N] == 'S' ? 'W' : 'S');
            result[(i+1)%N] = (result[i] == 'S' ? 'W' : 'S');
        }
    }
    
    cout << result << endl;
    return 0;
}
