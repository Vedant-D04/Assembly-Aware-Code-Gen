#include <iostream>
using namespace std;

int main() {
    int N, R;
    cin >> N >> R;
    
    if (N >= 10) {
        cout << R << endl;
    } else {
        int deduction = 100 * (10 - N);
        cout << R + deduction << endl;
    }
    
    return 0;
}
