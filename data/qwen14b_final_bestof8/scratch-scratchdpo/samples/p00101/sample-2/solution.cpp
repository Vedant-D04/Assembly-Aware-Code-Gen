#include <cstdio>

int main(){
	int n;
	scanf("%d", &n);
	char str[1001];
	while(n--){
		scanf(" %[^\n]", str);
		for(int i = 0; str[i] != '\0'; i++){
			if(str[i] == 'H' && str[i+1] == 'o' && str[i+2] == 's' && str[i+3] == 'h' && str[i+4] == 'i' && str[i+5] == 'n' && str[i+6] == 'o'){
				str[i+5] = 'a';
				i += 6;
			}
		}
		printf("%s\n", str);
	}
	return 0;
}
