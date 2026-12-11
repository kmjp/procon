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

int T,N,Q;
int P[202020],re[202020],ret[202020];
int L[202020],R[202020],X[202020];
vector<int> ev[202020];

template<class V, int ME> class BIT {
public:
	V bit[1<<ME];
	V operator()(int e) {if(e<0) return 0;V s=0;e++;while(e) s+=bit[e-1],e-=e&-e; return s;}
	void add(int e,V v) { e++; while(e<=1<<ME) bit[e-1]+=v,e+=e&-e;}
};
BIT<int,20> mor,les;


void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>Q;
		FOR(i,N) {
			cin>>P[i];
			P[i]--;
			re[P[i]]=i;
			mor.add(i,1);
		}
		FOR(i,Q) {
			cin>>L[i]>>R[i]>>X[i];
			L[i]--,R[i]--,X[i]--;
			ev[X[i]].push_back(i);
		}
		FOR(i,N) {
			mor.add(re[i],-1);
			FORR(e,ev[i]) {
				int nm=N-1-i;;
				int nl=i;
				int needl=0,needm=0;
				int CL=L[e],CR=R[e];
				if(re[i]<CL||re[i]>CR) {
					ret[e]=-1;
					continue;
				}
				while(1) {
					int CM=(CL+CR)/2;
					
					if(P[CM]==i) break;
					if(re[i]<CM) {
						if(P[CM]>i) {
							nm--;
						}
						else {
							nl--;
							needm++;
						}
						CR=CM-1;
					}
					else if(re[i]>CM) {
						if(P[CM]<i) {
							nl--;
						}
						else {
							nm--;
							needl++;
						}
						CL=CM+1;
					}
				}
				if(needl>nl+needm||needm>nm+needl) {
					ret[e]=-1;
				}
				else {
					ret[e]=needl+needm+abs(needl-needm);
				}
				
			}
			ev[i].clear();
			
			les.add(re[i],1);
		}
		FOR(i,N) les.add(i,-1);
		
		FOR(i,Q) cout<<ret[i]<<" ";
		cout<<endl;
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
