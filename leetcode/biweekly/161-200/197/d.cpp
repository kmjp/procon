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


bitset<1024> L[55][55],R[55][55];

class Solution {
public:
    int longestMirrorSubsequence(vector<int>& nums) {
		int N=nums.size();
		L[0][0][0]=1;
		int i,j,x;
		FOR(i,N) {
			FOR(j,i+2) L[i+1][j].reset();
			FOR(j,i+1) {
				L[i+1][j]|=L[i][j];
				L[i+1][j+1]|=L[i][j]<<(nums[i]+20);
			}
		}
		FOR(i,N+2) R[N+1][i].reset();
		R[N+1][0][0]=1;
		for(i=N;i>=1;i--) {
			FOR(j,N+2) R[i][j].reset();
			FOR(j,N+1) {
				R[i][j]|=R[i+1][j];
				R[i][j+1]|=R[i+1][j]<<(nums[i-1]+20);
			}
		}
		int ma=1;
		FOR(i,N) {
			FOR(j,N/2+1) FOR(x,1010) if(L[i+1][j][x]&&R[i+2][j][x]) ma=max(ma,2*j);
		}
		FOR(i,N-1) {
			FOR(j,N/2+1) FOR(x,1010) if(L[i+1][j][x]&&R[i+3][j][x]) ma=max(ma,2*j+1);
		}
        return ma;
    }
};
