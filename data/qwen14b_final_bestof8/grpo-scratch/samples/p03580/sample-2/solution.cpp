#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    int count = 0;
    for(int i = 0; i <= N - 3; ++i) {
        if(s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            ++count;
            // Mark the used tokens
            s[i] = '0';
            s[i + 2] = '0';
        }
    }

    cout << count << endl;
    return 0;
}
