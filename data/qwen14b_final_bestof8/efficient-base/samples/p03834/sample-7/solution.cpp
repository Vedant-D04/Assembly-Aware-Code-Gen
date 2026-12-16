#include <cstdio>
#include <cstddef>

int main() {
    char s[20];
    std::scanf("%19s", s);
    
    // Replace commas with spaces
    s[5] = ' ';
    s[13] = ' ';
    
    std::printf("%s\n", s);
    
    return 0;
}
