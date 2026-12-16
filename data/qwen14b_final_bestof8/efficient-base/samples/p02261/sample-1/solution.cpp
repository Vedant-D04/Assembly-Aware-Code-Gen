#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

bool compareByValue(const Card& a, const Card& b) {
    return a.value < b.value;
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

    // Bubble Sort
    vector<Card> bubbleSorted = cards;
    for (int i = 0; i < N - 1; ++i) {
        for (int j = N - 1; j > i; --j) {
            if (bubbleSorted[j].value < bubbleSorted[j - 1].value) {
                swap(bubbleSorted[j], bubbleSorted[j - 1]);
            }
        }
    }
    bool bubbleStable = true;
    for (int i = 1; i < N; ++i) {
        if (bubbleSorted[i].value == bubbleSorted[i - 1].value && bubbleSorted[i].suit != bubbleSorted[i - 1].suit) {
            bubbleStable = false;
            break;
        }
    }

    // Selection Sort
    vector<Card> selectionSorted = cards;
    for (int i = 0; i < N - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < N; ++j) {
            if (selectionSorted[j].value < selectionSorted[mini].value) {
                mini = j;
            }
        }
        swap(selectionSorted[i], selectionSorted[mini]);
    }
    bool selectionStable = true;
    for (int i = 1; i < N; ++i) {
        if (selectionSorted[i].value == selectionSorted[i - 1].value && selectionSorted[i].suit != selectionSorted[i - 1].suit) {
            selectionStable = false;
            break;
        }
    }

    // Output
    for (int i = 0; i < N; ++i) {
        cout << bubbleSorted[i].suit << bubbleSorted[i].value;
        if (i < N - 1) cout << ' ';
    }
    cout << '\n';
    cout << (bubbleStable ? "Stable" : "Not stable") << '\n';

    for (int i = 0; i < N; ++i) {
        cout << selectionSorted[i].suit << selectionSorted[i].value;
        if (i < N - 1) cout << ' ';
    }
    cout << '\n';
    cout << (selectionStable ? "Stable" : "Not stable") << '\n';

    return 0;
}
