#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

bool compareByValue(const Card& a, const Card& b) {
    return a.value < b.value;
}

void bubbleSort(vector<Card>& cards, bool& isStable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                swap(cards[j], cards[j - 1]);
                isStable = false;
            }
        }
    }
}

void selectionSort(vector<Card>& cards, bool& isStable) {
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
            isStable = false;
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
    
    // Bubble Sort
    vector<Card> bubbleSortedCards = cards;
    bool bubbleIsStable = true;
    bubbleSort(bubbleSortedCards, bubbleIsStable);
    printCards(bubbleSortedCards);
    cout << (bubbleIsStable ? "Stable" : "Not stable") << endl;
    
    // Selection Sort
    vector<Card> selectionSortedCards = cards;
    bool selectionIsStable = true;
    selectionSort(selectionSortedCards, selectionIsStable);
    printCards(selectionSortedCards);
    cout << (selectionIsStable ? "Stable" : "Not stable") << endl;
    
    return 0;
}
