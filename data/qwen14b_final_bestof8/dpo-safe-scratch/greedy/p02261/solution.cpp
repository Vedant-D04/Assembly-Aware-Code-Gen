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

bool compareByValueAndSuit(const Card &a, const Card &b) {
    if (a.value == b.value) {
        return a.suit < b.suit;
    }
    return a.value < b.value;
}

void bubbleSort(vector<Card> &cards) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (compareByValue(cards[j], cards[j - 1])) {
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
            if (compareByValue(cards[j], cards[mini])) {
                mini = j;
            }
        }
        swap(cards[i], cards[mini]);
    }
}

string checkStability(const vector<Card> &original, const vector<Card> &sorted) {
    for (int i = 0; i < original.size(); ++i) {
        for (int j = i + 1; j < original.size(); ++j) {
            if (original[i].value == original[j].value &&
                find(sorted.begin(), sorted.end(), original[i]) > find(sorted.begin(), sorted.end(), original[j])) {
                return "Not stable";
            }
        }
    }
    return "Stable";
}

int main() {
    int N;
    cin >> N;
    vector<Card> cards(N);
    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
    }

    vector<Card> bubbleSortedCards = cards;
    bubbleSort(bubbleSortedCards);
    string bubbleStability = checkStability(cards, bubbleSortedCards);

    vector<Card> selectionSortedCards = cards;
    selectionSort(selectionSortedCards);
    string selectionStability = checkStability(cards, selectionSortedCards);

    for (const auto &card : bubbleSortedCards) {
        cout << card.suit << card.value << " ";
    }
    cout << endl << bubbleStability << endl;

    for (const auto &card : selectionSortedCards) {
        cout << card.suit << card.value << " ";
    }
    cout << endl << selectionStability << endl;

    return 0;
}
