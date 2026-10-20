#include <iostream>
using namespace std;

int main() {
    long long X, t;
    cin >> X >> t;
    
    long long remaining_sand = X - t;
    if (remaining_sand < 0) {
        remaining_sand = 0;
    }
    
    cout << remaining_sand << endl;
    
    return 0;
}
