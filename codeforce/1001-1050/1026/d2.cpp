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

int T,N,M;
ll B[202020];
ll L[202020],R[202020];
vector<pair<int,ll>> E[202020];

int ok(ll v) {
	int i;
	FOR(i,N) L[i]=1LL<<60,R[i]=-1;
	L[0]=R[0]=0;
	
	FOR(i,N) {
		R[i]+=B[i];
		R[i]=min(R[i],v);
		if(L[i]<=R[i]) {
			FORR2(t,w,E[i]) if(R[i]>=w&&w<=v) {
				L[t]=min(L[t],max(w,L[i]));
				R[t]=max(R[t],R[i]);
			}
		}
	}
	return L[N-1]<=R[N-1];
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>M;
		FOR(i,N) {
			cin>>B[i];
			E[i].clear();
		}
		FOR(i,M) {
			cin>>x>>y>>k;
			E[x-1].push_back({y-1,k});
		}
		
		if(ok(1LL<<60)==0) {
			cout<<-1<<endl;
		}
		else {
			ll ret=(1LL<<60)-1;
			for(i=59;i>=0;i--) if(ok(ret-(1LL<<i))) ret-=1LL<<i;
			cout<<ret<<endl;
		}
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
