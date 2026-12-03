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
int N;
int A[202020];
int ret[202020];
void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N;
		FOR(i,N) {
			cin>>A[i];
			if(A[i]==-1) A[i]=20;
			ret[i]=0;
		}
		int L=1,R=N;
		for(i=1;i<=19;i++) {
			FOR(j,N) {
				if(A[j]==i) {
					if(i%2) {
						ret[j]=R--;
					}
					else {
						ret[j]=L++;
					}
				}
				if(A[j]>i) break;
			}
			for(j=N-1;j>=0;j--) {
				if(A[j]==i) {
					if(i%2) {
						ret[j]=R--;
					}
					else {
						ret[j]=L++;
					}
				}
				if(A[j]>i) break;
			}
			FOR(j,N) if(A[j]==i&&ret[j]==0) {
				if(i%2) {
					ret[j]=R--;
				}
				else {
					ret[j]=L++;
				}
			}
		}
		FOR(j,N) if(A[j]==20) ret[j]=L;
		FOR(i,N) cout<<ret[i]<<" ";
		cout<<endl;
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
