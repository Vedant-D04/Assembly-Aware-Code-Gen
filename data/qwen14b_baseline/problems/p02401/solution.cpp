#include <iostream>
#include <string>

int main() {
    int a, b;
    char op;
    
    while (std::cin >> a >> op >> b) {
        if (op == '?') {
            break;
        }
        
        int result;
        switch (op) {
            case '+':
                result = a + b;
                break;
            case '-':
                result = a - b;
                break;
            case '*':
                result = a * b;
                break;
            case '/':
                result = a / b;
                break;
            default:
                continue; // Invalid operator, skip this dataset
        }
        
        std::cout << result << std::endl;
    }
    
    return 0;
}
