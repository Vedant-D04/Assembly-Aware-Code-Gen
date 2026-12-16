#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1005;
int w[maxn];
char s[85],c[3];
int main(){
	while(scanf("%s",c),strcmp(c,"END_OF_FIRST_PART")){
		scanf("%d",&w[(int)c[0]*256+c[1]]);
	}
	while(scanf("%s",s),s[0]!='0'){
		long long ans=0;
		int i=0;
		int len=strlen(s);
		while(i<len){
			if(s[i]=='('){
				int j=i+1,cc=1;
				while(cc){
					if(s[j]=='(')cc++;
					else if(s[j]==')')cc--;
					j++;
				}
				char ttt[85];
				strncpy(ttt,s+i+1,j-i-2);
				ttt[j-i-2]=0;
				int kkk=0;
				while(j<len&&s[j]>='0'&&s[j]<='9'){
					kkk=kkk*10+s[j]-'0';
					j++;
				}
				if(!kkk)kkk=1;
				long long tmp=0;
				for(int k=0;k<strlen(ttt);k++){
					int x=(int)ttt[k]*256+ttt[k+1];
					tmp+=w[x];
					k++;
				}
				ans+=(tmp*kkk);
				i=j;
			}else{
				int x=(int)s[i]*256+s[i+1];
				ans+=w[x];
				i+=2;
			}
		}
		if(ans==0)printf("UNKNOWN\n");
		else printf("%lld\n",ans);
	}
}
