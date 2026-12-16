#include <iostream>
using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;

    // Calculate the cost for both plans
    int cost_plan1 = A * N;
    int cost_plan2 = B;

    // Output the minimum of the two costs
    cout << min(cost_plan1, cost_plan2) << endl;

    return 0;
}
