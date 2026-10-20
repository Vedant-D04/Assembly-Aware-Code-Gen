#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int A, B, X;
    cin >> A >> B >> X;

    // Convert X to milliliters
    X = (X + 499) / 500; // Equivalent number of 500ml bottles needed

    int min_price = INT_MAX;

    // Iterate over possible numbers of 1-liter bottles
    for (int i = 0; i <= X; ++i) {
        int remaining = X - i;
        int price = i * A + remaining * B;
        min_price = min(min_price, price);
    }

    cout << min_price << endl;

    return 0;
}
