#include <cstdio>
char s[1001];
int main(){
	int n;
	scanf("%d",&n);
	while(n--){
		scanf("%s",s);
		for(int i=0;s[i];i++){
			if(s[i]=='H'&&s[i+1]=='o'&&s[i+2]=='s'&&s[i+3]=='h'&&s[i+4]=='i'&&s[i+5]=='n'&&s[i+6]=='o'){
				s[i+5]='a';
			}
		}
		printf("%s\n",s);
	}
	return 0;
}
