#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,m,S;
int h[MAX];

void solve()
{
    cin>>n>>m>>S;

    for(int i=1;i<=n;i++)
        cin>>h[i];

    vector<vector<int>>g(n+1);
    for(int i=1;i<=m;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    for(int i=1;i<=n;i++)
    {
        sort(g[i].begin(),g[i].end(),[&](const int &x,const int &y){
            return h[x]<h[y];
        });
    }

    int timer=0;
    vector<int>dist(n+1,INF),vis(n+1,0),cur(n+1,0);
    queue<int>q;
    q.push(S);
    dist[S]=0;

    while(q.size())
    {
        ++timer;
        int u=q.front();q.pop();
        for(auto &v:g[u])
        {
            if(h[v]>h[u]) continue;

            if(dist[u]+1<dist[v])
            {
                dist[v]=dist[u]+1;
                if(vis[v]!=timer)
                {
                    vis[v]=timer;
                    q.push(v);
                }
            }

            int limit=2*h[u]-h[v];
            for(int &i=cur[v];i<(int)g[v].size();i++)
            {
                int k=g[v][i];
                if(h[k]>limit) break;

                if(dist[u]+1<dist[k])
                {
                    dist[k]=dist[u]+1;
                    if(vis[k]!=timer)
                    {
                        vis[k]=timer;
                        q.push(k);
                    }
                }
            }
        }
    }

    for(int i=1;i<=n;i++)
    {
        if(dist[i]==INF) cout<<-1<<' ';
        else cout<<dist[i]<<' ';
    }
    cout<<endl;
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