#include <iostream>
using namespace std;

int main() {
    int X, A, B;
    cin >> X >> A >> B;
    
    // Buy one cake
    X -= A;
    
    // Buy as many donuts as possible
    int donuts = X / B;
    X -= donuts * B;
    
    // Output the remaining money
    cout << X << endl;
    
    return 0;
}
