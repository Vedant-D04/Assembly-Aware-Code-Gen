#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, A, B;
    std::cin >> N >> A >> B;

    std::vector<int> classes(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> classes[i];
    }

    // Sort the classes to process them in order
    std::sort(classes.begin(), classes.end());

    int count = 0;
    for (int i = 0; i < N; ++i) {
        if (classes[i] < A || classes[i] >= B) {
            ++count;
        }
    }

    std::cout << count << std::endl;
    return 0;
}
