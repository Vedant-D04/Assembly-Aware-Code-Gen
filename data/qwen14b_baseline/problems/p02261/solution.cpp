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

    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (bubbleStable ? "Stable" : "Not stable") << endl;

    cards = originalCards;
    bool selectionStable = true;
    selectionSort(cards, selectionStable);

    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (selectionStable ? "Stable" : "Not stable") << endl;

    return 0;
}
