#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

bool check(long long n, long long d) {
    string s = to_string(n);
    reverse(s.begin(), s.end());
    long long rev_n = stoll(s);
    return rev_n == n + d;
}

int main() {
    long long d;
    cin >> d;
    
    int count = 0;
    for (long long n = 1; n <= 1000000000 - d; ++n) {
        if (check(n, d)) {
            ++count;
        }
    }
    
    cout << count << endl;
    return 0;
}
