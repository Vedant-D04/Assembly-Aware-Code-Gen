#include <iostream>
using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;
    
    int plan1_fee = A * N;
    int plan2_fee = B;
    
    cout << min(plan1_fee, plan2_fee) << endl;
    
    return 0;
}
