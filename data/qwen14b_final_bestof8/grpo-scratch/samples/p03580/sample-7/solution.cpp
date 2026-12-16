#include <iostream>
#include <string>

using namespace std;

int main() {
    int N;
    string s;
    cin >> N >> s;
    
    int count = 0;
    for(int i = 0; i < N - 2; ++i) {
        if(s[i] == '1' && s[i+1] == '0' && s[i+2] == '1') {
            ++count;
            // Perform the operation: remove tokens from X and Z, add token to Y
            s[i] = '0';
            s[i+2] = '0';
            s[i+1] = '1';
        }
    }
    
    cout << count << endl;
    return 0;
}
