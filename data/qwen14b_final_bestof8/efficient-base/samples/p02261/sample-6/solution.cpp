#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
    string repr;
};

bool compare(Card a, Card b) {
    return a.value < b.value;
}

void bubbleSort(vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                swap(cards[j], cards[j - 1]);
                stable = false;
            } else if (cards[j].value == cards[j - 1].value && cards[j].repr < cards[j - 1].repr) {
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
            } else if (cards[j].value == cards[mini].value && cards[j].repr < cards[mini].repr) {
                mini = j;
                stable = false;
            }
        }
        if (mini != i) {
            swap(cards[i], cards[mini]);
            stable = false;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Card> cards(N);

    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
        cards[i].repr = cards[i].suit + to_string(cards[i].value);
    }

    vector<Card> bubbleCards = cards;
    vector<Card> selectionCards = cards;

    bool bubbleStable = true;
    bool selectionStable = true;

    bubbleSort(bubbleCards, bubbleStable);
    selectionSort(selectionCards, selectionStable);

    for (int i = 0; i < N; ++i) {
        cout << bubbleCards[i].suit << bubbleCards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << "\n" << (bubbleStable ? "Stable" : "Not stable") << "\n";

    for (int i = 0; i < N; ++i) {
        cout << selectionCards[i].suit << selectionCards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << "\n" << (selectionStable ? "Stable" : "Not stable") << "\n";

    return 0;
}
