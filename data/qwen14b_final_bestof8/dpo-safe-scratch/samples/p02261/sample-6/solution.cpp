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
    if (a.value != b.value) {
        return a.value < b.value;
    }
    return a.suit < b.suit; // Ensure stability by comparing suits
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    
    for (int i = 0; i < N; ++i) {
        std::cin >> cards[i].suit >> cards[i].value;
    }

    // Bubble Sort
    std::vector<Card> bubbleCards = cards;
    for (int i = 0; i < N; ++i) {
        for (int j = N - 1; j > i; --j) {
            if (bubbleCards[j].value < bubbleCards[j - 1].value) {
                std::swap(bubbleCards[j], bubbleCards[j - 1]);
            }
        }
    }

    // Check stability for Bubble Sort
    bool bubbleStable = true;
    for (int i = 0; i < N - 1; ++i) {
        if (bubbleCards[i].value == bubbleCards[i + 1].value && 
            std::find(cards.begin(), cards.end(), bubbleCards[i]) > 
            std::find(cards.begin(), cards.end(), bubbleCards[i + 1])) {
            bubbleStable = false;
            break;
        }
    }

    // Selection Sort
    std::vector<Card> selectionCards = cards;
    for (int i = 0; i < N; ++i) {
        int mini = i;
        for (int j = i + 1; j < N; ++j) {
            if (selectionCards[j].value < selectionCards[mini].value) {
                mini = j;
            }
        }
        std::swap(selectionCards[i], selectionCards[mini]);
    }

    // Check stability for Selection Sort
    bool selectionStable = true;
    for (int i = 0; i < N - 1; ++i) {
        if (selectionCards[i].value == selectionCards[i + 1].value && 
            std::find(cards.begin(), cards.end(), selectionCards[i]) > 
            std::find(cards.begin(), cards.end(), selectionCards[i + 1])) {
            selectionStable = false;
            break;
        }
    }

    // Output Bubble Sort
    for (int i = 0; i < N; ++i) {
        std::cout << bubbleCards[i].suit << bubbleCards[i].value;
        if (i < N - 1) std::cout << " ";
    }
    std::cout << "\n" << (bubbleStable ? "Stable" : "Not stable") << "\n";

    // Output Selection Sort
    for (int i = 0; i < N; ++i) {
        std::cout << selectionCards[i].suit << selectionCards[i].value;
        if (i < N - 1) std::cout << " ";
    }
    std::cout << "\n" << (selectionStable ? "Stable" : "Not stable") << "\n";

    return 0;
}
