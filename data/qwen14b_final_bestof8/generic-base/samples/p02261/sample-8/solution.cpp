#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct Card {
    char suit;
    int value;
};

bool compare(const Card& a, const Card& b) {
    return a.value < b.value;
}

std::string sortAndCheckStability(std::vector<Card>& cards, bool bubbleSort) {
    std::vector<Card> original = cards;
    if (bubbleSort) {
        for (size_t i = 0; i < cards.size() - 1; ++i) {
            for (size_t j = cards.size() - 1; j > i; --j) {
                if (cards[j].value < cards[j - 1].value) {
                    std::swap(cards[j], cards[j - 1]);
                }
            }
        }
    } else {
        for (size_t i = 0; i < cards.size(); ++i) {
            size_t mini = i;
            for (size_t j = i + 1; j < cards.size(); ++j) {
                if (cards[j].value < cards[mini].value) {
                    mini = j;
                }
            }
            std::swap(cards[i], cards[mini]);
        }
    }

    bool stable = true;
    for (size_t i = 0; i < cards.size(); ++i) {
        if (cards[i].value == cards[i + 1].value && original.find(cards[i]) != original.find(cards[i + 1])) {
            stable = false;
            break;
        }
    }

    std::string result;
    for (const auto& card : cards) {
        result += card.suit;
        result += std::to_string(card.value);
        result += ' ';
    }
    result.pop_back();

    return stable ? "Stable" : "Not stable";
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    for (auto& card : cards) {
        std::cin >> card.suit >> card.value;
    }

    std::string bubbleSorted = sortAndCheckStability(cards, true);
    std::cout << bubbleSorted.first << '\n';
    std::cout << bubbleSorted.second << '\n';

    std::string selectionSorted = sortAndCheckStability(cards, false);
    std::cout << selectionSorted.first << '\n';
    std::cout << selectionSorted.second << '\n';

    return 0;
}
