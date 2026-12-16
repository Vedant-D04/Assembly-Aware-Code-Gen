#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct Card {
    char suit;
    int value;

    Card(char s, int v) : suit(s), value(v) {}
};

bool compareValue(const Card& a, const Card& b) {
    return a.value < b.value;
}

void bubbleSort(std::vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                std::swap(cards[j], cards[j - 1]);
                // Check stability
                if (cards[j].value == cards[j - 1].value) {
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
            if (cards[j].value < cards[mini].value) {
                mini = j;
            }
        }
        if (mini != i) {
            std::swap(cards[i], cards[mini]);
            // Check stability
            if (cards[i].value == cards[mini].value) {
                stable = false;
            }
        }
    }
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards;
    std::string input;
    for (int i = 0; i < N; ++i) {
        std::cin >> input;
        char suit = input[0];
        int value = input[1] - '0';
        cards.emplace_back(suit, value);
    }

    // Bubble Sort
    std::vector<Card> bubbleCards = cards;
    bool bubbleStable = true;
    bubbleSort(bubbleCards, bubbleStable);

    // Print Bubble Sort result
    for (int i = 0; i < N; ++i) {
        std::cout << bubbleCards[i].suit << bubbleCards[i].value;
        if (i < N - 1) std::cout << " ";
    }
    std::cout << std::endl;
    std::cout << (bubbleStable ? "Stable" : "Not stable") << std::endl;

    // Selection Sort
    std::vector<Card> selectionCards = cards;
    bool selectionStable = true;
    selectionSort(selectionCards, selectionStable);

    // Print Selection Sort result
    for (int i = 0; i < N; ++i) {
        std::cout << selectionCards[i].suit << selectionCards[i].value;
        if (i < N - 1) std::cout << " ";
    }
    std::cout << std::endl;
    std::cout << (selectionStable ? "Stable" : "Not stable") << std::endl;

    return 0;
}
