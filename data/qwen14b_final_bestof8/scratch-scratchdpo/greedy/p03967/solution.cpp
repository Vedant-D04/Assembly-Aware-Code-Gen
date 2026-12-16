#include<cstdio>
int n,r,p;
char s[100005];
int main(){
	scanf("%s",s+1);
	n=strlen(s+1);
	for(int i=1;i<=n;++i){
		if(s[i]=='g'){
			if(r>p){
				++p;
				printf("1");
			}
			else{
				printf("0");
			}
		}
		else{
			++r;
			printf("0");
		}
	}
	return 0;
}
