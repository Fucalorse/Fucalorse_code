#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,m;
int v[MAX],depth[MAX],top[MAX],dist[MAX];

void dfs(int ch,int fa,vector<vector<int>>& adj)
{
    if(fa>1) top[ch]=top[fa];
    depth[ch]=depth[fa]+1;

    for(auto &to:adj[ch])
    {
        if(to==fa) continue;
        dfs(to,ch,adj);
    }
}

void bfs(vector<vector<int>>& adj)
{
    queue<int>q;
    vector<bool>vis(n+1,false);
    q.push(n);
    dist[n]=0,vis[n]=true;

    while(q.size())
    {
        int u=q.front();q.pop();
        for(auto &v:adj[u])
        {
            if(vis[v]) continue;
            vis[v]=true;
            dist[v]=dist[u]+1;
            q.push(v);
        }
    }
}

void solve()
{
    cin>>n>>m;
    
    vector<vector<int>>adj(n+1);
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    for(auto &to:adj[1])
        top[to]=to;

    dfs(1,0,adj);
    bfs(adj);

    int ans=depth[n]-1;
    for(int i=1;i<=m;i++)
    {
        cin>>v[i];
        if(top[v[i]]==top[n]) ans=max(ans,dist[v[i]]+1);
    }

    cout<<ans<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);

    int T=1;
    cin>>T;
    while(T--) solve();

    return 0;
}