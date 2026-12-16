#include <iostream>
#include <string>
#include <string_view>

int main() {
    std::string t, p;
    std::cin >> t >> p;
    size_t t_size = t.size();
    size_t p_size = p.size();

    if (t_size < p_size) return 0;

    for (size_t i = 0; i <= t_size - p_size; ++i) {
        bool isMatch = true;
        size_t j = 0;
        while (j < p_size && t[i + j] == p[j]) ++j;
        if (j == p_size) std::cout << i << '\n';
    }
}
