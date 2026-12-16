#include <iostream>
using namespace std;

int main() {
    int X, Y;
    cin >> X >> Y;
    int bus_discounted = Y / 2;
    int total_cost = X + bus_discounted;
    cout << total_cost << endl;
    return 0;
}
