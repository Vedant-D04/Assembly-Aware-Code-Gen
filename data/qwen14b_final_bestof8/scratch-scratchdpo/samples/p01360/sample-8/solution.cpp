#include<cstdio>
#include<cstring>
char s[100001];
int main(){
	while(scanf("%s",s),s[0]!='#'){
		int n=strlen(s),t=0;
		for(int i=1;i<n;++i)if((s[i]-s[i-1]+3)%8==0)t++;
		printf("%d\n",t);
	}
}
