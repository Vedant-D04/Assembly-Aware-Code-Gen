#include <iostream>
using namespace std;

int main() {
    int X, Y;
    cin >> X >> Y;
    
    // Calculate the discounted bus fare
    int discounted_bus_fare = Y / 2;
    
    // Calculate the total cost
    int total_cost = X + discounted_bus_fare;
    
    // Output the total cost
    cout << total_cost << endl;
    
    return 0;
}
