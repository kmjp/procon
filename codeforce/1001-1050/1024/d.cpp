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

int T,N,A[202020];

template<class V,int NV> class SegTree_mi {
public:
	vector<V> val;
	static V const def=1<<30;
	V comp(V l,V r){ return min(l,r);};
	
	SegTree_mi(){val=vector<V>(NV*2,def);};
	V getval(int x,int y,int l=0,int r=NV,int k=1) { // x<=i<y
		if(r<=x || y<=l) return def;
		if(x<=l && r<=y) return val[k];
		return comp(getval(x,y,l,(l+r)/2,k*2),getval(x,y,(l+r)/2,r,k*2+1));
	}
	void update(int entry, V v) {
		entry += NV;
		val[entry]=v;
		while(entry>1) entry>>=1, val[entry]=comp(val[entry*2],val[entry*2+1]);
	}
};
template<class V,int NV> class SegTree_ma {
public:
	vector<V> val;
	static V const def=-(1<<30);
	V comp(V l,V r){ return max(l,r);};
	
	SegTree_ma(){val=vector<V>(NV*2,def);};
	V getval(int x,int y,int l=0,int r=NV,int k=1) { // x<=i<y
		if(r<=x || y<=l) return def;
		if(x<=l && r<=y) return val[k];
		return comp(getval(x,y,l,(l+r)/2,k*2),getval(x,y,(l+r)/2,r,k*2+1));
	}
	void update(int entry, V v) {
		entry += NV;
		val[entry]=v;
		while(entry>1) entry>>=1, val[entry]=comp(val[entry*2],val[entry*2+1]);
	}
};

SegTree_mi<int,1<<20> stmi;
SegTree_ma<int,1<<20> stma;
int re[202020];
int R[202020],L[202020];

vector<int> add[202020];

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N;
		FOR(i,N) {
			cin>>A[i];
		}
		R[N-1]=N-1;
		stmi.update(A[N-1],N-1);
		for(i=N-2;i>=0;i--) {
			if(A[i]<A[i+1]) {
				R[i]=min(R[i+1],stmi.getval(A[i]+1,A[i+1])-1);
			}
			else {
				R[i]=min(R[i+1],stmi.getval(A[i+1]+1,A[i])-1);
			}
			stmi.update(A[i],i);
		}
		L[0]=0;
		stma.update(A[0],0);
		for(i=1;i<N;i++) {
			if(A[i]<A[i-1]) {
				L[i]=max(L[i-1],stma.getval(A[i]+1,A[i-1])+1);
			}
			else {
				L[i]=max(L[i-1],stma.getval(A[i-1]+1,A[i])+1);
			}
			stma.update(A[i],i);
		}
		FOR(i,N) add[L[i]].push_back(R[i]);
		
		ll ret=0;
		int ma=-1;
		FOR(i,N) {
			stmi.update(i+1,1<<30);
			stma.update(i+1,-1<<30);
			FORR(a,add[i]) ma=max(ma,a);
			add[i].clear();
			if(ma>=i) ret+=ma-i+1;
		}
		cout<<ret<<endl;
		
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
