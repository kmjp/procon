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
string S;
ll A[202020];

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>K>>S;
		FOR(i,N) cin>>A[i];
		ll cur=0;
		ll mi=0,ma=0;
		FOR(i,N) {
			if(S[i]=='1') {
				cur+=A[i];
				ma=max(ma,cur-mi);
				mi=min(mi,cur);
			}
			else {
				cur=mi=0;
			}
		}
		if(ma>K) {
			cout<<"No"<<endl;
			continue;
		}
		else if(ma<K) {
			FOR(i,N) if(S[i]=='0') break;
			if(i<N) {
				x=i;
				ll cur=0,ma=0;
				for(j=i+1;j<N;j++) {
					if(S[j]=='0') break;
					cur+=A[j];
					ma=max(ma,cur);
				}
				cur=0,mi=0;
				for(j=i-1;j>=0;j--) {
					if(S[j]=='0') break;
					cur-=A[j];
					mi=min(mi,cur);
				}
				A[i]=K-(ma-mi);
				S[i]='1';
				FOR(i,N) if(S[i]=='0') A[i]=-(1LL<<59);
			}
			else {
				cout<<"No"<<endl;
				continue;
			}
		}
		else {
			FOR(i,N) if(S[i]=='0') A[i]=-(1LL<<59);
		}
		cout<<"Yes"<<endl;
		FOR(i,N) cout<<A[i]<<" ";
		cout<<endl;
			
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
