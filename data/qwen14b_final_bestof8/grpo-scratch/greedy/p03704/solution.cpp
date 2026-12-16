#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

long long rev(long long n) {
    string s = to_string(n);
    reverse(s.begin(), s.end());
    return stoll(s);
}

int main() {
    long long D;
    cin >> D;
    
    long long count = 0;
    for (long long N = 1; N <= 1e9 - D; ++N) {
        if (rev(N) == N + D) {
            ++count;
        }
    }
    
    cout << count << endl;
    return 0;
}
