#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

#undef _P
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

int nex[101010],pre[202020];

template<class V,int NV> class SegTree_ma {
public:
	vector<V> val;
	static V const def=0;
	V comp(V l,V r){ return max(l,r);};
	
	SegTree_ma(){val=vector<V>(NV*2,def);};
	V getval(int x,int y,int l=0,int r=NV,int k=1) { // x<=i<y
		if(r<=x || y<=l) return def;
		if(x<=l && r<=y) return val[k];
		return comp(getval(x,y,l,(l+r)/2,k*2),getval(x,y,(l+r)/2,r,k*2+1));
	}
	int find_first(int i,int v,int l=0,int r=NV,int k=1) { // iˆÈ~‚ÅvˆÈ~‚Ì‚à‚Ì‚Í‚ ‚é‚© ‘S—Ìˆæ‘ÎÛ‚È‚Ì‚Å’ˆÓ
		if(r<=i) return NV;
		if(val[k]<v) return NV;
		if(l+1==r) return l;
		int a=find_first(i,v,l,(l+r)/2,2*k);
		if(a==NV) a=find_first(i,v,(l+r)/2,r,2*k+1);
		return a;
	}
	int find_last(int i,int v,int l=0,int r=NV,int k=1) { // iˆÈ‘O‚ÅvˆÈ~‚Ì‚à‚Ì‚Í‚ ‚é‚© ‘S—Ìˆæ‘ÎÛ‚È‚Ì‚Å’ˆÓ
		if(i<l) return -1;
		if(val[k]<v) return -1;
		if(l+1==r) return l;
		int a=find_last(i,v,(l+r)/2,r,2*k+1);
		if(a==-1) a=find_last(i,v,l,(l+r)/2,2*k);
		return a;
	}
	
	void update(int entry, V v) {
		entry += NV;
		val[entry]=v;
		while(entry>1) entry>>=1, val[entry]=comp(val[entry*2],val[entry*2+1]);
	}
};
SegTree_ma<int,1<<17> st;

class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
		int i,N=nums.size();
        vector<int> V;
        FOR(i,N) nex[i]=N, pre[i]=-1;
        FOR(i,N) {
			st.update(i,nums[i]);
			while(V.size()&&nums[V.back()]>nums[i]) {
				nex[V.back()]=i;
				V.pop_back();
			}
			if(V.size()) pre[i]=V.back();
			V.push_back(i);
		}
		ll ret=0;
		FOR(i,N) {
			ll cand=1LL*(i-pre[i])*(nex[i]-i);
			ret+=cand;
			int x;
			for(int j=2*nums[i];j<=100000;j+=nums[i]) {
				int R=st.find_first(i,j);
				int L=st.find_last(i,j);
				ll hoge=1LL*(i-max(pre[i],L))*(min(nex[i],R)-i);
				if(hoge==cand) break;
				ret+=cand-hoge;
				
			}
			
		}
		FOR(i,N) st.update(i,0);
		return ret;
		
    }
};
