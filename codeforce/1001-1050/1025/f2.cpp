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

int T,N,R,K;
int A[303][303];
string C[303];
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
UF<303*303> uf;
ll dp[303][303];
int cant[303][303];

ll hoge(ll df,ll dm) {
	int y,x;
	FOR(y,N) FOR(x,N) dp[y][x]=1LL<<60;
	priority_queue<pair<ll,int>> Q;
	
	for(x=0;x<N;x++) {
		y=N-1;
		if(C[y][x]=='0'&&A[y][x]<df) continue;
		if(df>dm&&cant[y][x]) continue;
		dp[y][x]=max(0LL,df-A[y][x]);
		Q.push({-dp[y][x],y*N+x});
	}
	for(y=N-1;y>=R;y--) {
		x=N-1;
		if(C[y][x]=='0'&&A[y][x]<df) continue;
		if(df>dm&&cant[y][x]) continue;
		dp[y][x]=max(0LL,df-A[y][x]);
		Q.push({-dp[y][x],y*N+x});
	}
	while(Q.size()) {
		ll co=-Q.top().first;
		int cy=Q.top().second/N;
		int cx=Q.top().second%N;
		Q.pop();
		if(dp[cy][cx]!=co) continue;
		int dy[]={-1,-1,-1,0,0,1,1,1};
		int dx[]={-1,0,1,-1,1,-1,0,1};
		int i;
		FOR(i,8) {
			int ty=cy+dy[i];
			int tx=cx+dx[i];
			if(ty<0||ty>=N||tx<0||tx>=N) continue;
			if(df>dm&&cant[ty][tx]) continue;
			if(C[ty][tx]=='0'&&A[ty][tx]<df) continue;
			if(chmin(dp[ty][tx],co+max(0LL,df-A[ty][tx]))) Q.push({-dp[ty][tx],ty*N+tx});
		}
	}
	ll mi=1LL<<60;
	for(y=1;y<N;y++) mi=min(mi,dp[y][0]);
	if(df<=dm) {
		for(x=0;x<N;x++) mi=min(mi,dp[0][x]);
		FOR(y,R+1) mi=min(mi,dp[y][N-1]);
	}
	return mi;
	
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>R>>K;
		R--;
		vector<pair<int,int>> V;
		FOR(y,N) FOR(x,N) {
			cin>>A[y][x];
			V.push_back({A[y][x],y*N+x});
			cant[y][x]=0;
		}
		FOR(y,N) cin>>C[y];
		
		uf.reinit(N*N);
		sort(ALL(V));
		int dm=0;
		FORR2(v,p,V) {
			int cy=p/N,cx=p%N;
			int d[]={0,1,0,-1};
			FOR(i,4) {
				int ty=cy+d[i];
				int tx=cx+d[i^1];
				if(ty<0||ty>=N||tx<0||tx>=N||A[ty][tx]>v) continue;
				uf(ty*N+tx,cy*N+cx);
			}
			if(uf[0]==uf[R*N+(N-1)]) {
				dm=v;
				break;
			}
		}
		
		queue<int> Q;
		FOR(x,N) {
			y=0;
			cant[y][x]=1;
			if(A[y][x]>dm) Q.push(y*N+x);
		}
		FOR(y,R+1) {
			x=N-1;
			cant[y][x]=1;
			if(A[y][x]>dm) Q.push(y*N+x);
		}
		while(Q.size()) {
			int cy=Q.front()/N;
			int cx=Q.front()%N;
			Q.pop();
			int dy[]={-1,-1,-1,0,0,1,1,1};
			int dx[]={-1,0,1,-1,1,-1,0,1};
			int i;
			FOR(i,8) {
				int ty=cy+dy[i];
				int tx=cx+dx[i];
				if(ty<0||ty>=N||tx<0||tx>=N) continue;
				if(cant[ty][tx]==0) {
					cant[ty][tx]=1;
					if(A[ty][tx]>dm) Q.push(ty*N+tx);
				}
			}
		}
		
		
		int ma=0;
		for(i=20;i>=0;i--) if(hoge(ma+(1<<i),dm)<=K) ma+=1<<i;
		
		cout<<dm<<" "<<ma<<endl;
		
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
