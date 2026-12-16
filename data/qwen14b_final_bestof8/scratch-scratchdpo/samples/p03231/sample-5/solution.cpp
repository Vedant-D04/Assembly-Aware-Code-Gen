#include<cstdio>
char s[100001],t[100001];
int n,m,i,j,ok;
int main(){
	scanf("%d%d%s%s",&n,&m,s,t);
	for(i=0;i<=100000;++i){
		if((i+1)%n==0&&(i+1)%m==0){
			ok=1;
			for(j=0;j<n;++j)if(s[j]!=s[j*n/(i+1)]){ok=0;break;}
			for(j=0;j<m;++j)if(t[j]!=t[j*m/(i+1)]){ok=0;break;}
			if(ok){printf("%d\n",i+1);return 0;}
		}
	}
	printf("-1\n");
	return 0;
}
