#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Card {
    char suit;
    int number;
    int originalIndex;
};

bool isStable(const vector<Card>& original, const vector<Card>& sorted) {
    for (int i = 0; i < original.size(); ++i) {
        if (original[i].number != sorted[i].number || original[i].suit != sorted[i].suit) {
            return false;
        }
    }
    return true;
}

void partition(vector<Card>& A, int p, int r, int& i) {
    Card x = A[r];
    i = p - 1;
    for (int j = p; j < r; ++j) {
        if (A[j].number <= x.number) {
            ++i;
            swap(A[i], A[j]);
        }
    }
    swap(A[i + 1], A[r]);
}

void quicksort(vector<Card>& A, int p, int r) {
    if (p < r) {
        int q;
        partition(A, p, r, q);
        quicksort(A, p, q - 1);
        quicksort(A, q + 1, r);
    }
}

int main() {
    int n;
    cin >> n;
    vector<Card> cards(n);
    vector<Card> originalCards(n);

    for (int i = 0; i < n; ++i) {
        cin >> cards[i].suit >> cards[i].number;
        cards[i].originalIndex = i;
        originalCards[i] = cards[i];
    }

    quicksort(cards, 0, n - 1);

    string stability = isStable(originalCards, cards) ? "Stable" : "Not stable";
    cout << stability << endl;

    for (const auto& card : cards) {
        cout << card.suit << " " << card.number << endl;
    }

    return 0;
}
