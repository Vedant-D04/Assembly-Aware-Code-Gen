#include<stdio.h>
int main(){
	int N;
	char s[100005],t[100005];
	scanf("%d%s",&N,s);
	for(int i=0;i<N;i++){
		if(s[i]=='o'){
			if(i==0){
				if(s[N-1]==s[1]){
					t[i]='S';
				}
				else{
					t[i]='W';
				}
			}
			else if(i==N-1){
				if(s[N-2]==s[0]){
					t[i]=t[0];
				}
				else{
					t[i]=(t[0]=='S')?'W':'S';
				}
			}
			else{
				if(s[i-1]==s[i+1]){
					t[i]=t[i-1];
				}
				else{
					t[i]=(t[i-1]=='S')?'W':'S';
				}
			}
		}
		else{
			if(i==0){
				if(s[N-1]!=s[1]){
					t[i]='S';
				}
				else{
					t[i]='W';
				}
			}
			else if(i==N-1){
				if(s[N-2]!=s[0]){
					t[i]=t[0];
				}
				else{
					t[i]=(t[0]=='S')?'W':'S';
				}
			}
			else{
				if(s[i-1]!=s[i+1]){
					t[i]=t[i-1];
				}
				else{
					t[i]=(t[i-1]=='S')?'W':'S';
				}
			}
		}
	}
	int flag=1;
	for(int i=0;i<N;i++){
		if(s[i]=='o'){
			if((t[i]==t[(i+1)%N] && t[i]==t[(i+N-1)%N]) || (t[i]!=t[(i+1)%N] && t[i]!=t[(i+N-1)%N])){
				
			}
			else{
				flag=0;
				break;
			}
		}
		else{
			if((t[i]==t[(i+1)%N] && t[i]==t[(i+N-1)%N]) || (t[i]!=t[(i+1)%N] && t[i]!=t[(i+N-1)%N])){
				flag=0;
				break;
			}
		}
	}
	if(flag){
		for(int i=0;i<N;i++){
			printf("%c",t[i]);
		}
	}
	else{
		printf("-1");
	}
	return 0;
}
