#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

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

int TT,N;
string S,T;


int gf2_rank(vector<vector<int>>& A) { /* input */
	int i,j,k;
	int H=A.size(),W=A[0].size();
	FOR(i,H) {
		int be=i,mi=W;
		for(j=i;j<H;j++) {
			FOR(k,W) if(A[j][k]) break;
			if(k<mi) be=j,mi=k;
		}
		if(mi>=W) break;
		swap(A[i],A[be]);
		
		FOR(j,H) if(i!=j&&A[j][mi]) {
			FOR(k,W) A[j][k] ^= A[i][k];
		}
	}
	return i;
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>TT;
	while(TT--) {
		cin>>N>>S>>T;
		x=N;
		while(x%2==0) x/=2;
		vector<vector<int>> A,B;
		vector<int> C,D;
		FOR(i,N) {
			C.push_back(S[i]-'0');
			D.push_back(T[i]-'0');
			if(C.size()==x) {
				A.push_back(C);
				C.clear();
				B.push_back(D);
				D.clear();
			}
		}
		A.resize(gf2_rank(A));
		B.resize(gf2_rank(B));
		
		if(A==B) {
			cout<<"Yes"<<endl;
		}
		else {
			cout<<"No"<<endl;
		}
		
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
