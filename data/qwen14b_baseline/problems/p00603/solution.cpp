#include <iostream>
#include <vector>

std::vector<int> riffleShuffle(const std::vector<int>& deck, int c) {
    int n = deck.size();
    std::vector<int> deckA(deck.begin(), deck.begin() + (n + 1) / 2);
    std::vector<int> deckB(deck.begin() + (n + 1) / 2, deck.end());
    std::vector<int> deckC;

    while (!deckA.empty() || !deckB.empty()) {
        int takeA = std::min(c, static_cast<int>(deckA.size()));
        int takeB = std::min(c, static_cast<int>(deckB.size()));

        for (int i = 0; i < takeA; ++i) {
            deckC.push_back(deckA.back());
            deckA.pop_back();
        }

        for (int i = 0; i < takeB; ++i) {
            deckC.push_back(deckB.back());
            deckB.pop_back();
        }
    }

    return deckC;
}

int main() {
    int n, r;
    while (std::cin >> n >> r) {
        std::vector<int> deck(n);
        for (int i = 0; i < n; ++i) {
            deck[i] = i;
        }

        for (int i = 0; i < r; ++i) {
            int c;
            std::cin >> c;
            deck = riffleShuffle(deck, c);
        }

        std::cout << deck.back() << std::endl;
    }

    return 0;
}
