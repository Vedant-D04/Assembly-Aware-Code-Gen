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

bool compareByValueAndSuit(const Card& a, const Card& b) {
    return a.value == b.value ? a.suit < b.suit : a.value < b.value;
}

void bubbleSort(std::vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                std::swap(cards[j], cards[j - 1]);
                stable = false;
            }
        }
    }
}

void selectionSort(std::vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < n; ++j) {
            if (cards[j].value < cards[mini].value) {
                mini = j;
            }
        }
        if (mini != i) {
            std::swap(cards[i], cards[mini]);
            stable = false;
        }
    }
}

std::string printCards(const std::vector<Card>& cards) {
    std::string result;
    for (const auto& card : cards) {
        result += card.suit;
        result += std::to_string(card.value);
        result += ' ';
    }
    result.pop_back(); // Remove the last space
    return result;
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> cards[i].suit >> cards[i].value;
    }

    std::vector<Card> bubbleSortedCards = cards;
    bool bubbleStable = true;
    bubbleSort(bubbleSortedCards, bubbleStable);

    std::vector<Card> selectionSortedCards = cards;
    bool selectionStable = true;
    selectionSort(selectionSortedCards, selectionStable);

    std::cout << printCards(bubbleSortedCards) << '\n';
    std::cout << (bubbleStable ? "Stable" : "Not stable") << '\n';
    std::cout << printCards(selectionSortedCards) << '\n';
    std::cout << (selectionStable ? "Stable" : "Not stable") << '\n';

    return 0;
}
