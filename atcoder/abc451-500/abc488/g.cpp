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

ll T,N,A;
const ll mo=998244353;

ll issq(ll V) {
	if(V<0) return -1;
	ll a=sqrt(V);
	if(a*a==V) return a;
	if((a-1)*(a-1)==V) return a-1;
	if((a+1)*(a+1)==V) return a+1;
	return -1;
}


template<class V> V floor_sum(V N,V M,V A,V B) {
	// sum(i=0...N-1) floor((A*i+B)/M)
	if(A<0) return floor_sum(N,M,-A,B+(N-1)*A); //A‚ª•‰‚Ìê‡ŒX‚«‚ð‹t‚É‚·‚é
	
	V ret=0;
	if(B>=M) ret+=N*(B/M), B%=M;
	if(A>=M) ret+=N*(N-1)/2*(A/M), A%=M;
	
	V Y=(A*N+B)/M;
	if(Y==0) return ret;
	//floor(Y/M)‚É’B‚·‚éX
	V X=Y*M-B;
	//X‚Ì‰E‘¤‚ÍYŒÂ‚¸‚Â
	ret+=(N-(X+A-1)/A)*Y;
	// 90“x‰ñ“]AY=N‚Ìƒ‰ƒCƒ“‚Í–³Ž‹‚·‚é
	ret+=floor_sum(Y,A,M,(A-X%A)%A);
	return ret%mo;
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>A;
		
		ll r=issq(A);
		if(r>=0) {
			ll ret=r*(N*(N+1)/2%mo)%mo;
			cout<<ret<<endl;
			continue;
		}
		
		__int128 p0=sqrt(A),q0=1,p1=p0+1,q1=1;
		int step=0;
		while(q0+q1<=N) {
			step++;
			
			__int128 p2=(p0*100+p1);
			__int128 q2=(q0*100+q1);
			if(A*q2*q2<=p2*p2) {
				p1=p2;
				q1=q2;
				continue;
			}
			p2=(p1*100+p0);
			q2=(q1*100+q0);
			if(A*q2*q2>=p2*p2) {
				p0=p2;
				q0=q2;
				continue;
			}
			
			
			p2=(p0+p1);
			q2=(q0+q1);
			
			if(q2*q2<=p2*p2/A) {
				p1=p2;
				q1=q2;
			}
			else {
				p0=p2;
				q0=q2;
			}
		}
		__int128 p2=(p0+p1);
		__int128 q2=(q0+q1);
		__int128 ret=floor_sum<__int128>(N+1,q2,p2,0);
		cout<<(ll)(ret%mo)<<endl;
		
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
