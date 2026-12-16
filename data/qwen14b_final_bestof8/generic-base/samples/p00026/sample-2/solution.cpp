#include <iostream>
#include <array>

int main() {
    std::array<std::array<int, 10>, 10> paper = {};
    int zero_count = 100;
    int max_density = 0;

    auto apply_ink = [&](int x, int y, int size) {
        for (int dx = -size; dx <= size; ++dx) {
            for (int dy = -size; dy <= size; ++dy) {
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 0 && nx < 10 && ny >= 0 && ny < 10) {
                    int &cell = paper[nx][ny];
                    if (cell == 0) --zero_count;
                    max_density = std::max(max_density, ++cell);
                }
            }
        }
    };

    std::string input;
    while (std::getline(std::cin, input)) {
        int x, y, s;
        sscanf(input.c_str(), "%d,%d,%d", &x, &y, &s);
        apply_ink(x, y, s);
    }

    std::cout << zero_count << '\n' << max_density << '\n';
    return 0;
}
