#include <iostream>
#include <vector>

int main() {
    std::vector<int> ds;
    int d;
    while (std::cin >> d) {
        ds.push_back(d);
    }

    for (auto d : ds) {
        long long s = 0;
        for (int i = d; i <= 600 - d; i += d) {
            s += static_cast<long long>(i * i) * d;
        }
        std::cout << s << std::endl;
    }

    return 0;
}
