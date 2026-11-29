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

template<class V, int ME> class BIT {
public:
	V bit[1<<ME];
	V operator()(int e) {if(e<0) return 0;V s=0;e++;while(e) s+=bit[e-1],e-=e&-e; return s;}
	void add(int e,V v) { e++; while(e<=1<<ME) bit[e-1]+=v,e+=e&-e;}
};
BIT<ll,20> sum,wsum;



class Solution {
public:
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) {
		int N=nums.size();
		int i;
		FOR(i,N) {
			sum.add(i,-sum(i));
			wsum.add(i,-wsum(i));
		}
		FOR(i,N) {
			sum.add(i,nums[i]);
			wsum.add(i,1LL*(i+1)*nums[i]);
		}
		
		vector<ll> ret;
		FORR(q,queries) {
			if(q[0]==1) {
				int x=q[1];
				sum.add(x,-nums[x]);
				wsum.add(x,-1LL*(x+1)*nums[x]);
				nums[x]=q[2];
				sum.add(x,nums[x]);
				wsum.add(x,1LL*(x+1)*nums[x]);
				
			}
			else {
				ll r=wsum(q[2])-wsum(q[1]-1)-(sum(q[2])-sum(q[1]-1))*(1LL*q[1]);
				ret.push_back(r);
				
			}
		}
		return ret;
        
    }
};
