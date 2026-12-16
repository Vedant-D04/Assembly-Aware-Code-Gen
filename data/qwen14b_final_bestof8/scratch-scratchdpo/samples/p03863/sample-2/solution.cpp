#include<cstdio>
int main(){
	int n;scanf("%d",&n);
	int s[n];
	for(int i=0;i<n;i++)scanf("%1d",&s[i]);
	int f=0;
	for(int i=1;i<n-1;i++){
		if(s[i]!=s[i+1]&&s[i]!=s[i-1])f++;
	}
	if(f%2==1)printf("First\n");
	else printf("Second\n");
	return 0;
}
