#include <iostream>
#include <vector>
#include <string>

#define INPUT_FROM_FILE (0) 
#if INPUT_FROM_FILE
#include <fstream>
#endif

int main(int argc, char **argv){
    int n;
    std::string buf;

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
        std::replace(buf.begin(), buf.end(), 'H', 'h');
        std::replace(buf.begin(), buf.end(), 'o', 'o');
        std::replace(buf.begin(), buf.end(), 's', 's');
        std::replace(buf.begin(), buf.end(), 'h', 'i');
        std::replace(buf.begin(), buf.end(), 'i', 'n');
        std::replace(buf.begin(), buf.end(), 'n', 'a');
        std::cout << buf << '\n';
    }

#if INPUT_FROM_FILE
    //fclose(fp);
#endif
    return 0;
}
