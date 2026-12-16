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

bool isStable(vector<Card> original, vector<Card> sorted) {
    for (int i = 0; i < original.size(); ++i) {
        if (original[i].value == original[i + 1].value) {
            auto it1 = find(sorted.begin(), sorted.end(), original[i]);
            auto it2 = find(sorted.begin(), sorted.end(), original[i + 1]);
            if (distance(sorted.begin(), it1) > distance(sorted.begin(), it2)) {
                return false;
            }
        }
    }
    return true;
}

void bubbleSort(vector<Card>& cards) {
    for (int i = 0; i < cards.size() - 1; ++i) {
        for (int j = cards.size() - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
                swap(cards[j], cards[j - 1]);
            }
        }
    }
}

void selectionSort(vector<Card>& cards) {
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
    vector<Card> original_cards(N);

    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
        original_cards[i] = cards[i];
    }

    // Bubble Sort
    vector<Card> bubble_sorted_cards = cards;
    bubbleSort(bubble_sorted_cards);
    bool bubble_stable = isStable(original_cards, bubble_sorted_cards);

    // Selection Sort
    vector<Card> selection_sorted_cards = cards;
    selectionSort(selection_sorted_cards);
    bool selection_stable = isStable(original_cards, selection_sorted_cards);

    // Output Bubble Sort result
    for (int i = 0; i < N; ++i) {
        cout << bubble_sorted_cards[i].suit << bubble_sorted_cards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (bubble_stable ? "Stable" : "Not stable") << endl;

    // Output Selection Sort result
    for (int i = 0; i < N; ++i) {
        cout << selection_sorted_cards[i].suit << selection_sorted_cards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
    cout << (selection_stable ? "Stable" : "Not stable") << endl;

    return 0;
}
