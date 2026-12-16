#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct Card {
    char suit;
    int value;

    Card(char s, int v) : suit(s), value(v) {}
};

bool bubbleCompare(const Card& a, const Card& b) {
    return a.value < b.value;
}

bool selectionCompare(const Card& a, const Card& b) {
    return a.value < b.value;
}

void bubbleSort(std::vector<Card>& cards) {
    bool swapped;
    for (size_t i = 0; i < cards.size() - 1; ++i) {
        swapped = false;
        for (size_t j = cards.size() - 1; j > i; --j) {
            if (bubbleCompare(cards[j], cards[j - 1])) {
                std::swap(cards[j], cards[j - 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(std::vector<Card>& cards) {
    for (size_t i = 0; i < cards.size() - 1; ++i) {
        size_t mini = i;
        for (size_t j = i + 1; j < cards.size(); ++j) {
            if (selectionCompare(cards[j], cards[mini])) {
                mini = j;
            }
        }
        if (mini != i) {
            std::swap(cards[i], cards[mini]);
        }
    }
}

std::string checkStability(const std::vector<Card>& original, const std::vector<Card>& sorted) {
    std::vector<int> pos(original.size());
    for (size_t i = 0; i < original.size(); ++i) {
        for (size_t j = 0; j < original.size(); ++j) {
            if (original[i].suit == sorted[j].suit && original[i].value == sorted[j].value) {
                pos[i] = j;
                break;
            }
        }
    }
    for (size_t i = 0; i < original.size() - 1; ++i) {
        if (original[i].value == original[i + 1].value && pos[i] > pos[i + 1]) {
            return "Not stable";
        }
    }
    return "Stable";
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    for (int i = 0; i < N; ++i) {
        char suit;
        int value;
        std::cin >> suit >> value;
        cards[i] = Card(suit, value);
    }

    std::vector<Card> bubbleCards = cards;
    bubbleSort(bubbleCards);
    std::string bubbleStability = checkStability(cards, bubbleCards);

    std::vector<Card> selectionCards = cards;
    selectionSort(selectionCards);
    std::string selectionStability = checkStability(cards, selectionCards);

    for (const auto& card : bubbleCards) {
        std::cout << card.suit << card.value << ' ';
    }
    std::cout << '\n' << bubbleStability << '\n';

    for (const auto& card : selectionCards) {
        std::cout << card.suit << card.value << ' ';
    }
    std::cout << '\n' << selectionStability << '\n';

    return 0;
}
