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

bool compareByValue(const Card& a, const Card& b) {
    return a.value < b.value;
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

    // Bubble Sort
    vector<Card> bubbleSortedCards = cards;
    bool bubbleStable = true;
    bubbleSort(bubbleSortedCards, bubbleStable);

    // Selection Sort
    vector<Card> selectionSortedCards = cards;
    bool selectionStable = true;
    selectionSort(selectionSortedCards, selectionStable);

    // Check stability for bubble sort
    sort(originalCards.begin(), originalCards.end(), compareByValue);
    bool bubbleStableCheck = true;
    for (int i = 0; i < N; ++i) {
        if (bubbleSortedCards[i].value == originalCards[i].value && bubbleSortedCards[i].suit != originalCards[i].suit) {
            bubbleStableCheck = false;
            break;
        }
    }
    bubbleStable = bubbleStableCheck;

    // Check stability for selection sort
    selectionStableCheck = true;
    for (int i = 0; i < N; ++i) {
        if (selectionSortedCards[i].value == originalCards[i].value && selectionSortedCards[i].suit != originalCards[i].suit) {
            selectionStableCheck = false;
            break;
        }
    }
    selectionStable = selectionStableCheck;

    // Output results
    for (int i = 0; i < N; ++i) {
        cout << bubbleSortedCards[i].suit << bubbleSortedCards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (bubbleStable ? "Stable" : "Not stable") << endl;

    for (int i = 0; i < N; ++i) {
        cout << selectionSortedCards[i].suit << selectionSortedCards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (selectionStable ? "Stable" : "Not stable") << endl;

    return 0;
}
