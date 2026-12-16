#include <iostream>
#include <vector>
#include <string>

struct Card {
    char suit;
    char value;
};

bool compare(const Card& a, const Card& b) {
    return a.value < b.value;
}

void bubbleSort(std::vector<Card>& cards, std::vector<bool>& stable) {
    int n = cards.size();
    for (int i = 0; i < n; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (compare(cards[j], cards[j - 1])) {
                std::swap(cards[j], cards[j - 1]);
                stable[j] = false;
            }
        }
    }
}

void selectionSort(std::vector<Card>& cards, std::vector<bool>& stable) {
    int n = cards.size();
    for (int i = 0; i < n; ++i) {
        int mini = i;
        for (int j = i + 1; j < n; ++j) {
            if (compare(cards[j], cards[mini])) {
                mini = j;
            }
        }
        if (mini != i) {
            std::swap(cards[i], cards[mini]);
            stable[i] = false;
        }
    }
}

int main() {
    int N;
    std::cin >> N;
    std::vector<Card> cards(N);
    std::vector<bool> stable(N, true);

    for (int i = 0; i < N; ++i) {
        std::cin >> cards[i].suit >> cards[i].value;
    }

    std::vector<Card> bubbleCards = cards;
    bubbleSort(bubbleCards, stable);

    std::vector<Card> selectionCards = cards;
    selectionSort(selectionCards, stable);

    for (int i = 0; i < N; ++i) {
        std::cout << bubbleCards[i].suit << bubbleCards[i].value;
        if (i < N - 1) std::cout << " ";
    }
    std::cout << "\n";

    std::cout << (stable[0] && std::all_of(stable.begin(), stable.end(), [](bool x) { return x; }) ? "Stable" : "Not stable") << "\n";

    for (int i = 0; i < N; ++i) {
        std::cout << selectionCards[i].suit << selectionCards[i].value;
        if (i < N - 1) std::cout << " ";
    }
    std::cout << "\n";

    std::cout << (stable[0] && std::all_of(stable.begin(), stable.end(), [](bool x) { return x; }) ? "Stable" : "Not stable") << "\n";

    return 0;
}
