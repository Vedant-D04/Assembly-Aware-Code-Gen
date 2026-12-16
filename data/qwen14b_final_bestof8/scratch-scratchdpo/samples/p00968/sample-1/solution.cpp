#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
char s[1010][10],buf[100];
int n,k,l,flag;
void read(char *s){
	int len=0;
	while((s[len++]=getchar())!='\n');
	s[--len]=0;
}
int comp(char *s,char *t){
	for(int i=0,j=0;i<len&&j<l;){
		if(s[i]<48||s[i]>57){
			if(t[j]<48||t[j]>57){
				if(s[i]==t[j])i++,j++;
				else return s[i]-t[j];
			}
			else return -1;
		}
		else{
			if(t[j]<48||t[j]>57)return 1;
			int x=0,y=0;
			while(i<len&&s[i]>=48&&s[i]<=57)x=x*10+s[i++]-48;
			while(j<l&&t[j]>=48&&t[j]<=57)y=y*10+t[j++]-48;
			if(x==y);
			else return x-y;
		}
	}
	return -(len-l);
}
int main(){
	read(buf);
	len=strlen(buf);
	n=getchar()-48;
	while(getchar()!='\n');
	for(int i=1;i<=n;i++){
		read(buf);
		l=strlen(buf);
		flag=comp(buf,s);
		if(flag<0)puts("-");
		else puts("+");
	}
}
