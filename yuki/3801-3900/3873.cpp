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

int H,W;
int PY,PX,BY,BX,TY,TX;
string S[1010];

template<int um> class UF {
	public:
	vector<int> par,rank,cnt,G[um];
	UF() {par=rank=vector<int>(um,0); cnt=vector<int>(um,1); for(int i=0;i<um;i++) par[i]=i;}
	void reinit(int num=um) {int i; FOR(i,num) rank[i]=0,cnt[i]=1,par[i]=i;}
	int operator[](int x) {return (par[x]==x)?(x):(par[x] = operator[](par[x]));}
	int count(int x) { return cnt[operator[](x)];}
	int operator()(int x,int y) {
		if((x=operator[](x))==(y=operator[](y))) return x;
		cnt[y]=cnt[x]=cnt[x]+cnt[y];
		if(rank[x]>rank[y]) return par[x]=y;
		rank[x]+=rank[x]==rank[y]; return par[y]=x;
	}
};
UF<1<<20> uf;
int dp[1010][1010];
void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>H>>W;
	cin>>PY>>PX>>BY>>BX>>TY>>TX;
	PY--,PX--,TY--,TX--,BY--,BX--;
	FOR(y,H) {
		cin>>S[y];
		FOR(x,W) {
			if(S[y][x]=='.'&&x&&S[y][x-1]=='.') uf(y*W+x,y*W+x-1);
			if(S[y][x]=='.'&&y&&S[y-1][x]=='.') uf(y*W+x,y*W+x-W);
			dp[y][x]=1<<30;
		}
	}
	if(uf[PY*W+PX]!=uf[BY*W+BX]) {
		cout<<-1<<endl;
		return;
	}
	
	dp[BY][BX]=0;
	queue<int> Q;
	Q.push(BY*W+BX);
	while(Q.size()) {
		y=Q.front()/W;
		x=Q.front()%W;
		Q.pop();
		if(y==TY&&x==TX) {
			cout<<dp[y][x]<<endl;
			return;
		}
		if(x>0&&x<W-1&&S[y][x-1]=='.'&&S[y][x+1]=='.') {
			if(chmin(dp[y][x+1],dp[y][x]+1)) Q.push(y*W+x+1);
			if(chmin(dp[y][x-1],dp[y][x]+1)) Q.push(y*W+x-1);
		}
		if(y>0&&y<H-1&&S[y-1][x]=='.'&&S[y+1][x]=='.') {
			if(chmin(dp[y-1][x],dp[y][x]+1)) Q.push(y*W+x-W);
			if(chmin(dp[y+1][x],dp[y][x]+1)) Q.push(y*W+x+W);
		}
		
	}
	cout<<-1<<endl;
	
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
