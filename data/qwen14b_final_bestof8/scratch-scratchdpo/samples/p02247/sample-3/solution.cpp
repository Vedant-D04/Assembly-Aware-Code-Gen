#include <cstdio>
using namespace std;
char t[1005], p[1005];
int main(){
	int tl, pl, i, j;
	scanf("%s%s", t, p);
	tl = strlen(t);
	pl = strlen(p);
	for(i=0; i<=tl-pl; i++){
		for(j=i; j<i+pl; j++){
			if(t[j]!=p[j-i]){
				break;
			}
		}
		if(j==i+pl){
			printf("%d\n", i);
		}
	}
	return 0;
}
