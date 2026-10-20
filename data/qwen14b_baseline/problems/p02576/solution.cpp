#include <iostream>
using namespace std;

int main() {
    int N, X, T;
    cin >> N >> X >> T;
    
    // Calculate the number of batches needed
    int batches = (N + X - 1) / X; // Equivalent to ceil(N / X)
    
    // Calculate the total time needed
    int totalTime = batches * T;
    
    cout << totalTime << endl;
    
    return 0;
}
