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
    vector<Card> bubble_cards(N);
    vector<Card> selection_cards(N);

    // Read input
    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
        bubble_cards[i] = cards[i];
        selection_cards[i] = cards[i];
    }

    // Bubble Sort
    bool bubble_stable = true;
    for (int i = 0; i < N - 1; ++i) {
        for (int j = N - 1; j > i; --j) {
            if (bubble_cards[j].value < bubble_cards[j - 1].value) {
                swap(bubble_cards[j], bubble_cards[j - 1]);
                bubble_stable = false;
            } else if (bubble_cards[j].value == bubble_cards[j - 1].value && &bubble_cards[j] < &bubble_cards[j - 1]) {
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
            } else if (selection_cards[j].value == selection_cards[mini].value && &selection_cards[j] < &selection_cards[mini]) {
                selection_stable = false;
            }
        }
        if (mini != i) {
            swap(selection_cards[i], selection_cards[mini]);
        }
    }

    // Output Bubble Sort result
    for (int i = 0; i < N; ++i) {
        cout << bubble_cards[i].suit << bubble_cards[i].value;
        if (i < N - 1) cout << ' ';
    }
    cout << '\n';
    cout << (bubble_stable ? "Stable" : "Not stable") << '\n';

    // Output Selection Sort result
    for (int i = 0; i < N; ++i) {
        cout << selection_cards[i].suit << selection_cards[i].value;
        if (i < N - 1) cout << ' ';
    }
    cout << '\n';
    cout << (selection_stable ? "Stable" : "Not stable") << '\n';

    return 0;
}
