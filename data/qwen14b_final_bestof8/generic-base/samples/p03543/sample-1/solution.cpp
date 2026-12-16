#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    
    int d1 = N / 1000;
    int d2 = (N / 100) % 10;
    int d3 = (N / 10) % 10;
    int d4 = N % 10;
    
    if ((d1 == d2 && d2 == d3) || (d2 == d3 && d3 == d4) || (d1 == d2 && d2 == d3 && d3 == d4)) {
        cout << "Yes";
    } else {
        cout << "No";
    }
    
    return 0;
}
