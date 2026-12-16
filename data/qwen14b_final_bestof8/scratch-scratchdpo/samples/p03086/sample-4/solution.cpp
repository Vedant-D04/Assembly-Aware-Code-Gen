#include<cstdio>
int main(){
	char s[11];
	scanf("%s",s);
	int ans=0;
	for(int i=0;i<10;i++){
		int now=0;
		for(int j=i;j<10;j++){
			if(s[j]=='A'||s[j]=='C'||s[j]=='G'||s[j]=='T')now++;
			else break;
		}
		ans=fmax(ans,now);
	}
	printf("%d",ans);
	return 0;
}
