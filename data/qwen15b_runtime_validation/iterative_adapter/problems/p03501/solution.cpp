#include <iostream>
using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;
    
    // Calculate the minimum fee using Plan 1
    int plan1Fee = N * A;
    
    // Calculate the minimum fee using Plan 2
    int plan2Fee = B;
    
    // Determine the minimum fee between the two plans
    int minFee = plan1Fee < plan2Fee ? plan1Fee : plan2Fee;
    
    // Print the minimum fee
    cout << minFee << endl;
    
    return 0;
}
