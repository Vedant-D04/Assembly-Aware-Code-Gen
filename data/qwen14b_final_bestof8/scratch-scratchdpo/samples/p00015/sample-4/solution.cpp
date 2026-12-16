#include<cstdio>
#include<algorithm>
#include<string>

char s[205];
char t[205];
int main(){
	int n;
	scanf("%d",&n);
	while(n--){
		scanf("%s",s);
		scanf("%s",t);
		if(std::max(strlen(s),strlen(t))>80){
			puts("overflow");
			continue;
		}
		int len1=strlen(s);
		int len2=strlen(t);
		int len3=std::max(len1,len2)+1;
		char ans[len3+1];
		ans[len3]=0;
		int carry=0;
		for(int i=1;i<=len3;++i){
			int x1=i<=len1? s[len1-i]-'0': 0;
			int x2=i<=len2? t[len2-i]-'0': 0;
			int sum=x1+x2+carry;
			ans[len3-i]=(sum%10)+'0';
			carry=sum/10;
		}
		if(carry){
			printf("overflow\n");
		}else{
			int start=0;
			while(start<len3 && ans[start]=='0')start++;
			if(start==len3)printf("0\n");
			else printf("%s\n",ans+start);
		}
	}
	return 0;
}
