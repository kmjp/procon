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
    int findMirrorException(vector<int>& nums) {
		set<int> S;
		FORR(a,nums) S.insert(a);
		FORR(v,S) {
			if(v>=100) {
				int x=1;
				if(!S.count(x)) {
					cout<<v<<" "<<x<<endl;
					return v;
				}
			}
			else if(v>=10) {
				int x=v/10+v%10*10;
				if(!S.count(x)) {
					cout<<v<<" "<<x<<endl;
					return v;
				}
			}
		}
		return -1;
        
    }
};
