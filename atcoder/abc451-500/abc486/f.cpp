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
pair<ll,ll> P[202020];
ll M;

void solve() {
	int i,j,k,l,r,x,y; string s;
	
	cin>>T;
	while(T--) {
		cin>>N>>M;
		FOR(i,N) cin>>P[i].first>>P[i].second;
		sort(P,P+N);
		
		map<ll,ll> pre;
		pre[1LL<<60]++;
		
		set<pair<ll,ll>> used;
		used.insert({1LL<<60,1LL<<61});
		for(i=N-1;i>=0;i--) {
			ll s=P[i].first;
			ll cur=s;
			ll lef=P[i].second;
			while(lef) {
				auto it=used.lower_bound({cur,0});
				ll nex=it->first;
				if(cur==nex) {
					cur=it->second;
				}
				else {
					ll mi=min(nex-cur,lef);
					pre[cur-s]++;
					pre[cur-s+mi]--;
					lef-=mi;
					pair<ll,ll> p={cur,cur+mi};
					auto it=used.insert(p).first;
					
					if(it!=used.begin()) {
						auto q=*prev(it);
						used.erase(p);
						used.erase(q);
						p={q.first,p.second};
						it=used.insert(p).first;
					}
					if(it->second==next(it)->first) {
						auto q=*next(it);
						used.erase(p);
						used.erase(q);
						p={p.first,q.second};
						it=used.insert(p).first;
						cur=q.second;
					}
				}
			}
		}
		ll pr=0,pnum=0;
		ll ret=0;
		FORR2(a,b,pre) {
			if(pnum) {
				for(i=40;i>=0;i--) if(pr+(1LL<<i)<=a) {
					__int128 su=(__int128)1LL*(pr+pr+(1<<i)-1)*(1LL<<i)/2;
					if(su<=M/pnum) {
						ret+=(1LL<<i)*pnum;
						M-=pnum*su;
						pr+=(1<<i);
					}
				}
				if(pr<a) {
					ret+=min(M/pr,pnum);
					M=0;
					break;
				}
				
			}
			pnum+=b;
			pr=a;
		}
		cout<<ret<<endl;
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
