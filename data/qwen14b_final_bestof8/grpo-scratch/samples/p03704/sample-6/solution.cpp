#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

// Function to reverse the digits of a number
long long rev(long long n) {
    string s = to_string(n);
    reverse(s.begin(), s.end());
    return stoll(s);
}

int main() {
    long long D;
    cin >> D;
    
    long long count = 0;
    
    // Iterate over possible values of N
    for (long long N = 1; N <= 1e18 - D; ++N) {
        if (rev(N) == N + D) {
            ++count;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
