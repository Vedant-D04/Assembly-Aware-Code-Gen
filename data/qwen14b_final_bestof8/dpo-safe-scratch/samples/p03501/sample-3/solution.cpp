#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;
    
    int fee_plan1 = A * N;
    int fee_plan2 = B;
    
    cout << min(fee_plan1, fee_plan2) << endl;
    
    return 0;
}
