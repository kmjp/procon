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

int N,M,K;
int A[404040];
vector<int> E[404040][30];
int dp[202020][30];
void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>N>>M>>K;
	FOR(i,N) {
		cin>>A[i];
	}
	FOR(i,M) {
		cin>>x>>y>>k;
		x--,y--;
		FOR(j,30) if(k&(1<<j)) E[x][j].push_back(y);
	}
	FOR(i,30) {
		queue<int> Q;
		FOR(j,N) {
			if(A[j]&(1<<i)) {
				dp[j][i]=0;
				Q.push(j);
			}
			else {
				dp[j][i]=1<<30;
			}
		}
		while(Q.size()) {
			x=Q.front();
			Q.pop();
			FORR(e,E[x][i]) if(chmin(dp[e][i],dp[x][i]+1)) Q.push(e);
		}
	}
	int Q;
	cin>>Q;
	while(Q--) {
		cin>>x>>y;
		x--;
		int ret=0;
		for(i=29;i>=0;i--) {
			if(dp[x][i]<=y) {
				ret+=1<<i;
				y-=dp[x][i];
			}
		}
		cout<<ret<<endl;
	}
	
	
	
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
