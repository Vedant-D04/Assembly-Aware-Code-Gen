#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

bool compareCards(const Card& a, const Card& b) {
    return a.value < b.value;
}

bool isStable(const vector<Card>& original, const vector<Card>& sorted) {
    for (int i = 0; i < sorted.size(); ++i) {
        for (int j = i + 1; j < sorted.size(); ++j) {
            if (sorted[i].value == sorted[j].value) {
                int originalIndexI = find(original.begin(), original.end(), sorted[i]) - original.begin();
                int originalIndexJ = find(original.begin(), original.end(), sorted[j]) - original.begin();
                if (originalIndexI > originalIndexJ) {
                    return false;
                }
            }
        }
    }
    return true;
}

void bubbleSort(vector<Card>& cards, vector<Card> original) {
    for (int i = 0; i < cards.size() - 1; ++i) {
        for (int j = cards.size() - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                swap(cards[j], cards[j - 1]);
            }
        }
    }
}

void selectionSort(vector<Card>& cards, vector<Card> original) {
    for (int i = 0; i < cards.size() - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < cards.size(); ++j) {
            if (cards[j].value < cards[mini].value) {
                mini = j;
            }
        }
        swap(cards[i], cards[mini]);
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

    bubbleSort(cards, original);
    bool bubbleStable = isStable(original, cards);

    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < N - 1) {
            cout << " ";
        }
    }
    cout << endl;
    cout << (bubbleStable ? "Stable" : "Not stable") << endl;

    cards = original;
    selectionSort(cards, original);
    bool selectionStable = isStable(original, cards);

    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < N - 1) {
            cout << " ";
        }
    }
    cout << endl;
    cout << (selectionStable ? "Stable" : "Not stable") << endl;

    return 0;
}
