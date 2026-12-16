#include <iostream>
#include <algorithm>

int main() {
    int N, A, B;
    std::cin >> N >> A >> B;
    std::cout << std::min(A * N, B) << std::endl;
    return 0;
}
