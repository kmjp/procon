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


ll F[102],T[102];
const ll mo=1000000007;
class Solution {
public:
    int countGoodArrays(vector<int>& nums) {
		ZERO(F);
		ZERO(T);
		int i,j;
		FOR(i,nums[0]) F[i]=1;
		for(i=1;i<nums.size();i++) {
			ZERO(T);
			for(j=0;j<nums[i];j++) {
				ll sum=F[j]+F[j+1];
				if(j) sum+=F[j-1];
				T[j]=sum%mo;
			}
			swap(F,T);
		}
		ll ret=0;
		FOR(i,101) ret+=F[i];
		return ret%mo;
        
    }
};
