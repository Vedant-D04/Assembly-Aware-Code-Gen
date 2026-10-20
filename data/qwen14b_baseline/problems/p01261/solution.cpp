#include <iostream>
#include <vector>
#include <algorithm>

std::string generateIdentification(int N, int M) {
    std::vector<int> bits(N, 0);
    M--; // Convert to zero-based index

    // Generate the M-th combination of N bits with M ones
    for (int i = 0; i < M; ++i) {
        int k = N - 1;
        while (bits[k] == 1) {
            --k;
        }
        bits[k] = 1;
        for (int j = k + 1; j < N; ++j) {
            bits[j] = 0;
        }
    }

    // Convert the bit vector to a string
    std::string result;
    for (int bit : bits) {
        result += ('0' + bit);
    }
    return result;
}

int main() {
    int N, M;
    while (std::cin >> N >> M) {
        if (N == 0 && M == 0) {
            break;
        }
        std::cout << generateIdentification(N, M) << std::endl;
    }
    return 0;
}
