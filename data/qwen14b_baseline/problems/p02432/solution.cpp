#include <iostream>
#include <vector>
#include <deque>

int main() {
    int q;
    std::cin >> q;

    std::deque<int> A;

    while (q--) {
        int operation;
        std::cin >> operation;

        if (operation == 0) {
            int d, x;
            std::cin >> d >> x;
            if (d == 0) {
                A.push_front(x);
            } else {
                A.push_back(x);
            }
        } else if (operation == 1) {
            int p;
            std::cin >> p;
            std::cout << A[p] << std::endl;
        } else if (operation == 2) {
            int d;
            std::cin >> d;
            if (d == 0) {
                A.pop_front();
            } else {
                A.pop_back();
            }
        }
    }

    return 0;
}
