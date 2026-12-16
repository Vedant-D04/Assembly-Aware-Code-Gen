#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct Card {
    char suit;
    int value;
};

bool compareValue(const Card& a, const Card& b) {
    return a.value < b.value;
}

bool compareValueStable(const Card& a, const Card& b) {
    return a.value == b.value ? a.suit < b.suit : a.value < b.value;
}

void bubbleSort(std::vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (compareValue(cards[j], cards[j - 1])) {
                std::swap(cards[j], cards[j - 1]);
                if (!stable && cards[j].value == cards[j - 1].value) {
                    stable = false;
                }
            }
        }
    }
}

void selectionSort(std::vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < n; ++j) {
            if (compareValue(cards[j], cards[mini])) {
                mini = j;
            }
        }
        if (mini != i) {
            std::swap(cards[i], cards[mini]);
            if (!stable && cards[i].value == cards[mini].value) {
                stable = false;
            }
        }
    }
}

std::string getCardString(const Card& card) {
    return std::string(1, card.suit) + std::to_string(card.value);
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    
    for (int i = 0; i < N; ++i) {
        std::cin >> cards[i].suit >> cards[i].value;
    }
    
    std::vector<Card> bubbleCards = cards;
    std::vector<Card> selectionCards = cards;
    
    bool bubbleStable = true;
    bool selectionStable = true;
    
    bubbleSort(bubbleCards, bubbleStable);
    selectionSort(selectionCards, selectionStable);
    
    for (int i = 0; i < N; ++i) {
        std::cout << getCardString(bubbleCards[i]) << (i < N - 1 ? " " : "\n");
    }
    std::cout << (bubbleStable ? "Stable\n" : "Not stable\n");
    
    for (int i = 0; i < N; ++i) {
        std::cout << getCardString(selectionCards[i]) << (i < N - 1 ? " " : "\n");
    }
    std::cout << (selectionStable ? "Stable\n" : "Not stable\n");
    
    return 0;
}
