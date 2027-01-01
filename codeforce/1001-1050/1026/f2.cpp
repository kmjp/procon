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
ll A[1<<20];
unordered_set<ll> V;

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N;
		ll ret=0;
		ll ma=0;
		V.clear();
		FOR(i,N) {
			cin>>A[i];
			
			if(ma==0) {
				V.insert(A[i]);
				ma=A[i];
				cout<<ret<<" ";
				continue;
			}
			
			if(V.count(A[i])) {
				cout<<ret<<" ";
				continue;
			}
			
			ret=max(ret,A[i]%ma+ma%A[i]);
			if(A[i]<ma) {
				;
			}
			else if(A[i]<2*ma) {
				ma=A[i];
			}
			else {
				ma=A[i];
				FORR(v,V) ret=max(ret,ma%v+v%ma);
			}
			V.insert(A[i]);
			cout<<ret<<" ";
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
