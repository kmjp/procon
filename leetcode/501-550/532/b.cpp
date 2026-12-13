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


class Solution {
public:
    long long countPairs(vector<int>& nums, int d) {
		FORR(a,nums) {
			int x=0;
			while(a) x+=a%10,a/=10;
			a=x;
		}
		map<int,int> num;
		ll ret=0;
		int i,N=nums.size();
		FOR(i,N) {
			ret+=num[nums[i]];
			if(i-(d-1)>=0) num[nums[i-(d-1)]]++;
		}
		return ret;
		
        
    }
};
