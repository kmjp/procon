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


vector<string> split(const string &str, char delim=' '){
	vector<string> res;
	size_t current = 0, found;
	while((found = str.find_first_of(delim, current)) != string::npos){
		res.push_back(string(str, current, found - current));
		current = found + 1;
	}
	res.push_back(string(str, current, str.size() - current));
	return res;
}

class Solution {
public:
    string decryptMessage(string s) {
		auto p=split(s);
		string ret;
		FORR(s,p) {
			ll num=0;
			int i;
			FOR(i,s.size()) if(s[i]=='#') {
				int pos=i;
				i++;
				while(i<s.size()) num=num*10+s[i]-'0', i++;
				s.resize(pos);
				break;
			}
			num%=26;
			FOR(i,num%26) {
				FORR(c,s) {
					if(c=='a') c='z';
					else c--;
				}
			}
			ret+=s+" ";
			
		}
		ret.pop_back();
		return ret;
        
    }
};
