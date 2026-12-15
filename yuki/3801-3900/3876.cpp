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
ll N,M,K;

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>M>>K;
		if(K>=62) {
			if(K==N) {
				cout<<1<<endl;
			}
			else {
				cout<<K+1<<endl;
			}
		}
		else if(N<=61&&M>=(1LL<<(N-1))-1) {
			cout<<K<<endl;
		}
		else {
			vector<ll> A;
			FOR(i,min(N,61LL)) {
				if(i==N-1) {
					A.push_back(1);
				}
				else {
					A.push_back(i+2);
				}
			}
			N=min(N,61LL);
			for(i=N-2;i>=0;i--) if(M&(1LL<<i)) swap(A[i],A[i+1]);
			cout<<A[K-1]<<endl;
			
			
		}
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
