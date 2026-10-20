#include <iostream>
using namespace std;

int main() {
    int A, B, C, D;
    cin >> A >> B >> C >> D;

    // Calculate the minimum fare for trains
    int min_train_fare = min(A, B);

    // Calculate the minimum fare for buses
    int min_bus_fare = min(C, D);

    // Calculate the total minimum fare
    int total_min_fare = min_train_fare + min_bus_fare;

    // Output the result
    cout << total_min_fare << endl;

    return 0;
}
