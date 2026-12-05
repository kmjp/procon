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

int N;
int A[505][505];
vector<pair<int,int>> E[505][505];
int dp[505][505];
void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>N;
	FOR(y,N) FOR(x,N) {
		cin>>A[y][x];
		dp[y][x]=1<<30;
	}
	FOR(y,N) FOR(x,N) {
		if((y+x)%2==0) {
			if(y&&A[y-1][x]<A[y][x]) E[y][x].push_back({y-1,x});
			if(y+1<N&&A[y+1][x]<A[y][x]) E[y][x].push_back({y+1,x});
			if(x&&A[y][x-1]<A[y][x]) E[y][x].push_back({y,x-1});
			if(x+1<N&&A[y][x+1]<A[y][x]) E[y][x].push_back({y,x+1});
		}
		else {
			if(y&&A[y-1][x]>A[y][x]) E[y][x].push_back({y-1,x});
			if(y+1<N&&A[y+1][x]>A[y][x]) E[y][x].push_back({y+1,x});
			if(x&&A[y][x-1]>A[y][x]) E[y][x].push_back({y,x-1});
			if(x+1<N&&A[y][x+1]>A[y][x]) E[y][x].push_back({y,x+1});
		}
	}
	dp[0][0]=1;
	queue<pair<int,int>> Q;
	Q.push({0,0});
	while(Q.size()) {
		y=Q.front().first;
		x=Q.front().second;
		Q.pop();
		if(y==N-1&&x==N-1) {
			cout<<dp[y][x]<<endl;
			return;
		}
		FORR2(y2,x2,E[y][x]) if(chmin(dp[y2][x2],dp[y][x]+1)) Q.push({y2,x2});
	}
	cout<<-1<<endl;
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
