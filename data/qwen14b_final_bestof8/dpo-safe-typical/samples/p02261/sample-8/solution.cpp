#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

void bubbleSort(vector<pair<char, char>>& cards, int N) {
    bool swapped;
    for (int i = 0; i < N - 1; ++i) {
        swapped = false;
        for (int j = N - 1; j > i; --j) {
            if (cards[j].second < cards[j - 1].second) {
                swap(cards[j], cards[j - 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(vector<pair<char, char>>& cards, int N) {
    for (int i = 0; i < N - 1; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < N; ++j) {
            if (cards[j].second < cards[min_idx].second) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            swap(cards[i], cards[min_idx]);
        }
    }
}

void printCards(const vector<pair<char, char>>& cards) {
    for (int i = 0; i < cards.size(); ++i) {
        cout << cards[i].first << cards[i].second;
        if (i < cards.size() - 1) cout << ' ';
    }
    cout << '\n';
}

bool isStable(const vector<pair<char, char>>& original, const vector<pair<char, char>>& sorted) {
    for (int i = 0; i < original.size(); ++i) {
        for (int j = i + 1; j < original.size(); ++j) {
            if (original[i].second == original[j].second) {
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
    vector<pair<char, char>> cards(N);
    vector<pair<char, char>> cards1(N);
    vector<pair<char, char>> cards2(N);

    for (int i = 0; i < N; ++i) {
        cin >> cards[i].first >> cards[i].second;
        cards1[i] = cards[i];
        cards2[i] = cards[i];
    }

    bubbleSort(cards1, N);
    printCards(cards1);
    if (isStable(cards, cards1)) {
        cout << "Stable\n";
    } else {
        cout << "Not stable\n";
    }

    selectionSort(cards2, N);
    printCards(cards2);
    if (isStable(cards, cards2)) {
        cout << "Stable\n";
    } else {
        cout << "Not stable\n";
    }

    return 0;
}
