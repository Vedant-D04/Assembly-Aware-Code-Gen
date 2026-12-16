#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

bool compare(const Card &a, const Card &b) {
    return a.value < b.value;
}

void bubbleSort(vector<Card> &cards, bool &isStable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                swap(cards[j], cards[j - 1]);
                isStable = false;
            } else if (cards[j].value == cards[j - 1].value && cards[j].suit < cards[j - 1].suit) {
                swap(cards[j], cards[j - 1]);
                isStable = false;
            }
        }
    }
}

void selectionSort(vector<Card> &cards, bool &isStable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < n; ++j) {
            if (cards[j].value < cards[mini].value) {
                mini = j;
            } else if (cards[j].value == cards[mini].value && cards[j].suit < cards[mini].suit) {
                mini = j;
            }
        }
        if (mini != i) {
            swap(cards[i], cards[mini]);
            isStable = false;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<Card> cards(N);
    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
    }

    vector<Card> bubbleCards = cards;
    vector<Card> selectionCards = cards;

    bool bubbleStable = true;
    bool selectionStable = true;

    bubbleSort(bubbleCards, bubbleStable);
    selectionSort(selectionCards, selectionStable);

    for (int i = 0; i < N; ++i) {
        cout << bubbleCards[i].suit << bubbleCards[i].value << (i < N - 1 ? " " : "\n");
    }
    cout << (bubbleStable ? "Stable\n" : "Not stable\n");

    for (int i = 0; i < N; ++i) {
        cout << selectionCards[i].suit << selectionCards[i].value << (i < N - 1 ? " " : "\n");
    }
    cout << (selectionStable ? "Stable\n" : "Not stable\n");

    return 0;
}
