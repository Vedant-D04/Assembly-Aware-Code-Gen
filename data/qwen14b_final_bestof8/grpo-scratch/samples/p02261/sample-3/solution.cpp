#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

void bubbleSort(vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                swap(cards[j], cards[j - 1]);
                stable = false; // If we perform a swap, it's not stable
            }
        }
    }
}

void selectionSort(vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < n; ++j) {
            if (cards[j].value < cards[mini].value) {
                mini = j;
            }
        }
        if (mini != i) {
            swap(cards[i], cards[mini]);
            stable = false; // If we perform a swap, it's not stable
        }
    }
}

bool isStable(const vector<Card>& sortedCards, const vector<Card>& originalCards) {
    int n = sortedCards.size();
    vector<int> pos(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (sortedCards[i].suit == originalCards[j].suit && sortedCards[i].value == originalCards[j].value) {
                pos[i] = j;
                break;
            }
        }
    }
    for (int i = 0; i < n - 1; ++i) {
        if (pos[i] > pos[i + 1] && sortedCards[i].value == sortedCards[i + 1].value) {
            return false;
        }
    }
    return true;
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

    bool bubbleStable = true;
    bubbleSort(cards, bubbleStable);
    bool bubbleIsStable = isStable(cards, originalCards);

    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value << (i < N - 1 ? " " : "\n");
    }
    cout << (bubbleIsStable ? "Stable\n" : "Not stable\n");

    bool selectionStable = true;
    cards = originalCards; // Reset cards to original state
    selectionSort(cards, selectionStable);
    bool selectionIsStable = isStable(cards, originalCards);

    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value << (i < N - 1 ? " " : "\n");
    }
    cout << (selectionIsStable ? "Stable\n" : "Not stable\n");

    return 0;
}
