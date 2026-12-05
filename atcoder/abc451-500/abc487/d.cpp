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

int N,M;
vector<pair<int,int>> A,B;

void check(int y1,int x1,int y2,int x2) {
	vector<pair<int,int>> C;
	FORR2(y,x,A) {
		C.push_back({y+y1,x+x1});
		C.push_back({y+y2,x+x2});
	}
	sort(ALL(C));
	C.erase(unique(ALL(C)),C.end());
	if(B==C) {
		cout<<2<<endl;
		cout<<y1<<" "<<x1<<endl;
		cout<<y2<<" "<<x2<<endl;
		exit(0);
	}
	
}


void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>N>>M;
	int amiy=1<<30,amay=-1;
	int bmiy=1<<30,bmay=-1;
	vector<int> AX[2],BX[2];
	
	FOR(i,N) {
		cin>>y>>x;
		A.push_back({y,x});
		if(y<amiy) {
			amiy=y;
			AX[0].clear();
		}
		if(y==amiy) AX[0].push_back(x);
		if(y>amay) {
			amay=y;
			AX[1].clear();
		}
		if(y==amay) AX[1].push_back(x);
	}
	FOR(i,M) {
		cin>>y>>x;
		B.push_back({y,x});
		if(y<bmiy) {
			bmiy=y;
			BX[0].clear();
		}
		if(y==bmiy) BX[0].push_back(x);
		if(y>bmay) {
			bmay=y;
			BX[1].clear();
		}
		if(y==bmay) BX[1].push_back(x);
	}
	sort(ALL(AX[0]));
	sort(ALL(AX[1]));
	sort(ALL(BX[0]));
	sort(ALL(BX[1]));
	sort(ALL(A));
	sort(ALL(B));
	
	check(bmiy-amiy,BX[0][0]-AX[0][0],bmay-amay,BX[1].back()-AX[1].back());
	check(bmiy-amiy,BX[1][0]-AX[1][0],bmay-amay,BX[0].back()-AX[0].back());
	cout<<-1<<endl;
	
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
