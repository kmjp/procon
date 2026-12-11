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

int T,N,M,A[202020],B[202020];
int L[202020],R[202020];

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>M;
		FOR(i,N) cin>>A[i];
		FOR(i,M) cin>>B[i];
		x=0;
		FOR(i,N) {
			if(x<M&&A[i]>=B[x]) x++;
			L[i]=x;
		}
		x=0;
		for(i=N-1;i>=0;i--) {
			if(x<M&&A[i]>=B[M-1-x]) x++;
			R[i]=x;
		}
		if(L[N-1]==M) {
			cout<<0<<endl;
		}
		else {
			int ret=1<<30;
			if(L[N-1]==M-1) ret=min(ret,B[M-1]);
			if(R[0]==M-1) ret=min(ret,B[0]);
			FOR(i,N-1) if(L[i]+R[i+1]==M-1) ret=min(ret,B[L[i]]);
			if(ret==1<<30) ret=-1;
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
