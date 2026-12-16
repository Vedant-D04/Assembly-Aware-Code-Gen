#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <ctime>
#include <cctype>
#include <cassert>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <sstream>
using namespace std;
#define pb push_back
#define mp make_pair
typedef pair<int,int> pii;
typedef long long ll;
typedef unsigned long long ull;
const int maxn=2e5+5;
int n,m,h,w,sr,sc;
char s[maxn],t[maxn];
bool f[maxn][4];
int main(){
	scanf("%d%d%d",&h,&w,&n);
	scanf("%d%d%s%s",&sr,&sc,s,t);
	for(int i=0;i<n;i++){
		if(s[i]=='L'){
			f[i][0]=true;
			if(sc-1<=0) break;
			sc--;
		}
		else if(s[i]=='R'){
			f[i][1]=true;
			if(sc+1>w) break;
			sc++;
		}
		else if(s[i]=='U'){
			f[i][2]=true;
			if(sr-1<=0) break;
			sr--;
		}
		else if(s[i]=='D'){
			f[i][3]=true;
			if(sr+1>h) break;
			sr++;
		}
		if(i<n-1){
			if(t[i]=='L'){
				if(sc-1<=0){
					printf("NO\n");
					return 0;
				}
				sc--;
			}
			else if(t[i]=='R'){
				if(sc+1>w){
					printf("NO\n");
					return 0;
				}
				sc++;
			}
			else if(t[i]=='U'){
				if(sr-1<=0){
					printf("NO\n");
					return 0;
				}
				sr--;
			}
			else if(t[i]=='D'){
				if(sr+1>h){
					printf("NO\n");
					return 0;
				}
				sr++;
			}
		}
	}
	for(int i=n-1;i>=0;i--){
		if(f[i][0]&&sc==1) break;
		if(f[i][1]&&sc==w) break;
		if(f[i][2]&&sr==1) break;
		if(f[i][3]&&sr==h) break;
	}
	printf("YES\n");
	return 0;
}
