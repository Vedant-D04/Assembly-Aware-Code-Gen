#include <iostream>
#include <algorithm>
using namespace std;

struct Card {
    char suit, value;
};

void bubbleSort(Card A[], int N) {
    bool swapped;
    for (int i = 0; i < N - 1; ++i) {
        swapped = false;
        for (int j = N - 1; j > i; --j) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(Card A[], int N) {
    for (int i = 0; i < N - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < N; ++j) {
            if (A[j].value < A[minIndex].value) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(A[i], A[minIndex]);
        }
    }
}

bool isStable(const Card* in, const Card* out, int N) {
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (in[i].value == in[j].value) {
                int k = 0;
                while (k < N && out[k].value != in[i].value) ++k;
                int l = k + 1;
                while (l < N && out[l].value != in[j].value) ++l;
                if (in[i].suit != out[k].suit || in[j].suit != out[l].suit) {
                    return false;
                }
            }
        }
    }
    return true;
}

void printCards(const Card* A, int N) {
    cout << A[0].suit << A[0].value;
    for (int i = 1; i < N; ++i) {
        cout << " " << A[i].suit << A[i].value;
    }
    cout << endl;
}

int main() {
    int N;
    cin >> N;
    Card cards[N], bubbleCards[N], selectionCards[N];

    for (int i = 0; i < N; ++i) {
        cin >> bubbleCards[i].suit >> bubbleCards[i].value;
        selectionCards[i] = bubbleCards[i];
        cards[i] = bubbleCards[i];
    }

    bubbleSort(bubbleCards, N);
    printCards(bubbleCards, N);
    cout << (isStable(cards, bubbleCards, N) ? "Stable" : "Not stable") << endl;

    selectionSort(selectionCards, N);
    printCards(selectionCards, N);
    cout << (isStable(cards, selectionCards, N) ? "Stable" : "Not stable") << endl;

    return 0;
}
