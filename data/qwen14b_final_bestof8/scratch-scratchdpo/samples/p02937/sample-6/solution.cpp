#include<stdio.h>
#include<algorithm>
using namespace std;
char s[100005],t[100005];
int main(){
	int len1,len2,i,j=0;
	scanf("%s%s",s,t);
	len1=strlen(s);
	len2=strlen(t);
	for(i=0;i<len1*100000&&j<len2;i++){
		if(s[i%len1]==t[j]) j++;
	}
	if(j==len2){
		printf("%d\n",i+1);
	}else{
		printf("-1\n");
	}
	return 0;
}
