#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
using namespace std;

int main(){
	int N;
	char s[100005];
	scanf("%d %s", &N, s);
	
	if(s[0]=='o' && s[N-1]=='o'){
		printf("-1\n");
		return 0;
	}
	
	string ans = "";
	bool flag = false;
	if(s[0]=='o') flag = true;
	for(int i=0; i<N; i++){
		if(flag){
			if(s[i]=='o') ans += 'S';
			else ans += 'W';
		}
		else{
			if(s[i]=='o') ans += 'W';
			else ans += 'S';
		}
		if(i<N-1){
			if((ans[i]=='S' && ans[i+1]=='S') || (ans[i]=='W' && ans[i+1]=='W')){
				if(s[i+1]=='o') flag = true;
				else flag = false;
			}
			else{
				if(s[i+1]=='o') flag = false;
				else flag = true;
			}
		}
		else{
			if((ans[i]=='S' && ans[0]=='S') || (ans[i]=='W' && ans[0]=='W')){
				if(s[0]=='o' && flag==false){
					printf("-1\n");
					return 0;
				}
				if(s[0]=='x' && flag==true){
					printf("-1\n");
					return 0;
				}
			}
			else{
				if(s[0]=='o' && flag==true){
					printf("-1\n");
					return 0;
				}
				if(s[0]=='x' && flag==false){
					printf("-1\n");
					return 0;
				}
			}
		}
	}
	
	printf("%s\n", ans.c_str());
	return 0;
}
