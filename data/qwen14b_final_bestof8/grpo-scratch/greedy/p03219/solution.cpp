#include <iostream>
using namespace std;

int main() {
    int X, Y;
    cin >> X >> Y;
    
    // Calculate the total cost with the discount
    int total_cost = X + (Y / 2);
    
    cout << total_cost << endl;
    
    return 0;
}
