#include <iostream>
#include <algorithm>

int main() {
    int N, A, B;
    std::cin >> N >> A >> B;

    // Calculate the fee for both plans
    int plan1_fee = A * N;
    int plan2_fee = B;

    // Find the minimum fee
    int min_fee = std::min(plan1_fee, plan2_fee);

    // Output the minimum fee
    std::cout << min_fee << std::endl;

    return 0;
}
