#include <iostream>
#include <string>
#include <algorithm>

bool is_acgt(char c) {
    return c == 'A' || c == 'C' || c == 'G' || c == 'T';
}

int main() {
    std::string S;
    std::cin >> S;
    
    int max_length = 0;
    for (size_t i = 0; i < S.length(); ++i) {
        if (is_acgt(S[i])) {
            int current_length = 0;
            for (size_t j = i; j < S.length(); ++j) {
                if (is_acgt(S[j])) {
                    current_length++;
                    max_length = std::max(max_length, current_length);
                } else {
                    break;
                }
            }
        }
    }
    
    std::cout << max_length << std::endl;
    return 0;
}
