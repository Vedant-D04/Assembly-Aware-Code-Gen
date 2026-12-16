#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

struct Card {
    char suit, value;
};

void bubbleSort(vector<Card>& A) {
    bool swapped;
    do {
        swapped = false;
        for (size_t j = 1; j < A.size(); ++j) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
                swapped = true;
            }
        }
    } while (swapped);
}

void selectionSort(vector<Card>& A) {
    for (size_t i = 0; i < A.size() - 1; ++i) {
        size_t minj = i;
        for (size_t j = i + 1; j < A.size(); ++j) {
            if (A[j].value < A[minj].value) {
                minj = j;
            }
        }
        if (minj != i) {
            swap(A[i], A[minj]);
        }
    }
}

bool isStable(const vector<Card>& original, const vector<Card>& sorted) {
    for (size_t i = 0; i < original.size(); ++i) {
        for (size_t j = i + 1; j < original.size(); ++j) {
            if (original[i].value == original[j].value) {
                auto it1 = find_if(sorted.begin(), sorted.end(), [&](const Card& card) { return card == original[i]; });
                auto it2 = find_if(sorted.begin(), sorted.end(), [&](const Card& card) { return card == original[j]; });
                if (distance(it1, it2) < 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

void printCards(const vector<Card>& A) {
    for (const auto& card : A) {
        cout << card.suit << card.value << " ";
    }
    cout << "\n";
}

int main() {
    int N;
    cin >> N;
    string line;
    getline(cin, line); // Consume newline
    getline(cin, line);

    vector<Card> cards(N);
    istringstream iss(line);
    for (int i = 0; i < N; ++i) {
        iss >> cards[i].suit >> cards[i].value;
    }

    vector<Card> bubbleSorted(cards);
    vector<Card> selectionSorted(cards);

    bubbleSort(bubbleSorted);
    selectionSort(selectionSorted);

    printCards(bubbleSorted);
    cout << (isStable(cards, bubbleSorted) ? "Stable\n" : "Not stable\n");

    printCards(selectionSorted);
    cout << (isStable(cards, selectionSorted) ? "Stable\n" : "Not stable\n");

    return 0;
}
