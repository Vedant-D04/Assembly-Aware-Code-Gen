#include <iostream>
using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;

    // Calculate the fee for both plans
    int fee_plan1 = A * N;
    int fee_plan2 = B;

    // Output the minimum fee
    cout << min(fee_plan1, fee_plan2) << endl;

    return 0;
}
