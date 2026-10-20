#include <iostream>
#include <string>

int main() {
    std::string S_A, S_B, S_C;
    std::cin >> S_A >> S_B >> S_C;

    int i = 0; // Index to track the current card in the sequence
    char current_player = 'A'; // Start with Alice

    while (true) {
        if (current_player == 'A') {
            if (i < S_A.size()) {
                current_player = S_A[i];
                i++;
            } else {
                std::cout << "A";
                return 0;
            }
        } else if (current_player == 'B') {
            if (i < S_B.size()) {
                current_player = S_B[i];
                i++;
            } else {
                std::cout << "B";
                return 0;
            }
        } else if (current_player == 'C') {
            if (i < S_C.size()) {
                current_player = S_C[i];
                i++;
            } else {
                std::cout << "C";
                return 0;
            }
        }
    }

    return 0;
}
