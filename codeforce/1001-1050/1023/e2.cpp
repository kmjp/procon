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

ll comb2(ll a) {
	return a*(a-1)/2;
}
ll comb3(ll a) {
	return a*(a-1)*(a-2)/6;
}
int P[202020];
	

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>K;
		if(K>comb3(N)+1) {
			cout<<"No"<<endl;
			continue;
		}
		cout<<"Yes"<<endl;
		K=max(0LL,comb3(N)-K);
		int ma=N-1;
		for(i=N-1;i>0;i--) {
			while(comb2(ma)>K) ma--;
			K-=comb2(ma);
			cout<<i+1<<" "<<i+1-ma<<endl;
			if(ma>1) ma--;
		}
		assert(abs(K)<=1);
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
