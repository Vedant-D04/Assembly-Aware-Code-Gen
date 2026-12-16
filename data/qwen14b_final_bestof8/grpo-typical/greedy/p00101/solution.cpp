#include <iostream>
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
        size_t pos = buf.find("Hoshino");
        while(pos != std::string::npos){
            buf[pos + 6] = 'a';
            pos = buf.find("Hoshino", pos + 7);
        }
        std::cout << buf << '\n';
    }

#if INPUT_FROM_FILE
    //fclose(fp);
#endif
    return 0;
}
