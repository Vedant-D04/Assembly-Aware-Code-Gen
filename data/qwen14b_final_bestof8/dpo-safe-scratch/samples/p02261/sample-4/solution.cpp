#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Card {
    char suit;
    int value;
};

bool compareByValue(const Card &a, const Card &b) {
    return a.value < b.value;
}

void bubbleSort(vector<Card> &cards, bool &isStable) {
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

void selectionSort(vector<Card> &cards, bool &isStable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (cards[j].value < cards[minIndex].value) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(cards[i], cards[minIndex]);
            isStable = false;
        }
    }
}

int main() {
    int N;
    cin >> N;
    vector<Card> cards(N);
    string temp;
    for (int i = 0; i < N; ++i) {
        cin >> temp;
        cards[i].suit = temp[0];
        cards[i].value = temp[1] - '0';
    }

    vector<Card> bubbleCards = cards;
    vector<Card> selectionCards = cards;
    bool bubbleStable = true, selectionStable = true;

    bubbleSort(bubbleCards, bubbleStable);
    selectionSort(selectionCards, selectionStable);

    for (int i = 0; i < N; ++i) {
        cout << bubbleCards[i].suit << bubbleCards[i].value;
        if (i < N - 1) {
            cout << " ";
        }
    }
    cout << endl;
    cout << (bubbleStable ? "Stable" : "Not stable") << endl;

    for (int i = 0; i < N; ++i) {
        cout << selectionCards[i].suit << selectionCards[i].value;
        if (i < N - 1) {
            cout << " ";
        }
    }
    cout << endl;
    cout << (selectionStable ? "Stable" : "Not stable") << endl;

    return 0;
}
