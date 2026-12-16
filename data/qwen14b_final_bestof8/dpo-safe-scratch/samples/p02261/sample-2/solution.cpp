#include <iostream>
#include <vector>
#include <string>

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
                // Check stability
                if (cards[j].suit < cards[j - 1].suit) stable = false;
                swap(cards[j], cards[j - 1]);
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
        // Check stability
        if (mini != i && cards[mini].suit < cards[i].suit) stable = false;
        swap(cards[i], cards[mini]);
    }
}

int main() {
    int N;
    cin >> N;
    vector<Card> cards(N);
    
    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
        // Convert value to integer for comparison
        if (cards[i].value == 'A') cards[i].value = 1;
        else if (cards[i].value == 'T') cards[i].value = 10;
        else if (cards[i].value == 'J') cards[i].value = 11;
        else if (cards[i].value == 'Q') cards[i].value = 12;
        else if (cards[i].value == 'K') cards[i].value = 13;
        else cards[i].value -= '0';
    }

    // Bubble Sort
    vector<Card> bubbleCards = cards;
    bool bubbleStable = true;
    bubbleSort(bubbleCards, bubbleStable);

    // Print Bubble Sorted Cards
    for (int i = 0; i < N; ++i) {
        cout << bubbleCards[i].suit;
        if (bubbleCards[i].value == 1) cout << 'A';
        else if (bubbleCards[i].value == 10) cout << 'T';
        else if (bubbleCards[i].value == 11) cout << 'J';
        else if (bubbleCards[i].value == 12) cout << 'Q';
        else if (bubbleCards[i].value == 13) cout << 'K';
        else cout << bubbleCards[i].value;
        if (i != N - 1) cout << ' ';
    }
    cout << '\n';

    // Print Stability of Bubble Sort
    cout << (bubbleStable ? "Stable" : "Not stable") << '\n';

    // Selection Sort
    vector<Card> selectionCards = cards;
    bool selectionStable = true;
    selectionSort(selectionCards, selectionStable);

    // Print Selection Sorted Cards
    for (int i = 0; i < N; ++i) {
        cout << selectionCards[i].suit;
        if (selectionCards[i].value == 1) cout << 'A';
        else if (selectionCards[i].value == 10) cout << 'T';
        else if (selectionCards[i].value == 11) cout << 'J';
        else if (selectionCards[i].value == 12) cout << 'Q';
        else if (selectionCards[i].value == 13) cout << 'K';
        else cout << selectionCards[i].value;
        if (i != N - 1) cout << ' ';
    }
    cout << '\n';

    // Print Stability of Selection Sort
    cout << (selectionStable ? "Stable" : "Not stable") << '\n';

    return 0;
}
