#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

typedef struct {
    char suit;
    int value;
} Card;

int main() {
    int N;
    scanf("%d", &N);
    Card cards[N];
    Card cards_bubble[N];
    Card cards_selection[N];

    // Read cards
    for (int i = 0; i < N; i++) {
        scanf(" %c%d", &cards[i].suit, &cards[i].value);
        cards_bubble[i] = cards[i];
        cards_selection[i] = cards[i];
    }

    // Bubble Sort
    for (int i = 0; i < N - 1; i++) {
        for (int j = N - 1; j > i; j--) {
            if (cards_bubble[j].value < cards_bubble[j - 1].value) {
                Card temp = cards_bubble[j];
                cards_bubble[j] = cards_bubble[j - 1];
                cards_bubble[j - 1] = temp;
            }
        }
    }

    // Check stability for Bubble Sort
    bool bubble_stable = true;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (cards_bubble[i].value == cards_bubble[j].value && cards[i].suit != cards[j].suit) {
                bubble_stable = false;
                break;
            }
        }
        if (!bubble_stable) break;
    }

    // Print Bubble Sort result
    for (int i = 0; i < N; i++) {
        printf("%c%d ", cards_bubble[i].suit, cards_bubble[i].value);
    }
    printf("\n");
    printf(bubble_stable ? "Stable\n" : "Not stable\n");

    // Selection Sort
    for (int i = 0; i < N - 1; i++) {
        int mini = i;
        for (int j = i + 1; j < N; j++) {
            if (cards_selection[j].value < cards_selection[mini].value) {
                mini = j;
            }
        }
        Card temp = cards_selection[i];
        cards_selection[i] = cards_selection[mini];
        cards_selection[mini] = temp;
    }

    // Check stability for Selection Sort
    bool selection_stable = true;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (cards_selection[i].value == cards_selection[j].value && cards[i].suit != cards[j].suit) {
                selection_stable = false;
                break;
            }
        }
        if (!selection_stable) break;
    }

    // Print Selection Sort result
    for (int i = 0; i < N; i++) {
        printf("%c%d ", cards_selection[i].suit, cards_selection[i].value);
    }
    printf("\n");
    printf(selection_stable ? "Stable\n" : "Not stable\n");

    return 0;
}
