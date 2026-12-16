#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    int ans = 0;
    for(int i = 0; i < N - 2; ++i) {
        if(s[i] == '1' && s[i+1] == '0' && s[i+2] == '1') {
            s[i] = '0';
            s[i+2] = '0';
            s[i+1] = '1';
            ++ans;
        }
    }
    cout << ans << endl;
    return 0;
}
