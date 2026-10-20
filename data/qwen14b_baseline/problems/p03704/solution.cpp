#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

long long reverseNumber(long long num) {
    string str = to_string(num);
    reverse(str.begin(), str.end());
    return stoll(str);
}

int countNumbersWithReverseDifference(long long D) {
    int count = 0;
    for (long long N = 1; N <= 1000000000 - D; ++N) {
        if (reverseNumber(N) == N + D) {
            ++count;
        }
    }
    return count;
}

int main() {
    long long D;
    cin >> D;
    cout << countNumbersWithReverseDifference(D) << endl;
    return 0;
}
