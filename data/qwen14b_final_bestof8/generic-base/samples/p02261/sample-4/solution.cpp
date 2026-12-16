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

void bubbleSort(std::vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                std::swap(cards[j], cards[j - 1]);
                stable = false;
            } else if (cards[j].value == cards[j - 1].value && &cards[j] < &cards[j - 1]) {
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
            } else if (cards[j].value == cards[mini].value && &cards[j] < &cards[mini]) {
                stable = false;
            }
        }
        if (mini != i) {
            std::swap(cards[i], cards[mini]);
            stable = false;
        }
    }
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> cards[i].suit >> cards[i].value;
    }

    std::vector<Card> bubbleCards = cards;
    bool bubbleStable = true;
    bubbleSort(bubbleCards, bubbleStable);

    std::vector<Card> selectionCards = cards;
    bool selectionStable = true;
    selectionSort(selectionCards, selectionStable);

    for (int i = 0; i < N; ++i) {
        std::cout << bubbleCards[i].suit << bubbleCards[i].value;
        if (i < N - 1) std::cout << " ";
    }
    std::cout << "\n" << (bubbleStable ? "Stable" : "Not stable") << "\n";

    for (int i = 0; i < N; ++i) {
        std::cout << selectionCards[i].suit << selectionCards[i].value;
        if (i < N - 1) std::cout << " ";
    }
    std::cout << "\n" << (selectionStable ? "Stable" : "Not stable") << "\n";

    return 0;
}
