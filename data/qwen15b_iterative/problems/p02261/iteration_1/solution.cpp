#include <iostream>
#include <vector>
#include <algorithm>

// Define a struct to represent a card
struct Card {
    char suit;
    int value;

    // Overload the less than operator to sort by value then by suit
    bool operator<(const Card& other) const {
        return value < other.value || (value == other.value && suit < other.suit);
    }
};

// Function to perform bubble sort
void bubbleSort(std::vector<Card>& cards) {
    for (int i = 0; i < cards.size() - 1; ++i) {
        for (int j = cards.size() - 1; j > i; --j) {
            if (cards[j] < cards[j - 1]) {
                std::swap(cards[j], cards[j - 1]);
            }
        }
    }
}

// Function to perform selection sort
void selectionSort(std::vector<Card>& cards) {
    for (int i = 0; i < cards.size() - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < cards.size(); ++j) {
            if (cards[j] < cards[minIndex]) {
                minIndex = j;
            }
        }
        std::swap(cards[i], cards[minIndex]);
    }
}

// Function to check the stability of the sorted list
std::string checkStability(const std::vector<Card>& sortedCards) {
    for (size_t i = 0; i < sortedCards.size() - 1; ++i) {
        if (sortedCards[i].value == sortedCards[i + 1].value) {
            if (sortedCards[i].suit != sortedCards[i + 1].suit) {
                return "Not stable";
            }
        }
    }
    return "Stable";
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);

    // Read the input cards
    for (int i = 0; i < N; ++i) {
        char suit;
        int value;
        std::cin >> suit >> value;
        cards[i] = {suit, value};
    }

    // Perform bubble sort
    bubbleSort(cards);
    std::cout << "Bubble Sort: ";
    for (const auto& card : cards) {
        std::cout << card.suit << card.value << " ";
    }
    std::cout << "\n";

    // Check the stability of the bubble sort result
    std::cout << checkStability(cards) << "\n";

    // Perform selection sort
    selectionSort(cards);
    std::cout << "Selection Sort: ";
    for (const auto& card : cards) {
        std::cout << card.suit << card.value << " ";
    }
    std::cout << "\n";

    // Check the stability of the selection sort result
    std::cout << checkStability(cards) << "\n";

    return 0;
}
