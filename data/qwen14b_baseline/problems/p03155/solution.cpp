#include <iostream>
using namespace std;

int main() {
    int N, H, W;
    cin >> N >> H >> W;
    
    // Calculate the number of ways to place the notice
    int ways = (N - H + 1) * (N - W + 1);
    
    cout << ways << endl;
    
    return 0;
}
