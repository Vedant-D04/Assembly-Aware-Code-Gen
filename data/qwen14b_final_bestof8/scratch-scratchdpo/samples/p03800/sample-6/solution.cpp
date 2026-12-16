#include <cstdio>
#include <cstring>
int n;
char s[100005];
char ans[100005];
int main(){
	scanf("%d%s", &n, s);
	if(s[0] == 'o'){
		for(int i=0;i<n;i++){
			if(i%2 == 0)
				ans[i] = 'S';
			else
				ans[i] = 'W';
		}
	}
	else{
		for(int i=0;i<n;i++){
			if(i%2 == 0)
				ans[i] = 'W';
			else
				ans[i] = 'S';
		}
	}
	bool flag = true;
	for(int i=0;i<n;i++){
		int next = (i+1)%n;
		int prev = (i+n-1)%n;
		if((ans[i] == ans[next] && s[i] == 'x') || (ans[i] != ans[next] && s[i] == 'o')){
			flag = false;
			break;
		}
	}
	if(flag)
		printf("%s\n", ans);
	else
		printf("-1\n");
	return 0;
}
