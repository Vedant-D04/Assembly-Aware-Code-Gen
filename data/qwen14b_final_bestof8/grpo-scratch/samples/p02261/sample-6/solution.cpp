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

bool isStable(const std::vector<Card>& original, const std::vector<Card>& sorted) {
    for (size_t i = 0; i < original.size(); ++i) {
        for (size_t j = i + 1; j < original.size(); ++j) {
            if (original[i].value == original[j].value && 
                std::find(sorted.begin(), sorted.end(), original[i]) > 
                std::find(sorted.begin(), sorted.end(), original[j])) {
                return false;
            }
        }
    }
    return true;
}

void bubbleSort(std::vector<Card>& cards) {
    for (size_t i = 0; i < cards.size() - 1; ++i) {
        for (size_t j = cards.size() - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                std::swap(cards[j], cards[j - 1]);
            }
        }
    }
}

void selectionSort(std::vector<Card>& cards) {
    for (size_t i = 0; i < cards.size() - 1; ++i) {
        size_t mini = i;
        for (size_t j = i + 1; j < cards.size(); ++j) {
            if (cards[j].value < cards[mini].value) {
                mini = j;
            }
        }
        std::swap(cards[i], cards[mini]);
    }
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    
    for (int i = 0; i < N; ++i) {
        std::cin >> cards[i].suit >> cards[i].value;
    }
    
    std::vector<Card> bubbleSortedCards = cards;
    bubbleSort(bubbleSortedCards);
    bool bubbleStable = isStable(cards, bubbleSortedCards);
    
    std::vector<Card> selectionSortedCards = cards;
    selectionSort(selectionSortedCards);
    bool selectionStable = isStable(cards, selectionSortedCards);
    
    for (const auto& card : bubbleSortedCards) {
        std::cout << card.suit << card.value << " ";
    }
    std::cout << "\n" << (bubbleStable ? "Stable" : "Not stable") << "\n";
    
    for (const auto& card : selectionSortedCards) {
        std::cout << card.suit << card.value << " ";
    }
    std::cout << "\n" << (selectionStable ? "Stable" : "Not stable") << "\n";
    
    return 0;
}
