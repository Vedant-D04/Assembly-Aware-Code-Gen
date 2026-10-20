#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    std::vector<int> a(4), b(4);
    while (std::cin >> a[0] >> a[1] >> a[2] >> a[3]) {
        std::cin >> b[0] >> b[1] >> b[2] >> b[3];
        
        int hit = 0, blow = 0;
        
        // Count hits
        for (int i = 0; i < 4; ++i) {
            if (a[i] == b[i]) {
                ++hit;
            }
        }
        
        // Count blows
        std::unordered_map<int, int> countA, countB;
        for (int i = 0; i < 4; ++i) {
            if (a[i] != b[i]) {
                ++countA[a[i]];
                ++countB[b[i]];
            }
        }
        
        for (const auto& [num, cnt] : countA) {
            if (countB.count(num)) {
                blow += std::min(cnt, countB[num]);
            }
        }
        
        std::cout << hit << " " << blow << std::endl;
    }
    
    return 0;
}
