#include <iostream>
using namespace std;

int main() {
    int N, R;
    cin >> N >> R;
    
    if (N >= 10) {
        cout << R;
    } else {
        int penalty = 100 * (10 - N);
        cout << R + penalty;
    }
    
    return 0;
}
