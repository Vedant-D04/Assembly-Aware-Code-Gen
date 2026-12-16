#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main(){
	char s[100000+5],t[100000+5];
	scanf("%s%s",s,t);
	int n=strlen(s),m=strlen(t);
	int i,j,k;
	for(i=0;i<n;++i)
		if(s[i]==t[0])
			break;
	if(i==n){
		printf("-1\n");
		return 0;
	}
	for(j=i+1;j<n;++j)
		if(s[j]==t[1])
			break;
	if(j==n){
		printf("-1\n");
		return 0;
	}
	for(k=j+1;k<n;++k)
		if(s[k]==t[2])
			break;
	if(k==n){
		printf("-1\n");
		return 0;
	}
	if(m==3){
		printf("%d\n",k+1);
		return 0;
	}
	long long int ans=k+1;
	j=k+1;
	for(i=3;i<m;++i){
		while(j<n&&s[j]!=t[i])
			++j;
		if(j==n){
			ans+=n;
			j=0;
		}
		++j;
		ans++;
	}
	printf("%lld\n",ans);
	return 0;
}
