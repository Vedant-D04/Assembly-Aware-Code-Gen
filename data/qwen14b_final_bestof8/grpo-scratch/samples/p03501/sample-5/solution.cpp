#include <iostream>
#include <algorithm>

int main() {
    int N, A, B;
    std::cin >> N >> A >> B;

    // Calculate the fee for Plan 1
    int fee_plan1 = A * N;

    // The fee for Plan 2 is constant
    int fee_plan2 = B;

    // Output the minimum of the two fees
    std::cout << std::min(fee_plan1, fee_plan2) << std::endl;

    return 0;
}
