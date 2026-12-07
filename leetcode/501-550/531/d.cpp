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
    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {
		map<vector<int>,int> C;
        priority_queue<pair<int,vector<int>>> Q;
        C[nums]=0;
        Q.push({0,nums});
        int N=nums.size();
        while(Q.size()) {
			int co=-Q.top().first;
			vector<int> cur=Q.top().second;
			Q.pop();
			if(C[cur]!=co) continue;
			int i;
			FOR(i,N) if(cur[i]!=i) break;
			if(i==N) return co;
			
			
			FOR(i,pre.size()) {
				reverse(cur.begin(),cur.begin()+pre[i]);
				if(C.count(cur)==0||C[cur]>co+cost[i]) {
					C[cur]=co+cost[i];
					Q.push({-C[cur],cur});
				}
				reverse(cur.begin(),cur.begin()+pre[i]);
			}
			
		}
        return -1;
        
    }
};
