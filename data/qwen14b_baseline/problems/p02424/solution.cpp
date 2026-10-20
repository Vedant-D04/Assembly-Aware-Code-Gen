#include <iostream>
#include <bitset>

int main() {
    unsigned int a, b;
    std::cin >> a >> b;

    // Calculate AND, OR, and XOR
    unsigned int and_result = a & b;
    unsigned int or_result = a | b;
    unsigned int xor_result = a ^ b;

    // Print results in binary representation of 32 bits
    std::cout << std::bitset<32>(and_result) << std::endl;
    std::cout << std::bitset<32>(or_result) << std::endl;
    std::cout << std::bitset<32>(xor_result) << std::endl;

    return 0;
}
