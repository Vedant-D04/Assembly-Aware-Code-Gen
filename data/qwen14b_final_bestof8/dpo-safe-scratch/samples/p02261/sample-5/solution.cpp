#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

bool bubbleCompare(const Card &a, const Card &b) {
    return a.value < b.value;
}

bool selectionCompare(const Card &a, const Card &b) {
    return a.value < b.value;
}

void bubbleSort(vector<Card> &cards) {
    int n = cards.size();
    bool swapped;
    for (int i = 0; i < n - 1; ++i) {
        swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (bubbleCompare(cards[j], cards[j + 1])) {
                swap(cards[j], cards[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(vector<Card> &cards) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (selectionCompare(cards[j], cards[minIndex])) {
                minIndex = j;
            }
        }
        swap(cards[i], cards[minIndex]);
    }
}

bool isStable(const vector<Card> &original, const vector<Card> &sorted) {
    vector<pair<int, int>> originalOrder, sortedOrder;
    for (int i = 0; i < original.size(); ++i) {
        originalOrder.push_back({original[i].value, i});
        sortedOrder.push_back({sorted[i].value, i});
    }
    sort(originalOrder.begin(), originalOrder.end());
    sort(sortedOrder.begin(), sortedOrder.end());

    for (int i = 0; i < original.size(); ++i) {
        if (originalOrder[i].second != sortedOrder[i].second) {
            return false;
        }
    }
    return true;
}

int main() {
    int N;
    cin >> N;
    vector<Card> cards(N);
    vector<Card> cardsCopy(N);

    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
        cardsCopy[i] = cards[i];
    }

    bubbleSort(cards);
    selectionSort(cardsCopy);

    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (isStable(cards, cards) ? "Stable" : "Not stable") << endl;

    for (int i = 0; i < N; ++i) {
        cout << cardsCopy[i].suit << cardsCopy[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (isStable(cardsCopy, cardsCopy) ? "Stable" : "Not stable") << endl;

    return 0;
}
