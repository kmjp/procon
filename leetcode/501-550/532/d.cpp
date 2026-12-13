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


int L[101010];
int R[101010];
int ret[26][26];
class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries) {
		int i,x,y,N=s.size();
		FOR(i,N) {
			L[i]=1<<(s[i]-'a');
			if(i) L[i]|=L[i-1];
		}
		for(i=N-1;i>=0;i--) {
			R[i]=1<<(s[i]-'a');
			if(i+1<N) R[i]|=R[i+1];
		}
		ZERO(ret);
		FOR(x,26) for(y=x;y<26;y++) {
			ret[x][y]=-1;
			FOR(i,N-1) {
				int a=(L[i]&((1<<(y+1))-1))>>x;
				int b=(R[i+1]&((1<<(y+1))-1))>>x;
				if(__builtin_popcount(a)==__builtin_popcount(b)) {
					ret[x][y]=i;
					break;
				}
			}
		}
		vector<int> r;
		FORR(v,queries) {
			r.push_back(ret[v[0]-'a'][v[1]-'a']);
		}
		return r;
		
        
    }
};
