#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, C, K;
    std::cin >> N >> C >> K;
    
    std::vector<int> T(N);
    for(int &t : T) std::cin >> t;
    
    std::sort(T.begin(), T.end());
    
    double buses = 0;
    for(int i = 0; i < N;) {
        int start = i;
        while(i < N && T[i] <= T[start] + K)
            ++i;
        buses += (double)(i - start) / C;
    }
    
    std::cout << static_cast<int>(std::ceil(buses)) << std::endl;
    
    return 0;
}
