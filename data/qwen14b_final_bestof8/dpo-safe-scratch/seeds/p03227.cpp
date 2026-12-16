#include<set>
#include<map>
#include<queue>
#include<stack>
#include<ctime>
#include<bitset>
#include<string>
#include<vector>
#include<cctype>
#include<cmath>
#include<iomanip>
#include<cstring>
#include<algorithm>
#include<iostream>
using namespace std;
#define rep(i,a,b) for(int i = (a); i <= (b); i++)
#define per(i,a,b) for(int i = (a); i >= (b); i--)
#define mst(a,b) memset(a,b,sizeof(a));
#define clr(a) mst(a,0);
#define pb  push_back
#define mp  make_pair
#define first fi
#define second se
int dir[4][2] = {1,0,-1,0,0,1,0,-1};
typedef vector<int> VI;
typedef long long ll;
typedef pair<int,int> PII;
ll _gcd(ll a,ll b){return b?_gcd(b,a%b):a;}
const double PI = acos(-1);
//head
const int maxn = 1e5 + 11;
int a[maxn],b[maxn],ans = 0;
int main(int argc, char const *argv[]){
	

	string str; cin >> str;
	if(str.length() == 2){ 
		cout << str << '\n';
	}else{
		cout << str[2] << str[1] << str[0] << '\n';
	}
	return 0;
}










