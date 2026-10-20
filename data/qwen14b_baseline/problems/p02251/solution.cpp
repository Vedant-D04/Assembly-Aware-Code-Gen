#include <iostream>
using namespace std;

int main() {
    long long n;
    cin >> n;

    // Use the largest coin first to minimize the number of coins
    long long count = n / 25;
    n %= 25;

    count += n / 10;
    n %= 10;

    count += n / 5;
    n %= 5;

    count += n; // The remaining n will be covered by 1 cent coins

    cout << count << endl;

    return 0;
}
