#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    
    int n = s.size();
    bool takahashi_turn = true;
    bool can_remove = false;
    
    for (int i = 1; i < n - 1; ++i) {
        if (s[i] != s[i - 1] && s[i] != s[i + 1]) {
            can_remove = true;
            break;
        }
    }
    
    if (!can_remove) {
        if (takahashi_turn) {
            std::cout << "Second" << std::endl;
        } else {
            std::cout << "First" << std::endl;
        }
    } else {
        if (takahashi_turn) {
            std::cout << "First" << std::endl;
        } else {
            std::cout << "Second" << std::endl;
        }
    }
    
    return 0;
}
