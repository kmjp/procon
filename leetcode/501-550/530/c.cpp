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


ll pre[101010];
ll suf[101010];

class Solution {
public:
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
		int N=positions.size();
		int i,x;
		ll ret=0;
		FOR(i,N) {
			pre[i]=revenue[i];
			if(i) pre[i]=max(pre[i],pre[i-1]);
			x=lower_bound(ALL(positions),positions[i]-gap+1)-positions.begin();
			if(x) pre[i]=max(pre[i],pre[x-1]+revenue[i]);
			ret=max(ret,pre[i]);
		}
		for(i=N-1;i>=0;i--) {
			suf[i]=revenue[i];
			if(i+1<N) suf[i]=max(suf[i],suf[i+1]);
			x=lower_bound(ALL(positions),positions[i]+gap)-positions.begin();
			if(x<N) suf[i]=max(suf[i],suf[x]+revenue[i]);
		}
		FOR(i,N) {
			ll tot=1LL*revenue[i]*boost;
			x=lower_bound(ALL(positions),positions[i]-2*gap+1)-positions.begin();
			if(x) tot+=pre[x-1];
			x=lower_bound(ALL(positions),positions[i]+2*gap)-positions.begin();
			if(x<N) tot+=suf[x];
			ret=max(ret,tot);
		}
		return ret;
		
		
		
        
    }
};
