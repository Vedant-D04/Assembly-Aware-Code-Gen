#include <iostream>
#include <vector>

using namespace std;

long long reverse(long long n) {
    long long reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + n % 10;
        n /= 10;
    }
    return reversed;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long D;
    cin >> D;

    long long limit = 1000000000LL;
    long long count = 0;

    for (long long i = 1; i <= limit - D; ++i) {
        if (reverse(i) == i + D) {
            ++count;
        }
    }

    cout << count << '\n';
    return 0;
}
