#include <iostream>
#include <cstring>

int main(){
    char a[1001], b[1001];
    std::cin.getline(a, sizeof(a));
    std::cin.getline(b, sizeof(b));
    
    int len_a = std::strlen(a);
    int len_b = std::strlen(b);
    
    if (len_a < len_b) return 0;
    
    for (int i = 0; i <= len_a - len_b; ++i){
        bool isMatch = true;
        for (int j = 0; j < len_b; ++j)
            if (a[i + j] != b[j]) {
                isMatch = false;
                break;
            }
        if (isMatch) std::cout << i << '\n';
    }
}
