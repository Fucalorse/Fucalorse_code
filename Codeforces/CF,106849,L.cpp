#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n;
int W[MAX],depth[MAX],minn=INF;
LL cnt[MAX];

void merge(map<int,int>& a,map<int,int>& b)
{
    if(a.size()<b.size()) swap(a,b);

    for(auto &[dist,cnt]:b)
        a[dist]+=cnt;
}

void dfs(int ch,int fa,vector<map<int,int>>& f,vector<vector<int>>& adj)
{
    depth[ch]=depth[fa]+1;
    auto &cur=f[ch];
    if(W[ch]==1) ++cur[depth[ch]];

    for(auto &to:adj[ch])
    {
        if(to==fa) continue;
        dfs(to,ch,f,adj);

        auto &nxt=f[to];
        int dist=-1;
        LL add=-1;
        if(cur.size()&&nxt.size())
        {
            auto it_cur=cur.begin();
            auto it_nxt=nxt.begin();
            dist=it_cur->first+it_nxt->first-2*depth[ch];
            add=1LL*it_cur->second*it_nxt->second;
        }

        if(dist!=-1)
        {
            minn=min(minn,dist);
            cnt[dist]+=add;
        }

        merge(cur,nxt);
    }
}

void solve()
{
    cin>>n;

    for(int i=1;i<=n;i++)
        cin>>W[i];

    vector<vector<int>>adj(n+1);
    vector<map<int,int>>f(n+1);
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(1,0,f,adj);
    assert(minn!=INF);
    cout<<minn<<' '<<cnt[minn]<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);

    int T=1;
    // cin>>T;
    while(T--) solve();

    return 0;
}