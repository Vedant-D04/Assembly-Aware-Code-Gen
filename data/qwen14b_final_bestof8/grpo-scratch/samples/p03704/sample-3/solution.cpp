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
    
    // We start from 1 because N must be a positive integer
    for (long long N = 1; ; ++N) {
        long long rev_N = reverse_number(N);
        
        if (rev_N < N + D) {
            // If the reversed number is less than N + D, we can stop the loop
            break;
        }
        
        if (rev_N == N + D) {
            ++count;
        }
    }
    
    cout << count << endl;
    return 0;
}
