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

ll A,B,K;
const ll mo=998244353;

ll modpow(ll a, ll n = mo-2) {
	ll r=1;a%=mo;
	while(n) r=r*((n%2)?a:1)%mo,a=a*a%mo,n>>=1;
	return r;
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>A>>B>>K;
	__int128 sa=0,sb=0;
	ll cur=0;
	FOR(i,A+10) {
		cur=(cur*10+9)%A;
		if(cur==0) {
			sa=i+1;
			break;
		}
	}
	if(i==A+10) {
		cout<<-1<<endl;
		return;
	}
	cur=0;
	FOR(i,B+10) {
		cur=(cur*10+9)%B;
		if(cur==0) {
			sb=i+1;
			break;
		}
	}
	if(i==B+10) sb=A*K+10;
	
	if(sa%sb==0) {
		cout<<-1<<endl;
		return;
	}
	ll ret=1LL<<61;
	for(i=60;i>=0;i--) {
		__int128 tmp=ret-(1LL<<i);
		__int128 lca=sa*sb/__gcd(sa,sb);
		__int128 na=tmp/sa-tmp/lca;
		if(na>=K) ret=tmp;
	}
	
	cout<<modpow(10,ret)-1<<endl;
	
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
