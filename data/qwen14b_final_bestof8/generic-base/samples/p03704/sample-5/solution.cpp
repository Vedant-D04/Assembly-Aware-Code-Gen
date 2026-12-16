#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    long long D;
    cin >> D;

    int count = 0;
    for (long long i = 1; i <= 1e9 - D; ++i) {
        string s = to_string(i);
        reverse(s.begin(), s.end());
        long long rev = stoll(s);
        if (rev == i + D) {
            ++count;
        }
    }

    cout << count << endl;
    return 0;
}
