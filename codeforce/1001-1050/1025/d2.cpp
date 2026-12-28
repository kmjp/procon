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

int T,N,M,L;
vector<int> E[202020];
ll dp[202020][2];

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>M>>L;
		FOR(i,N) E[i].clear();
		ll sum=0;
		vector<ll> A;
		FOR(i,L) {
			cin>>x;
			if(x%2==0) sum+=x;
			else A.push_back(x);
		}
		sort(ALL(A));
		reverse(ALL(A));
		ll X[2]={sum,-1};
		FOR(i,A.size()) {
			sum+=A[i];
			X[sum%2]=sum;
		}
		
		FOR(i,M) {
			cin>>x>>y;
			E[x-1].push_back(y-1);
			E[y-1].push_back(x-1);
		}
		FOR(i,N) dp[i][0]=dp[i][1]=1LL<<60;
		dp[0][0]=0;
		queue<int> Q;
		Q.push(0);
		while(Q.size()) {
			int cur=Q.front()/2;
			int id=Q.front()%2;
			Q.pop();
			FORR(e,E[cur]) if(chmin(dp[e][id^1],dp[cur][id]+1)) Q.push(e*2+(id^1));
		}
		
		FOR(i,N) {
			cout<<(dp[i][0]<=X[0]||dp[i][1]<=X[1]);
		}
		cout<<endl;
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
