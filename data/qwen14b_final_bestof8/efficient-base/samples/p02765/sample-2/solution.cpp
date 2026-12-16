#include <iostream>
using namespace std;

int main() {
    int N, R;
    cin >> N >> R;
    
    if (N >= 10) {
        cout << R << '\n';
    } else {
        cout << R + 100 * (10 - N) << '\n';
    }
    
    return 0;
}
