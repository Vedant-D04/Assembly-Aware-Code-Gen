#include<cstdio>
char s[100001];
int main(){
	int n;
	while(scanf("%s",s+1)!=EOF){
		if(s[1]=='#')break;
		n=0;
		for(int i=2;i<=strlen(s+1);i++)if((s[i]-s[i-1])*(s[i]-s[i-1])!=2)s[n++]=i;
		printf("%d\n",n);
	}
}
