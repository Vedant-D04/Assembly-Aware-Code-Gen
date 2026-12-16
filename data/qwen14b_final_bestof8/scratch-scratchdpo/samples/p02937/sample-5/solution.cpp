#include<cstdio>
char s[100005],t[100005];
int main(){
	int l1=strlen(s),l2=strlen(t);
	int i,j=0;
	for(i=0;i<l1&&j<l2;i++){
		if(s[i]==t[j])j++;
	}
	if(j==l2)printf("%d\n",l1);
	else{
		long long int ans=0;
		while(j<l2){
			ans+=l1;
			i=0;
			while(i<l1&&j<l2){
				if(s[i]==t[j])j++;
				i++;
			}
			if(j==l2)printf("%lld\n",ans);
			else printf("-1\n");
		}
	}
}
