#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    std::string S;
    std::cin >> S;
    
    int count = 0;
    for(int i = 0; i <= N - 3; ++i) {
        if(S.substr(i, 3) == "ABC") {
            ++count;
        }
    }
    
    std::cout << count << std::endl;
    return 0;
}
