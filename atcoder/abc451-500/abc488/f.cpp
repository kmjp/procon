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

int N;
int A[202020],B[202020];
vector<int> cand[404040];
const ll mo=998244353;

int num[2][404040];
ll P[404040];

ll modpow(ll a, ll n = mo-2) {
	ll r=1;a%=mo;
	while(n) r=r*((n%2)?a:1)%mo,a=a*a%mo,n>>=1;
	return r;
}


void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>N;
	map<pair<int,int>,int> V;
	FOR(i,N) {
		cin>>A[i]>>B[i];
		A[i]--;
		B[i]--;
		if(A[i]>B[i]) swap(A[i],B[i]);
		if(A[i]==B[i]) {
			num[1][A[i]]++;
		}
		else {
			num[0][A[i]]++;
			num[0][B[i]]++;
			V[{A[i],B[i]}]++;
		}
	}
	ll ret=0;
	ll ps=0;
	
	FOR(i,2*N) {
		ll p=0;
		if(num[1][i]) p=1;
		else p=(1-modpow(modpow(2),num[0][i])+mo)%mo;
		P[i]=p;
		(ret+=p+2*ps*p)%=mo;
		(ps+=p)%=mo;
	}
	FORR2(a,v,V) {
		x=a.first;
		y=a.second;
		if(num[1][x]==0&&num[1][y]==0) {
			(ret-=2*P[x]*P[y])%=mo;
			
			int a=num[0][x]-v;
			int b=num[0][y]-v;
			ll add=1;
			ret+=2*(1-(1-P[y])-(1-P[x]));
			
		}
		
	}
	ret=(ret%mo+mo)%mo;
	
	cout<<ret<<endl;
	
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
