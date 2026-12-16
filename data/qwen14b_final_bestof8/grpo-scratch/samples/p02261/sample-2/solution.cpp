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
    for (int i = 0; i < sorted.size(); ++i) {
        for (int j = 0; j < original.size(); ++j) {
            if (original[j].value == sorted[i].value) {
                if (j != i) {
                    return false;
                }
                break;
            }
        }
    }
    return true;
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
        if (mini != i) {
            swap(cards[i], cards[mini]);
        }
    }
}

int main() {
    int N;
    cin >> N;
    vector<Card> cards(N);
    vector<Card> original(N);

    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
        original[i] = cards[i];
    }

    // Bubble Sort
    bubbleSort(cards);
    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (isStable(original, cards) ? "Stable" : "Not stable") << endl;

    // Reset cards to original
    cards = original;

    // Selection Sort
    selectionSort(cards);
    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (isStable(original, cards) ? "Stable" : "Not stable") << endl;

    return 0;
}
