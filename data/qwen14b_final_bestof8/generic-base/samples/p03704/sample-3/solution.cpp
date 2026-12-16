#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

bool check(long long n, long long d) {
    string s = to_string(n);
    string rev_s = s;
    reverse(rev_s.begin(), rev_s.end());
    long long rev_n = stoll(rev_s);
    return rev_n == n + d;
}

int main() {
    long long D;
    cin >> D;
    long long limit = 1e18; // Arbitrary large limit to search for solutions
    int count = 0;
    for (long long n = 1; n < limit; ++n) {
        if (check(n, D)) {
            ++count;
        }
    }
    cout << count << endl;
    return 0;
}
