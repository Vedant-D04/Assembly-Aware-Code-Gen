#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

long long reverse_number(long long n) {
    string s = to_string(n);
    reverse(s.begin(), s.end());
    return stoll(s);
}

int main() {
    long long D;
    cin >> D;
    long long count = 0;
    
    // Since N + D must be a palindrome when reversed to equal N,
    // we can limit our search to numbers less than 10^9 - D.
    for (long long N = 1; N < 1000000000 - D; ++N) {
        if (reverse_number(N) == N + D) {
            ++count;
        }
    }
    
    cout << count << endl;
    return 0;
}
