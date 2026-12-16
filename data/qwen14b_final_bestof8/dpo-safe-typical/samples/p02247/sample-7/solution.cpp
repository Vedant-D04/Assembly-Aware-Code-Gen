#include <iostream>
#include <string_view>

int main(){
    std::string a, b;
    std::getline(std::cin, a);
    std::getline(std::cin, b);
    
    if (a.size() < b.size()) return 0;
    
    for (std::size_t i = 0; i <= a.size() - b.size(); ++i){
        if (a.substr(i, b.size()) == b) {
            std::cout << i << '\n';
        }
    }
}
