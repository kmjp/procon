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
    int candyDistribution(int numAdults, int numChildren) {
        numChildren++;
        int step=0;
        while(numChildren>0) {
			
			if(numAdults>=4&&numChildren>=8) {
				numAdults-=4;
				numChildren-=8;
			}
			else if(numAdults<4) {
				numChildren-=12-numAdults;
				numAdults=0;
			}
			else {
				numChildren=0;
			}
			if(numChildren<=0) return step;
			step+=5;
		}
		return -1;
		
    }
};

