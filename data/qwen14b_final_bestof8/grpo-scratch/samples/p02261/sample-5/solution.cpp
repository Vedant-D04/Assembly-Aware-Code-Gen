#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

bool compareByValue(const Card &a, const Card &b) {
    return a.value < b.value;
}

bool isStable(const vector<Card> &original, const vector<Card> &sorted) {
    for (size_t i = 0; i < original.size(); ++i) {
        for (size_t j = i + 1; j < original.size(); ++j) {
            if (original[i].value == original[j].value) {
                bool foundI = false, foundJ = false;
                for (size_t k = 0; k < sorted.size(); ++k) {
                    if (sorted[k] == original[i]) {
                        foundI = true;
                    }
                    if (sorted[k] == original[j]) {
                        foundJ = true;
                    }
                    if (foundI && foundJ) {
                        break;
                    }
                }
                if (!foundI || !foundJ || foundI > foundJ) {
                    return false;
                }
            }
        }
    }
    return true;
}

void bubbleSort(vector<Card> &cards) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                swap(cards[j], cards[j - 1]);
            }
        }
    }
}

void selectionSort(vector<Card> &cards) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < n; ++j) {
            if (cards[j].value < cards[mini].value) {
                mini = j;
            }
        }
        swap(cards[i], cards[mini]);
    }
}

int main() {
    int N;
    cin >> N;
    vector<Card> cards(N);
    vector<Card> originalCards(N);

    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
        originalCards[i] = cards[i];
    }

    bubbleSort(cards);
    bool bubbleStable = isStable(originalCards, cards);

    cout << cards[0].suit << cards[0].value;
    for (int i = 1; i < N; ++i) {
        cout << " " << cards[i].suit << cards[i].value;
    }
    cout << "\n" << (bubbleStable ? "Stable" : "Not stable") << "\n";

    cards = originalCards;
    selectionSort(cards);
    bool selectionStable = isStable(originalCards, cards);

    cout << cards[0].suit << cards[0].value;
    for (int i = 1; i < N; ++i) {
        cout << " " << cards[i].suit << cards[i].value;
    }
    cout << "\n" << (selectionStable ? "Stable" : "Not stable") << "\n";

    return 0;
}
