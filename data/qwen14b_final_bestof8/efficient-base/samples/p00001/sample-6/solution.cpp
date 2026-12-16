#include <cstdio>
#include <algorithm>

int main() {
    int heights[10];
    for (int i = 0; i < 10; ++i) {
        std::scanf("%d", &heights[i]);
    }
    std::sort(heights, heights + 10, std::greater<int>());
    for (int i = 0; i < 3; ++i) {
        std::printf("%d\n", heights[i]);
    }
    return 0;
}
