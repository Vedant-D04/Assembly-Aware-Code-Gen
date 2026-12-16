#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, Z, W;
    std::cin >> N >> Z >> W;

    std::vector<int> cards(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> cards[i];
    }

    // Sort the cards in descending order
    std::sort(cards.rbegin(), cards.rend());

    int x_score = 0, y_score = 0;
    bool x_turn = true;

    while (!cards.empty()) {
        if (x_turn) {
            // X's turn: Draw the largest card
            x_score += cards.front();
            cards.erase(cards.begin());
        } else {
            // Y's turn: Draw the smallest card
            y_score += cards.back();
            cards.pop_back();
        }
        x_turn = !x_turn;
    }

    std::cout << std::abs(x_score - y_score) << std::endl;

    return 0;
}
