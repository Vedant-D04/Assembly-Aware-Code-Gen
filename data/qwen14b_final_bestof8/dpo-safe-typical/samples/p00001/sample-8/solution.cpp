#include <iostream>

int main(void) {
    int top1 = 0, top2 = 0, top3 = 0;
    
    for (int i = 0; i < 10; ++i) {
        int height;
        std::cin >> height;
        
        if (height > top1) {
            top3 = top2;
            top2 = top1;
            top1 = height;
        } else if (height > top2) {
            top3 = top2;
            top2 = height;
        } else if (height > top3) {
            top3 = height;
        }
    }
    
    std::cout << top1 << '\n' << top2 << '\n' << top3 << '\n';
    return 0;
}
