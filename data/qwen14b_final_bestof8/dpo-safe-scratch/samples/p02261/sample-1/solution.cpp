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
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (bubbleCompare(cards[j], cards[j - 1])) {
                std::swap(cards[j], cards[j - 1]);
            }
        }
    }
}

void selectionSort(std::vector<Card>& cards) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < n; ++j) {
            if (selectionCompare(cards[j], cards[mini])) {
                mini = j;
            }
        }
        std::swap(cards[i], cards[mini]);
    }
}

bool isStable(const std::vector<Card>& original, const std::vector<Card>& sorted) {
    for (int i = 0; i < original.size(); ++i) {
        for (int j = i + 1; j < original.size(); ++j) {
            if (original[i].value == original[j].value) {
                auto it1 = std::find(sorted.begin(), sorted.end(), original[i]);
                auto it2 = std::find(sorted.begin(), sorted.end(), original[j]);
                if (std::distance(sorted.begin(), it1) > std::distance(sorted.begin(), it2)) {
                    return false;
                }
            }
        }
    }
    return true;
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    std::vector<Card> original_cards(N);

    for (int i = 0; i < N; ++i) {
        char suit;
        int value;
        std::cin >> suit >> value;
        cards[i] = Card(suit, value);
        original_cards[i] = Card(suit, value);
    }

    // Bubble Sort
    std::vector<Card> bubble_sorted_cards = cards;
    bubbleSort(bubble_sorted_cards);
    bool bubble_stable = isStable(original_cards, bubble_sorted_cards);

    // Print Bubble Sorted Cards
    for (int i = 0; i < N; ++i) {
        std::cout << bubble_sorted_cards[i].suit << bubble_sorted_cards[i].value;
        if (i < N - 1) {
            std::cout << " ";
        }
    }
    std::cout << "\n";

    // Print Bubble Sort Stability
    std::cout << (bubble_stable ? "Stable" : "Not stable") << "\n";

    // Selection Sort
    std::vector<Card> selection_sorted_cards = cards;
    selectionSort(selection_sorted_cards);
    bool selection_stable = isStable(original_cards, selection_sorted_cards);

    // Print Selection Sorted Cards
    for (int i = 0; i < N; ++i) {
        std::cout << selection_sorted_cards[i].suit << selection_sorted_cards[i].value;
        if (i < N - 1) {
            std::cout << " ";
        }
    }
    std::cout << "\n";

    // Print Selection Sort Stability
    std::cout << (selection_stable ? "Stable" : "Not stable") << "\n";

    return 0;
}
