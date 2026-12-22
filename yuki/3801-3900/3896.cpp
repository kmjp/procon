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

int N,K;
ll A[202020],C[202020],AS[202020],CS[202020];
ll D[202020],S[202020];
ll dp[202020][31];

template<typename V> struct ConvexHull {
	deque<pair<V,V>> Q;
	V calc(pair<V,V> p, V x) {
		return p.first*x+p.second;
	}
	int dodo(pair<V,V> A,pair<V,V> B, pair<V,V> C) { // max or min
		return ((__int128)(A.second-C.second)*(B.first-A.first)<=(__int128)(A.second-B.second)*(C.first-A.first));
	}
	void add(V a, V b) { // add ax+b
		Q.push_back({a,b});
		int v;
		while((v=Q.size())>=3 && dodo(Q[v-3],Q[v-2],Q[v-1]))
			Q[v-2]=Q[v-1], Q.pop_back();
	}
	V query(V x) {
		int L=-1,R=Q.size()-1;
		while(R-L>1) {
			int M=(L+R)/2;
			(((calc(Q[M],x)>=calc(Q[M+1],x)))?L:R)=M;
		}
		return calc(Q[R],x);
	}
};


void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>N>>K;
	FOR(i,N) {
		cin>>A[i];
		AS[i+1]=AS[i]+A[i];
	}
	FOR(i,N) {
		cin>>C[i];
		CS[i+1]=CS[i]+C[i];
	}
	FOR(i,N) {
		cin>>D[i+1];
		S[i+1]=S[i]+(1+AS[i])*C[i];
		dp[i+1][0]=S[i+1];
	}
	FOR(k,K) {
		ConvexHull<ll> ch;
		for(i=1;i<=N;i++) {
			if(ch.Q.empty()) {
				dp[i][k+1]=1LL<<60;
			}
			else {
				dp[i][k+1]=S[i]+ch.query(CS[i]);
			}
			if(dp[i][k]<1LL<<59) ch.add(-AS[i],dp[i][k]+D[i]-S[i]+AS[i]*CS[i]);
		}
	}
	ll ret=1LL<<60;
	FOR(k,K+1) ret=min(ret,dp[N][k]);
	cout<<ret<<endl;
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
