#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit, value;
};

void bubbleSort(vector<Card>& cards) {
    bool swapped;
    for (size_t i = 0; i < cards.size() - 1; ++i) {
        swapped = false;
        for (size_t j = cards.size() - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                swap(cards[j], cards[j - 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(vector<Card>& cards) {
    for (size_t i = 0; i < cards.size() - 1; ++i) {
        size_t minIndex = i;
        for (size_t j = i + 1; j < cards.size(); ++j) {
            if (cards[j].value < cards[minIndex].value) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(cards[i], cards[minIndex]);
        }
    }
}

bool isStable(const vector<Card>& original, const vector<Card>& sorted) {
    for (size_t i = 0; i < original.size(); ++i) {
        for (size_t j = i + 1; j < original.size(); ++j) {
            if (original[i].value == original[j].value) {
                auto it1 = find(sorted.begin(), sorted.end(), original[i]);
                auto it2 = find(sorted.begin(), sorted.end(), original[j]);
                if (distance(sorted.begin(), it1) > distance(sorted.begin(), it2)) {
                    return false;
                }
            }
        }
    }
    return true;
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

    bubbleSort(cards);
    for (const auto& card : cards) {
        cout << card.suit << card.value << " ";
    }
    cout << "\n";
    cout << (isStable(original, cards) ? "Stable" : "Not stable") << "\n";

    cards = original;
    selectionSort(cards);
    for (const auto& card : cards) {
        cout << card.suit << card.value << " ";
    }
    cout << "\n";
    cout << (isStable(original, cards) ? "Stable" : "Not stable") << "\n";

    return 0;
}
