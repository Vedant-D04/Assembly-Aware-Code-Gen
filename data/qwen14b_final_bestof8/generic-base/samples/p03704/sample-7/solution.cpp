#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    long long D;
    cin >> D;
    long long res = 0;
    for (long long n = 1; n <= 1e9 - D; ++n) {
        string str_n = to_string(n);
        reverse(str_n.begin(), str_n.end());
        long long rev_n = stoll(str_n);
        if (rev_n == n + D) {
            ++res;
        }
    }
    cout << res;
    return 0;
}
