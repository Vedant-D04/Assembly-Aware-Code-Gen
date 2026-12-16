#include <iostream>
#include <string>

using namespace std;

int main() {
    long long D;
    cin >> D;

    int count = 0;
    for (long long N = 1; N <= 1000000000 - D; ++N) {
        long long original = N;
        long long reversed = 0;
        while (original > 0) {
            reversed = reversed * 10 + original % 10;
            original /= 10;
        }
        if (reversed == N + D) {
            ++count;
        }
    }

    cout << count << endl;
    return 0;
}
