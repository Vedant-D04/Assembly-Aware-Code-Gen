#include <iostream>
using namespace std;

int main() {
    int R, G;
    cin >> R >> G;
    
    // Calculate the required performance
    int required_performance = 2 * G - R;
    
    cout << required_performance << endl;
    
    return 0;
}
