#include <iostream>
int main(){
    int N, R;
    std::cin >> N >> R;
    if(N >= 10) std::cout << R;
    else std::cout << R + 100 * (10 - N);
}
