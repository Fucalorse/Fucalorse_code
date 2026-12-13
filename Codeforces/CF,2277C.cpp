#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=1e9+7,INF=2e9;
const LL LINF=9e18;

struct fucalorse
{
    private:
        int n,size;
        vector<int>depth;
        vector<vector<int>>nxt;

        void dfs(int ch,int fa,vector<vector<int>>& adj)
        {
            depth[ch]=depth[fa]+1;
            nxt[ch][0]=fa;
            for(int k=1;k<=size;k++)
                nxt[ch][k]=nxt[nxt[ch][k-1]][k-1];

            for(auto &to:adj[ch])
            {
                if(to==fa) continue;
                dfs(to,ch,adj);
            }
        }
    public:
        fucalorse(int _n,vector<vector<int>>& adj)
        {
            n=_n;
            size=31-__builtin_clz(n);
            depth.assign(n+1,0);
            nxt.assign(n+1,vector<int>(size+1,0));

            dfs(1,0,adj);
        }

        int LCA(int u,int v)
        {
            if(depth[u]<depth[v]) swap(u,v);
            
            for(int k=size;k>=0;k--)
                if(nxt[u][k]&&depth[nxt[u][k]]>=depth[v]) u=nxt[u][k];

            if(u==v) return u;

            for(int k=size;k>=0;k--)
                if(nxt[u][k]!=nxt[v][k])
                {
                    u=nxt[u][k];
                    v=nxt[v][k];
                }

            return nxt[u][0];
        }

        int dist(int u,int v,int lca) { return depth[u]+depth[v]-2*depth[lca]; }
};

int n,m;
int v[MAX];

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

    fucalorse fu(n,adj);
    int ans=fu.dist(1,n,1);
    for(int i=1;i<=m;i++)
    {
        cin>>v[i];
        int lca=fu.LCA(v[i],n);
        if(lca!=1) ans=max(ans,fu.dist(v[i],n,lca)+1);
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