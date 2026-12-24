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

int T,N;
vector<int> E[202020];

vector<array<int,3>> ret;
int vis[202020];
vector<int> D[2];
vector<int> C;
int P[202020];

pair<int,int> farthest(int cur,int pre,int d,vector<int>& D) {
	C.push_back(cur);
	D[cur]=d;
	pair<int,int> r={d,cur};
	FORR(e,E[cur]) if(e!=pre&&vis[e]==0) r=max(r, farthest(e,cur,d+1,D));
	return r;
}

pair<int,int> dfs2(int cur,int pre,int d) {
	pair<int,int> D={d,cur};
	P[cur]=pre;
	FORR(e,E[cur]) if(e!=pre&&vis[e]==0) D=max(D,dfs2(e,cur,d+1));
	return D;
}

void diameter(int root) { // diameter,center
	if(vis[root]) return;
	C.clear();
	auto v1=farthest(root,root,0,D[0]);
	C.clear();
	auto v2=farthest(v1.second,v1.second,0,D[0]);
	C.clear();
	v1=farthest(v2.second,v2.second,0,D[1]);
	vector<int> R;
	int len=v1.first;
	FORR(a,C) if(D[0][a]+D[1][a]==len && abs(D[0][a]-D[1][a])<=1) R.push_back(a);
	if(len==0) {
		ret.push_back({1,R[0],R[0]});
		vis[R[0]]=1;
		return;
	}
	
	vector<pair<int,int>> V;
	if(R.size()==1) {
		int a=R[0];
		V.push_back({0,a});
		FORR(e,E[a]) if(vis[e]==0) V.push_back(dfs2(e,a,1));
		sort(ALL(V));
		reverse(ALL(V));
		int a2=V[0].second;
		int b2=V[1].second;
		ret.push_back({1+V[0].first+V[1].first,max(a2,b2),min(a2,b2)});
		while(a2!=a) {
			vis[a2]=1;
			a2=P[a2];
		}
		while(b2!=a) {
			vis[b2]=1;
			b2=P[b2];
		}
		vis[a]=1;
	}
	else {
		int a=R[0];
		int b=R[1];
		vis[b]=1;
		V.push_back(dfs2(a,a,0));
		vis[a]=1;
		vis[b]=0;
		V.push_back(dfs2(b,b,0));
		int a2=V[0].second;
		int b2=V[1].second;
		ret.push_back({2+V[0].first+V[1].first,max(a2,b2),min(a2,b2)});
		while(a2!=a) {
			vis[a2]=1;
			a2=P[a2];
		}
		while(b2!=b) {
			vis[b2]=1;
			b2=P[b2];
		}
		vis[a]=vis[b]=1;
	}
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N;
		FOR(i,N) {
			E[i].clear();
			vis[i]=0;
		}
		FOR(i,N-1) {
			cin>>x>>y;
			E[x-1].push_back(y-1);
			E[y-1].push_back(x-1);
		}
		ret.clear();
		D[0].clear();
		D[1].clear();
		D[0].resize(N);
		D[1].resize(N);
		FOR(i,N) while(vis[i]==0) diameter(i);
		
		
		
		
		sort(ALL(ret));
		reverse(ALL(ret));
		FORR(r,ret) cout<<r[0]<<" "<<r[1]+1<<" "<<r[2]+1<<" ";
		cout<<endl;
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
