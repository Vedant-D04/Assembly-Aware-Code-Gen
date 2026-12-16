#include <iostream>
#include <vector>

int main() {
    int N, Z, W;
    std::cin >> N >> Z >> W;

    std::vector<int> cards(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> cards[i];
    }

    // Sort the cards in ascending order
    std::sort(cards.begin(), cards.end());

    int x_score = 0, y_score = 0;
    bool x_turn = true;

    for (int i = 0; i < N; ++i) {
        if (x_turn) {
            // X's turn: Draw the smallest remaining card
            x_score += cards[0];
            cards.erase(cards.begin());
        } else {
            // Y's turn: Draw the largest remaining card
            y_score += cards.back();
            cards.pop_back();
        }
        x_turn = !x_turn;
    }

    std::cout << std::abs(x_score - y_score) << std::endl;

    return 0;
}
