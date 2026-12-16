#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> pii;
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define rep(i,n) for(int i=0;i<(int)n;i++)
#define repr(i,n) for(int i=n-1;i>=0;i--)
#define FOR(i,m,n) for(int i=m;i<(int)n;i++)
#define RFOR(i,m,n) for(int i=n-1;i>=(int)m;i--)
#define fi first
#define se second
#define all(x) x.begin(),x.end()
#define rall(x) x.rbegin(),x.rend()
#define sz(x) ((int)x.size())
#define INF (ll)(1e18)
#define LINF (ll)(1e19)
#define EPS (1e-10)
#define MOD (ll)(1e9+7)
#define PI 3.141592653589793238462643383279502884197169399375105820974944592307816406286

template<class T>
bool chmax(T &a,const T &b){if(a<b){a=b;return true;}return false;}

template<class T>
bool chmin(T &a,const T &b){if(a>b){a=b;return true;}return false;}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int R,C,N;
    cin>>R>>C>>N;
    vector<vector<ll>> A(R,vector<ll>(C,-1));
    rep(i,N){
        int r,c;
        ll a;
        cin>>r>>c>>a;
        A[r-1][c-1]=a;
    }
    vector<ll> X(R),Y(C);
    rep(i,R){
        rep(j,C){
            if(A[i][j]!=-1){
                if((i+j)%2==0){
                    X[i]=A[i][j]-Y[j];
                }else{
                    Y[j]=A[i][j]-X[i];
                }
            }
        }
    }
    rep(i,R){
        rep(j,C){
            if(A[i][j]==-1){
                if((i+j)%2==0){
                    A[i][j]=X[i]+Y[j];
                }else{
                    A[i][j]=X[i]-Y[j];
                }
                if(A[i][j]<0){
                    cout<<"No"<<endl;
                    return 0;
                }
            }
        }
    }
    rep(i,R-1){
        rep(j,C-1){
            if(A[i][j]+A[i+1][j+1]!=A[i][j+1]+A[i+1][j]){
                cout<<"No"<<endl;
                return 0;
            }
        }
    }
    cout<<"Yes"<<endl;
    return 0;
}
