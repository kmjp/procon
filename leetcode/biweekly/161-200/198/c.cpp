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

ll F[3][1010];
ll T[3][1010];

class Solution {
public:
    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
		int N=events.size();
		int i,j,x,y;
		FOR(i,3) F[i][1]=events[0][i];
		for(i=1;i<N;i++) {
			ll ma[3];
			FOR(x,3) {
				ma[x]=-1LL<<60;
				for(y=1;y<=i;y++) ma[x]=max(ma[x],F[x][y]);
			}
			FOR(x,3) {
				for(y=1;y<=i+1;y++) FOR(y,i+2) T[x][y]=-1LL<<60;
				for(y=1;y<=i;y++) {
					T[x][y+1]=max(T[x][y+1],F[x][y]+events[i][x]-1LL*decay[x]*y);
				}
				FOR(y,3) if(x!=y) T[x][1]=max(T[x][1],ma[y]+events[i][x]-transitionCost[y][x]);
			}
			swap(F,T);
		}
		ll ret=-1LL<<60;
		FOR(i,3) for(j=1;j<=N;j++) ret=max(ret,F[i][j]);
		return ret;
		
		
		
		
        
    }
};
