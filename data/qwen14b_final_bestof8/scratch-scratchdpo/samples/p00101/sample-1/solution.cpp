#include <cstdio>
int main(){
  int n;
  char c;
  scanf("%d\n",&n);
  for(int i=0;i<n;i++){
    while((c=getchar())!=EOF && c!='\n'){
      if(c=='H' || c=='h'){
        putchar(c);
        c=getchar();
        if(c=='O' || c=='o'){
          putchar(c);
          c=getchar();
          if(c=='S' || c=='s'){
            putchar(c);
            c=getchar();
            if(c=='H' || c=='h'){
              putchar(c);
              c=getchar();
              if(c=='I' || c=='i'){
                putchar(c);
                c=getchar();
                if(c=='N' || c=='n'){
                  putchar(c);
                  c=getchar();
                  if(c=='O' || c=='o'){
                    putchar('a');
                    continue;
                  }
                }
              }
            }
          }
        }
      }
      putchar(c);
    }
    putchar('\n');
  }
}
