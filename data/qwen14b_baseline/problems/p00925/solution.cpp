#include <iostream>
#include <string>
#include <vector>

using namespace std;

int evaluateMultiplicationFirst(const string& expression) {
    int result = 0;
    int currentNumber = 0;
    bool multiplyNext = false;

    for (char ch : expression) {
        if (isdigit(ch)) {
            currentNumber = ch - '0';
            if (multiplyNext) {
                result *= currentNumber;
                multiplyNext = false;
            } else {
                result += currentNumber;
            }
        } else if (ch == '*') {
            multiplyNext = true;
        }
    }

    return result;
}

int evaluateLeftToRight(const string& expression) {
    int result = 0;
    int currentNumber = 0;

    for (char ch : expression) {
        if (isdigit(ch)) {
            currentNumber = ch - '0';
            result += currentNumber;
        } else if (ch == '*') {
            result *= currentNumber;
        }
    }

    return result;
}

char determineRule(const string& expression, int bobAnswer) {
    int multiplicationFirstResult = evaluateMultiplicationFirst(expression);
    int leftToRightResult = evaluateLeftToRight(expression);

    if (multiplicationFirstResult == bobAnswer && leftToRightResult == bobAnswer) {
        return 'U';
    } else if (multiplicationFirstResult == bobAnswer) {
        return 'M';
    } else if (leftToRightResult == bobAnswer) {
        return 'L';
    } else {
        return 'I';
    }
}

int main() {
    string expression;
    int bobAnswer;

    cin >> expression >> bobAnswer;

    char result = determineRule(expression, bobAnswer);
    cout << result << endl;

    return 0;
}
