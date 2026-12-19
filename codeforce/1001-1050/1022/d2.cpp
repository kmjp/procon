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

int T,N,K;
int A[55],B[55];

int ask(int id) {
	cout<<"? "<<id+1<<endl;
	cin>>id;
	return id;
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>K;
		FOR(i,K) A[i]=ask(i);
		FOR(i,K) B[(N-1-i)%K]=ask(N-1-i);
		
		if(2*K==N) {
			cout<<"! "<<K<<" "<<K<<endl;
			continue;
		}
		
		x=-1;
		FOR(i,K) if(A[i]!=B[i]) x=i;
		if(x==-1) {
			cout<<"! -1"<<endl;
			continue;
		}
		int L=x,R=x;
		while(R+K<N) R+=K;
		while(L+K<R) {
			int M=L+(R-L)/K/2*K;
			y=ask(M);
			if(y==A[x]) {
				L=M;
			}
			else {
				R=M;
			}
		}
		map<int,int> V;
		V[L]=1;
		V[R]=2;
		for(i=L+1;i<R;i++) {
			y=ask(i);
			k=0;
			if(y==A[i%K]) k|=1;
			if(y==B[i%K]) k|=2;
			if(i<K) k=1;
			if(i>=N-K) k=2;
			V[i]=k;
		}
		int fix=-1;
		for(i=L;i<R;i++) {
			if(V[i]==1&&V[i+1]==2) {
				fix=i+1;
				break;
			}
		}
		
		if(fix==-1) {
			cout<<"! -1"<<endl;
		}
		else {
			cout<<"! "<<fix<<" "<<(N-fix)<<endl;
		}
		
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
