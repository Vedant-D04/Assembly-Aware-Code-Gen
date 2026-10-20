#include <iostream>
#include <vector>

int main() {
    int N, H, W;
    std::cin >> N >> H >> W;
    
    std::vector<int> x(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> x[i];
    }
    
    int open_area = 0;
    for (int i = 0; i < N; ++i) {
        int start = i * W;
        int end = start + W;
        
        if (i % 2 == 0) { // Odd index, slide to the east
            start += x[i];
            end += x[i];
        } else { // Even index, slide to the west
            start -= x[i];
            end -= x[i];
        }
        
        if (start < 0) start = 0;
        if (end > N * W) end = N * W;
        
        open_area += (end - start) * H;
    }
    
    std::cout << open_area << std::endl;
    return 0;
}
