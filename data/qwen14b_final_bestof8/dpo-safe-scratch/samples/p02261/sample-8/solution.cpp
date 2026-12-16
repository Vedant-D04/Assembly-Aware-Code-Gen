#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

bool compareCards(const Card& a, const Card& b) {
    return a.value < b.value;
}

void bubbleSort(vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                swap(cards[j], cards[j - 1]);
                stable = false;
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
            stable = false;
        }
    }
}

void printCards(const vector<Card>& cards) {
    for (const auto& card : cards) {
        cout << card.suit << card.value << " ";
    }
    cout << endl;
}

int main() {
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

    printCards(bubbleCards);
    cout << (bubbleStable ? "Stable" : "Not stable") << endl;
    printCards(selectionCards);
    cout << (selectionStable ? "Stable" : "Not stable") << endl;

    return 0;
}
