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

int T,N,K;
string S;

const ll mo=998244353;
ll comb(ll N_, ll C_) {
	const int NUM_=400001;
	static ll fact[NUM_+1],factr[NUM_+1],inv[NUM_+1];
	if (fact[0]==0) {
		inv[1]=fact[0]=factr[0]=1;
		for (int i=2;i<=NUM_;++i) inv[i] = inv[mo % i] * (mo - mo / i) % mo;
		for (int i=1;i<=NUM_;++i) fact[i]=fact[i-1]*i%mo, factr[i]=factr[i-1]*inv[i]%mo;
	}
	if(C_<0 || C_>N_) return 0;
	return factr[C_]*fact[N_]%mo*factr[N_-C_]%mo;
}
ll hcomb(ll P_,ll Q_) { 
	if(P_<0||Q_<0) return 0;
	if(P_==0) return 1;
	return (P_==0&&Q_==0)?1:comb(P_+Q_-1,Q_);
}

ll table[2][555][555];

ll from[505];
ll to[505];


void solve() {
	int i,j,k,l,r,x,y; string s;
	
	// 上でx回flipがある場合、追加で何回flipを挿入できるか
	// flip同士は偶数の隙間が必要、2個の隙間を1つにまとめて重複組み合わせ
	FOR(x,510) {
		FOR(y,x+2) {
			int space=x+1;
			//初期状態が0の場合、初回flip手前は偶数
			if(space-y>=0) table[0][x][y]=hcomb(y+1,(space-y)/2);
			if(space-y-1>=0) table[1][x][y]=hcomb(y+1,(space-y-1)/2);
		}
	}
	
	cin>>T;
	while(T--) {
		cin>>N>>K>>S;
		reverse(ALL(S));
		ZERO(from);
		from[0]=1;
		FORR(c,S) {
			ZERO(to);
			FOR(i,K+1) if(from[i]) {
				FOR(x,i+2) {
					if(i+x>K) break;
					(to[i+x]+=from[i]*table[c-'0'][i][x])%=mo;
				}
			}
			swap(from,to);
		}
		cout<<from[K]<<endl;
	}
}


int main(int argc,char** argv){
	string s;int i;
	if(argc==1) ios::sync_with_stdio(false), cin.tie(0);
	FOR(i,argc-1) s+=argv[i+1],s+='\n'; FOR(i,s.size()) ungetc(s[s.size()-1-i],stdin);
	cout.tie(0); solve(); return 0;
}
