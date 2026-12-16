#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct Card {
    char suit;
    int value;
};

bool compareByValue(const Card& a, const Card& b) {
    return a.value < b.value;
}

bool compareByValueAndOriginalIndex(const Card& a, const Card& b) {
    if (a.value == b.value) return a.index < b.index;
    return a.value < b.value;
}

std::string sortWithBubble(std::vector<Card>& cards) {
    std::vector<Card> sortedCards = cards;
    bool swapped;
    for (size_t i = 0; i < sortedCards.size(); ++i) {
        swapped = false;
        for (size_t j = sortedCards.size() - 1; j > i; --j) {
            if (sortedCards[j].value < sortedCards[j - 1].value) {
                std::swap(sortedCards[j], sortedCards[j - 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    std::string result;
    for (const auto& card : sortedCards) {
        result += card.suit + std::to_string(card.value) + ' ';
    }
    result.pop_back();
    return result;
}

std::string sortWithSelection(std::vector<Card>& cards) {
    std::vector<Card> sortedCards = cards;
    for (size_t i = 0; i < sortedCards.size(); ++i) {
        size_t minIndex = i;
        for (size_t j = i + 1; j < sortedCards.size(); ++j) {
            if (sortedCards[j].value < sortedCards[minIndex].value) {
                minIndex = j;
            }
        }
        std::swap(sortedCards[i], sortedCards[minIndex]);
    }
    std::string result;
    for (const auto& card : sortedCards) {
        result += card.suit + std::to_string(card.value) + ' ';
    }
    result.pop_back();
    return result;
}

std::string checkStability(const std::vector<Card>& original, const std::vector<Card>& sorted) {
    for (size_t i = 0; i < sorted.size(); ++i) {
        for (size_t j = i + 1; j < sorted.size(); ++j) {
            if (sorted[i].value == sorted[j].value) {
                auto it = std::find(original.begin(), original.end(), sorted[i]);
                if (it != original.end()) {
                    auto nextIt = std::find(it + 1, original.end(), sorted[j]);
                    if (nextIt != original.end() && std::distance(original.begin(), it) > std::distance(original.begin(), nextIt)) {
                        return "Not stable";
                    }
                }
            }
        }
    }
    return "Stable";
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> cards[i].suit >> cards[i].value;
        cards[i].index = i;
    }

    auto bubbleSorted = sortWithBubble(cards);
    auto selectionSorted = sortWithSelection(cards);

    std::cout << bubbleSorted << '\n';
    std::cout << checkStability(cards, bubbleSorted) << '\n';
    std::cout << selectionSorted << '\n';
    std::cout << checkStability(cards, selectionSorted) << '\n';

    return 0;
}
