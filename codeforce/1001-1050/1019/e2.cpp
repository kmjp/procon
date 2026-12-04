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
ll N,K;
ll A[202020];


vector<array<int,3>> ret;
void go(int a,int b,int v) {
	if(v==0) return;
	assert(A[a]+A[b]==K);
	assert(A[a]>=0&&A[b]>=0);
	assert(v<=A[a]&&v>=-A[b]);
	assert(a!=b);
	ret.push_back({a+1,b+1,v});
	A[a]-=v;
	A[b]+=v;
	assert(A[a]>=0&&A[b]>=0);
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>K;
		FOR(i,N) cin>>A[i];
		FOR(i,N-1) if(A[i]>A[i+1]) break;
		if(i==N-1) {
			cout<<0<<endl;
			continue;
		}
		ret.clear();
		map<int,int> M;
		x=y=-1;
		int zero=-1,full=-1;
		FOR(i,N) {
			if(M.count(K-A[i])) {
				zero=M[K-A[i]];
				full=i;
			}
			M[A[i]]=i;
		}
		if(zero==-1) {
			cout<<-1<<endl;
			continue;
		}
		if(full!=N-1) {
			go(zero,full,A[zero]-(K-A[N-1]));
			full=N-1;
		}
		set<pair<int,int>> S;
		FOR(i,N) {
			if(i!=zero&&i!=full) S.insert({A[i],i});
		}
		for(i=N-2;i>=2;i--) {
			x=S.rbegin()->second;
			S.erase({A[x],x});
			if(x==i) continue;
			if(zero==i) {
				go(i,full,A[i]-(K-A[x]));
				go(x,i,A[x]-A[i]);
				swap(zero,x);
			}
			else if(zero!=i) {
				S.erase({A[i],i});
				go(zero,full,A[zero]-A[i]);
				go(i,full,A[i]-(K-A[x]));
				go(x,i,A[x]-A[i]);
				swap(zero,x);
				S.insert({A[x],x});
			}
		}
		
		if(zero==0) {
			go(zero,full,A[zero]);
		}
		else {
			go(1,full,A[1]-A[0]);
			go(0,full,A[0]);
		}
		
		FOR(i,N-1) assert(A[i]<=A[i+1]);
		cout<<ret.size()<<endl;
		FORR(a,ret) {
			cout<<a[0]<<" "<<a[1]<<" "<<a[2]<<endl;
		}
		
		
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
