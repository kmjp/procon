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
ll H[1010][1010];
ll A[1010],B[1010];

ll dp[2][1010];

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N;
		FOR(y,N) FOR(x,N) cin>>H[y][x];
		FOR(i,N) cin>>A[i];
		FOR(i,N) cin>>B[i];
		
		dp[0][0]=0;
		dp[1][0]=A[0];
		FOR(y,N-1) {
			dp[0][y+1]=dp[1][y+1]=1LL<<60;
			int C[3]={};
			FOR(x,N) {
				if(H[y][x]==H[y+1][x]) C[1]++;
				if(H[y][x]+1==H[y+1][x]) C[0]++;
				if(H[y][x]==H[y+1][x]+1) C[2]++;
			}
			if(C[1]==0) {
				chmin(dp[0][y+1],dp[0][y]);
				chmin(dp[1][y+1],dp[1][y]+A[y+1]);
			}
			if(C[0]==0) {
				chmin(dp[0][y+1],dp[1][y]);
			}
			if(C[2]==0) {
				chmin(dp[1][y+1],dp[0][y]+A[y+1]);
			}
				
			
		}
		ll sum=min(dp[0][N-1],dp[1][N-1]);
		dp[0][0]=0;
		dp[1][0]=B[0];
		FOR(x,N-1) {
			dp[0][x+1]=dp[1][x+1]=1LL<<60;
			int C[3]={};
			FOR(y,N) {
				if(H[y][x]==H[y][x+1]) C[1]++;
				if(H[y][x]+1==H[y][x+1]) C[0]++;
				if(H[y][x]==H[y][x+1]+1) C[2]++;
			}
			if(C[1]==0) {
				chmin(dp[0][x+1],dp[0][x]);
				chmin(dp[1][x+1],dp[1][x]+B[x+1]);
			}
			if(C[0]==0) {
				chmin(dp[0][x+1],dp[1][x]);
			}
			if(C[2]==0) {
				chmin(dp[1][x+1],dp[0][x]+B[x+1]);
			}
				
			
		}
		sum+=min(dp[0][N-1],dp[1][N-1]);
		if(sum>1LL<<50) sum=-1;
		cout<<sum<<endl;
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
