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


const int D=10000010;
char P[D+10];

int dp[1010];


class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        
		int i,j,N=nums.size();
        if(P[4]==0) {
			for(i=2;i<D;i++) if(P[i]==0) {
				for(ll j=1LL*i*i;j<D;j+=i) P[j]=1;
			}
			P[0]=P[1]=1;
		}
		
		int ma=0;
		FOR(i,N) {
			dp[i]=1;
			FOR(j,i) if(P[abs(nums[i]-nums[j])]==0) dp[i]=max(dp[i],dp[j]+1);
			ma=max(ma,dp[i]);
		}
		return ma;
        
    }
};
