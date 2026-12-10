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
int A[18];
int B[18];
ll numor[1<<18];
ll LCM[1<<18];

// vˆÈ‰º‚Ì‚¤‚¿Amask‚Ì‚¢‚¸‚ê‚©‚ÅŠ„‚ê‚é®”‚ÌŒÂ”‚ðnumor[mask]‚É“ü‚ê‚é
int get_numor(ll v) {
	int mask;
	int i;
	
	FOR(mask,1<<N) if(mask) {
		numor[mask]=v/LCM[mask];
		if((__builtin_popcount(mask)+1)%2) numor[mask]*=-1;
	}
	
	FOR(i,N) FOR(mask,1<<N) if(mask&(1<<i)) numor[mask]+=numor[mask^(1<<i)];
	
	
	FOR(mask,1<<N) if(mask) {
		ll sum=0;
		FOR(i,N) if(mask&(1<<i)) sum+=B[i];
		if(sum>numor[mask]) return 0;
	}
	return 1;
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>N;
	FOR(i,N) cin>>A[i]>>B[i];
	ll ret=1LL<<60;
	
	int mask;
	FOR(mask,1<<N) if(mask) {
		__int128 lcm=0;
		FOR(i,N) if(mask&(1<<i)) {
			if(lcm==0) {
				lcm=A[i];
			}
			else {
				lcm=lcm*A[i]/__gcd(lcm,(__int128)A[i]);
				if(lcm>1LL<<60) {
					lcm=1LL<<61;
					break;
				}
			}
		}
		LCM[mask]=lcm;
		
	}
	
	
	
	for(i=59;i>=0;i--) if(get_numor(ret-(1LL<<i))) ret-=1LL<<i;
	cout<<ret<<endl;
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
