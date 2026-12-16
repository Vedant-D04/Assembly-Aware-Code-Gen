#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit;
    int value;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<Card> cards(N);
    vector<Card> bubble_cards = cards;
    vector<Card> selection_cards = cards;

    for (int i = 0; i < N; ++i) {
        cin >> bubble_cards[i].suit >> bubble_cards[i].value;
        selection_cards[i] = bubble_cards[i];
    }

    // Bubble Sort
    bool bubble_stable = true;
    for (int i = 0; i < N - 1; ++i) {
        for (int j = N - 1; j > i; --j) {
            if (bubble_cards[j].value < bubble_cards[j - 1].value) {
                swap(bubble_cards[j], bubble_cards[j - 1]);
                bubble_stable = false;
            }
        }
    }

    // Selection Sort
    bool selection_stable = true;
    for (int i = 0; i < N - 1; ++i) {
        int mini = i;
        for (int j = i + 1; j < N; ++j) {
            if (selection_cards[j].value < selection_cards[mini].value) {
                mini = j;
            }
        }
        if (mini != i) {
            swap(selection_cards[i], selection_cards[mini]);
            selection_stable = false;
        }
    }

    // Output Bubble Sort result
    for (int i = 0; i < N; ++i) {
        cout << bubble_cards[i].suit << bubble_cards[i].value;
        if (i < N - 1) {
            cout << ' ';
        }
    }
    cout << '\n' << (bubble_stable ? "Stable" : "Not stable") << '\n';

    // Output Selection Sort result
    for (int i = 0; i < N; ++i) {
        cout << selection_cards[i].suit << selection_cards[i].value;
        if (i < N - 1) {
            cout << ' ';
        }
    }
    cout << '\n' << (selection_stable ? "Stable" : "Not stable") << '\n';

    return 0;
}
