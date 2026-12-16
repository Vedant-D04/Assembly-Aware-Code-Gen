#include<cstdio>
#include<algorithm>
#include<cstring>
#define LL long long
using namespace std;
char s[20];
int main(){
	scanf("%s",s);
	int len=strlen(s);
	for(int i=1;i<=len/2;i++)
		if((LL)(pow(10,i-1))<=(LL)sqrt((LL)atoll(s)))
			printf("%d\n",max(i,len-i+1));
		else
			printf("%d\n",len);
	return 0;
}
