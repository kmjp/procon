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

int T;
int N;
int D[202020],L[202020],R[202020];

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N;
		FOR(i,N) cin>>D[i+1];
		FOR(i,N) cin>>L[i+1]>>R[i+1];
		L[0]=R[0]=0;
		FOR(i,N) {
			if(D[i+1]==-1) {
				L[i+1]=max(L[i+1],L[i]);
				R[i+1]=min(R[i+1],R[i]+1);
			}
			if(D[i+1]==0) {
				L[i+1]=max(L[i+1],L[i]);
				R[i+1]=min(R[i+1],R[i]);
			}
			if(D[i+1]==1) {
				L[i+1]=max(L[i+1],L[i]+1);
				R[i+1]=min(R[i+1],R[i]+1);
			}
		}
		for(i=N-1;i>=0;i--) {
			if(D[i+1]==-1) {
				L[i]=max(L[i+1]-1,L[i]);
				R[i]=min(R[i+1],R[i]);
			}
			if(D[i+1]==0) {
				L[i]=max(L[i],L[i+1]);
				R[i]=min(R[i],R[i+1]);
			}
			if(D[i+1]==1) {
				L[i]=max(L[i+1]-1,L[i]);
				R[i]=min(R[i+1]-1,R[i]);
			}
		}
		FOR(i,N) if(L[i+1]>R[i+1]) break;
		if(i==N) {
			FOR(i,N) cout<<L[i+1]-L[i]<<" ";
			cout<<endl;
		}
		else {
			cout<<-1<<endl;
		}
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
