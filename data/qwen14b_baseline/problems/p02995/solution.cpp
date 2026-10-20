#include <iostream>
#include <cmath>

using namespace std;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long long lcm(long long a, long long b) {
    return (a / gcd(a, b)) * b;
}

long long countDivisible(long long start, long long end, long long divisor) {
    if (end < divisor) return 0;
    long long first = max(start, divisor);
    return (end / divisor) - ((first - 1) / divisor);
}

int main() {
    long long A, B, C, D;
    cin >> A >> B >> C >> D;

    long long totalNumbers = B - A + 1;

    long long divisibleByC = countDivisible(A, B, C);
    long long divisibleByD = countDivisible(A, B, D);
    long long divisibleByBoth = countDivisible(A, B, lcm(C, D));

    long long result = totalNumbers - divisibleByC - divisibleByD + divisibleByBoth;

    cout << result << endl;

    return 0;
}
