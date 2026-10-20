#include <iostream>
#include <vector>

int main() {
    int N;
    std::cin >> N;
    
    std::vector<int> distances(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> distances[i];
    }
    
    bool canJumpForward = true;
    bool canJumpBackward = true;
    
    // Check if we can jump forward from the first trampoline to the last
    for (int i = 0; i < N - 1; ++i) {
        if (distances[i] < 10 * (i + 1)) {
            canJumpForward = false;
            break;
        }
    }
    
    // Check if we can jump backward from the last trampoline to the first
    for (int i = N - 1; i > 0; --i) {
        if (distances[i] < 10 * (N - i)) {
            canJumpBackward = false;
            break;
        }
    }
    
    if (canJumpForward && canJumpBackward) {
        std::cout << "yes\n";
    } else {
        std::cout << "no\n";
    }
    
    return 0;
}
