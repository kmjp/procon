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
vector<pair<int,int>> E[202020];
int col[202020];
vector<int> cand;
int root,u,v,del;

int dfs(int cur,int pre) {
	int C=1;
	FORR2(e,a,E[cur]) if(e!=pre) {
		a=dfs(e,cur);
		C+=a;
	}
	FORR2(e,a,E[cur]) if(e==pre) a=N-C;
	return C;
}

int dfs2(int cur,int pre,int croot,int d) {
	int C=1;
	
	FORR2(e,a,E[cur]) if(e!=pre) C+=dfs2(e,cur,croot,d+1);
	int de=d+C-1;
	if(d&&de<del) {
		del=de;
		root=croot;
		u=pre;
		v=cur;
	}
	return C;
}

void dfs3(int cur,int pre) {
	if(cur!=v) cand.push_back(cur);
	FORR2(e,a,E[cur]) if(e!=pre) dfs3(e,cur);
}

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N;
		FOR(i,N) E[i].clear();
		FOR(i,N-1) {
			cin>>x>>y;
			E[x-1].push_back({y-1,0});
			E[y-1].push_back({x-1,0});
		}
		dfs(0,0);
		
		del=1<<30;
		
		FOR(i,N) {
			vector<pair<int,int>> V={{1,0}};
			FORR2(e,a,E[i]) V.push_back({a,e});
			sort(ALL(V));
			if(V.back().first<=N/2) {
				dfs2(i,i,i,0);
			}
			else if(V.back().first-1<=N/2) {
				dfs2(V.back().second,i,i,1);
			}
		}
		cand.clear();
		dfs3(root,root);
		if(u>v) swap(u,v);
		FOR(i,N) col[i]=0;
		FOR(i,N/2) {
			col[cand[i]]=col[cand[i+N/2]]=i+1;
		}
		if(col[min(u,v)]==0) swap(col[min(u,v)],col[max(u,v)]);
		cout<<u+1<<" "<<v+1<<endl;
		FOR(i,N) cout<<col[i]<<" ";
		cout<<endl;
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
