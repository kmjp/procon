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
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        vector<vector<int>> dp=grid;
        int H=dp.size(),W=dp[0].size();
        int x,y,i;
        queue<pair<int,int>> Q;
        FOR(y,H) FOR(x,W) {
			dp[y][x]=1<<20;
			int ok=0;
			if(y==0&&(grid[y][x]&1)) ok=1;
			if(y==H-1&&(grid[y][x]&4)) ok=1;
			if(x==0&&(grid[y][x]&8)) ok=1;
			if(x==W-1&&(grid[y][x]&2)) ok=1;
			if(ok) {
				dp[y][x]=1;
				Q.push({y,x});
			}
		}
		while(Q.size()) {
			int cy=Q.front().first;
			int cx=Q.front().second;
			Q.pop();
			if(target[0]==cy&&target[1]==cx) {
				return dp[cy][cx];
			}
			int dy[4]={-1,0,1,0};
			int dx[4]={0,1,0,-1};
			FOR(i,4) if(grid[cy][cx]&(1<<i)) {
				int ty=cy+dy[i];
				int tx=cx+dx[i];
				if(ty>=0&&ty<H&&tx>=0&&tx<W&&chmin(dp[ty][tx],dp[cy][cx]+1)) Q.push({ty,tx});
				
			}
			
		}
		return -1;
		
    }
};
