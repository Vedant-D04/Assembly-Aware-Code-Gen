#include <cstdio>
int main() {
  int n;
  scanf("%d", &n);
  char str[1001];
  while(n--) {
    scanf(" %[^\n]", str);
    for(int i = 0; str[i]; i++) {
      if(str[i] == 'H' && str[i+1] == 'o' && str[i+2] == 's' && str[i+3] == 'h' && str[i+4] == 'i' && str[i+5] == 'n' && str[i+6] == 'o' && (str[i+7] == ' ' || str[i+7] == '\0')) {
        printf("Hoshina");
        i += 6;
      } else {
        printf("%c", str[i]);
      }
    }
    printf("\n");
  }
}
