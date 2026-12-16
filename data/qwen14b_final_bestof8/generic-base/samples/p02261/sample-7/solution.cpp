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
                int oi = find(original.begin(), original.end(), sorted[i]) - original.begin();
                int oj = find(original.begin(), original.end(), sorted[j]) - original.begin();
                if (oi > oj) return false;
            }
        }
    }
    return true;
}

void bubbleSort(vector<Card>& cards, bool& stable) {
    int n = cards.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (cards[j].value < cards[j - 1].value) {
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
            }
        }
        if (mini != i) {
            swap(cards[i], cards[mini]);
            stable = false;
        }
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

    bool bubble_stable = true;
    bubbleSort(cards, bubble_stable);
    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << "\n" << (bubble_stable ? "Stable" : "Not stable") << "\n";

    bool selection_stable = true;
    cards = original_cards;
    selectionSort(cards, selection_stable);
    for (int i = 0; i < N; ++i) {
        cout << cards[i].suit << cards[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << "\n" << (selection_stable ? "Stable" : "Not stable") << "\n";

    return 0;
}
