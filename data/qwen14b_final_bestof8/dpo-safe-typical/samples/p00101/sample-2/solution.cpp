#include <iostream>
#include <iomanip>
#include <vector>
#include <set>
#include <algorithm>
#include <string>
#include <sstream>

#define INPUT_FROM_FILE (0) 
#if INPUT_FROM_FILE
#include <fstream>
#endif

const int MAX_LINE_LENGTH = 1000;

int main(int argc, char **argv){
    int n;
    char buf[MAX_LINE_LENGTH + 1];

#if INPUT_FROM_FILE
    std::ifstream ifs("test.txt");
#endif

#if INPUT_FROM_FILE
    ifs >> n;
#else
    std::cin >> n;
#endif

#if INPUT_FROM_FILE
    std::getline(ifs, buf);
#else
    std::getline(std::cin, buf);
#endif
    for(int i = 0; i < n; i++){
#if INPUT_FROM_FILE
        std::getline(ifs, buf);
#else
        std::getline(std::cin, buf);
#endif
        int pos = 0;
        while(true){
            pos = std::string(buf).find("Hoshino", pos);
            if(pos == std::string::npos){ break; }
            buf[pos + 6] = 'a';
            pos += 6;
        }
        std::cout << buf << '\n';
    }

#if INPUT_FROM_FILE
#endif
    return 0;
}
