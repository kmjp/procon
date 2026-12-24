#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

#define _P(...) (void)printf(__VA_ARGS__)
#define FOR(x,to) for(x=0;x<(to);x++)
#define FORR(x,arr) for(auto& x:arr)
#define FORR2(x,y,arr) for(auto& [x,y]:arr)
#define ALL(a) (a.begin()),(a.end())
#define ZERO(a) memset(a,0,sizeof(a))
#define MINUS(a) memset(a,0xff,sizeof(a))
template<class T> bool chmax(T &a, const T &b) { if(a<b){a=b;return 1;}return 0;}
template<class T> bool chmin(T &a, const T &b) { if(a>b){a=b;return 1;}return 0;}
//-------------------------------------------------------

int T,N;
const int SZ=1<<18;
ll A[SZ];
ll dp[SZ][21];
int pre[SZ][21];

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N;
		ll mi=1<<30;
		FOR(i,N) {
			cin>>A[i];
			mi=min(mi,A[i]);
		}
		FOR(i,N+1) FOR(j,21) dp[i][j]=1LL<<60;
		FOR(j,21) pre[0][j]=-1;
		FOR(i,N) {
			FOR(j,21) pre[i+1][j]=pre[i][j];
			if(A[i]<=mi+20) pre[i+1][A[i]-mi]=i;
		}
		
		FOR(j,21) {
			x=pre[N][j];
			if(x!=-1) {
				dp[x][j]=min(dp[x][j],(N-1-x)*2+1LL*(N-x)*A[x]);
			}
		}
		
		
		ll ret=1LL<<60;
		for(i=N-1;i>0;i--) {
			ll cur=1LL<<60;
			FOR(j,21) {
				dp[i-1][j]=min(dp[i-1][j],dp[i][j]+1+mi+j);
				cur=min(cur,dp[i][j]);
			}
			FOR(j,21) {
				x=pre[i][j];
				if(x!=-1) {
					dp[x][j]=min(dp[x][j],cur+(i-1-x)*2+(i-x)*A[x]);
				}
			}
		}
		FOR(j,21) ret=min(ret,dp[0][j]);
		
		
		cout<<ret<<endl;
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
