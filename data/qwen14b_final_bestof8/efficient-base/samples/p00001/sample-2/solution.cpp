#include <cstdio>
#include <algorithm>

int main() {
    int heights[10];
    for (int i = 0; i < 10; ++i) {
        scanf("%d", &heights[i]);
    }
    
    std::sort(heights, heights + 10, std::greater<int>());
    
    printf("%d\n%d\n%d\n", heights[0], heights[1], heights[2]);
    
    return 0;
}
