#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

bool bubbleCompare(const Card& a, const Card& b) {
    return a.value < b.value;
}

bool selectionCompare(const Card& a, const Card& b) {
    return a.value < b.value;
}

void bubbleSort(vector<Card>& cards, vector<Card>& original) {
    bool swapped;
    for (size_t i = 0; i < cards.size(); ++i) {
        swapped = false;
        for (size_t j = cards.size() - 1; j > i; --j) {
            if (bubbleCompare(cards[j], cards[j - 1])) {
                swap(cards[j], cards[j - 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(vector<Card>& cards, vector<Card>& original) {
    for (size_t i = 0; i < cards.size(); ++i) {
        size_t mini = i;
        for (size_t j = i + 1; j < cards.size(); ++j) {
            if (selectionCompare(cards[j], cards[mini])) {
                mini = j;
            }
        }
        if (mini != i) {
            swap(cards[i], cards[mini]);
        }
    }
}

bool isStable(const vector<Card>& sorted, const vector<Card>& original) {
    for (size_t i = 0; i < sorted.size(); ++i) {
        if (sorted[i].value == sorted[i + 1].value) {
            auto it1 = find(original.begin(), original.end(), sorted[i]);
            auto it2 = find(original.begin(), original.end(), sorted[i + 1]);
            if (distance(original.begin(), it1) > distance(original.begin(), it2)) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    int N;
    cin >> N;
    vector<Card> cards(N), original(N);
    string card;
    for (int i = 0; i < N; ++i) {
        cin >> card;
        cards[i].suit = card[0];
        cards[i].value = card[1] - '0';
        original[i] = cards[i];
    }

    bubbleSort(cards, original);
    for (size_t i = 0; i < cards.size(); ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < cards.size() - 1) cout << " ";
    }
    cout << "\n" << (isStable(cards, original) ? "Stable" : "Not stable") << "\n";

    cards = original;
    selectionSort(cards, original);
    for (size_t i = 0; i < cards.size(); ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < cards.size() - 1) cout << " ";
    }
    cout << "\n" << (isStable(cards, original) ? "Stable" : "Not stable") << "\n";

    return 0;
}
