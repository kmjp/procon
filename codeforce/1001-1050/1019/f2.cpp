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

int T,N,K;
int A[101010];

int pre[17][101010];

template<class V,int NV> class SegTree_2 {
public:
	vector<V> val;
	SegTree_2(){val.resize(NV*2);};
	
	V getval(int k) {
		int e=k+NV;
		V ret=0;
		while(e>=1) ret=max(ret,val[e]), e/=2;
		return ret;
	}
	
	void update(int x,int y, V v,int l=0,int r=NV,int k=1) {
		if(l>=r) return;
		if(x<=l && r<=y) val[k]=max(val[k],v);
		else if(l < y && x < r) {
			update(x,y,v,l,(l+r)/2,k*2);
			update(x,y,v,(l+r)/2,r,k*2+1);
		}
	}
	void update0(int k) {
		int e=k+NV;
		while(e>=1) val[e]=0, e/=2;
	}
};
SegTree_2<int,1<<20> st;

int hoge(int L,int R) {
	if(L<0||L>R) return -1;
	if(L==R) return A[L];
	int ret=0;
	int i;
	FOR(i,K) {
		int add=1<<i;
		if(pre[i][R]<L && L%2==R%2) add=0;
		if(pre[i][R]==L && L%2!=R%2) add=0;
		if(pre[i][R]>L && pre[i][R]%2==R%2) add=0;
		ret+=add;
	}
	return ret;
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	
	cin>>T;
	while(T--) {
		cin>>N>>K;
		FOR(i,N) {
			cin>>A[i];
			st.update0(i);
		}
		FOR(j,17) {
			x=-1;
			FOR(i,N) {
				if(A[i]&(1<<j)) x=i;
				pre[j][i]=x;
			}
		}
		FOR(i,N) {
			st.update(i,i+1,A[i]);
			st.update(0,i+1,hoge(0,i));
			FOR(j,K) {
				for(x=pre[j][i]-2;x<=pre[j][i]+2;x++) {
					y=hoge(x,i);
					if(y>=0) st.update(x,i+1,y);
				}
			}
		}
		FOR(i,N) cout<<st.getval(i)<<" ";
		cout<<endl;
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
