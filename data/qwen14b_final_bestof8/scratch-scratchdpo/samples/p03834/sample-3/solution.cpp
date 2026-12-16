#include <cstdio>
int main(){
    char str[21];
    fgets(str,21,stdin);
    for(int i=0;i<19;i++){
        if(str[i]==',') printf(" ");
        else printf("%c",str[i]);
    }
}
