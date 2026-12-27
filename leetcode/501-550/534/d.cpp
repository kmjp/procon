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

template<class V, int ME> class BIT_r {
public:
	V bit[2][1<<ME];
	BIT_r(){clear();};
	void clear() {ZERO(bit);};
	
	void update(int entry, V val0, V val1) {
		entry++;
		while(entry <= 1<<ME) bit[0][entry-1]+=val0, bit[1][entry-1] += val1, entry += entry & -entry;
	}
	V total(int entry) {
		if(entry<0) return 0;
		int e=entry++;
		V v0=0,v1=0;
		while(entry>0) v0+=bit[0][entry-1], v1+=bit[1][entry-1], entry -= entry & -entry;
		return e*v0+v1;
	}
	void add(int L, int R, V val) { // add val to L<=x<=R
		update(L,val,-val*(L-1));
		update(R+1,-val,val*R);
	}
	int lower_bound(V val) { //’P’²‘‰Á‚ÌŽž‚Ì‚ÝŽg‚¦‚é
		V v0=0,v1=0; int i,ent=0;
		for(i=ME-1;i>=0;i--) {
			if((ent+(1<<i)-1)*(v0+bit[0][ent+(1<<i)-1])+(v1+bit[1][ent+(1<<i)-1])<val) {
				v0+=bit[0][ent+(1<<i)-1];
				v1+=bit[1][ent+(1<<i)-1];
				ent+=(1<<i);
			}
		}
		return ent;
	}
};
BIT_r<ll,20> bt;


vector<int> cand[101010];

class Solution {
public:
    vector<long long> countSubarrays(vector<int>& nums, vector<vector<int>>& queries) {
		int N=nums.size();
		int i;
		FOR(i,N) {
			cand[i].clear();
			bt.add(i,i,-bt.total(i));
		}
			
		vector<ll> ret(queries.size());
		FOR(i,queries.size()) {
			cand[queries[i][1]].push_back(i);
		}
		vector<array<int,3>> F,T;
		FOR(i,N) {
			T.clear();
			T.push_back({nums[i],nums[i],1});
			FORR(a,F) {
				int g=__gcd(a[0],nums[i]);
				int an=a[1]&nums[i];
				int c=a[2];
				if(T.back()[0]==g&&T.back()[1]==an) {
					T.back()[2]+=c;
				}
				else {
					T.push_back({g,an,c});
				}
			}
			F.clear();
			int cur=i+1;
			FORR(v,T) {
				if(v[0]==v[1]) {
					bt.add(cur-v[2],cur-1,1);
				}
				cur-=v[2];
			}
			FORR(c,cand[i]) {
				ret[c]=bt.total(i)-bt.total(queries[c][0]-1);
			}
			
			F=T;
			
		}
        
        
        return ret;
    }
};
