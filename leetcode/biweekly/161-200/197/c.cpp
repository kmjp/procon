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
    vector<int> rearrangeArray(vector<int>& nums, long long k) {
		sort(ALL(nums));
		int i,N=nums.size();
		ll sum=0;
		FOR(i,N) {
			sum+=nums[i];
			if(sum==k) {
				if(i==N-1) {
					return {};
				}
				if(nums[0]!=nums.back()) {
					reverse(nums.begin(),nums.begin()+i+1);
					swap(nums[i],nums.back());
					return nums;
				}
				else {
					return {};
				}
			}
		}
		return nums;
        
    }
};
