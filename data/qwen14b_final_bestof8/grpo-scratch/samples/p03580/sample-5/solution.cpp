#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    int count = 0;
    for (int i = 0; i + 2 < N; ++i) {
        if (s[i] == '1' && s[i+1] == '0' && s[i+2] == '1') {
            s[i] = '0';
            s[i+2] = '0';
            s[i+1] = '1';
            ++count;
        }
    }

    cout << count << endl;
    return 0;
}
