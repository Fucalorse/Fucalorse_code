#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,m,w,x,y,z;

void solve()
{
    cin>>n>>m>>w>>x>>y>>z;

    vector<vector<int>>adj(3*n+2*m+1);

    auto getId=[&](pair<int,int>cur,int edgeId,bool reverse)->int
    {
        if(cur.first==w) return cur.second;
        if(cur.first==y) return n+cur.second;
        if(cur.first==cur.second) return 2*n+cur.first;

        if(reverse) return 3*n+2*edgeId;
        return 3*n+2*edgeId-1;
    };

    auto addEdge=[&](int u,int v)->void
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    for(int i=1;i<=m;i++)
    {
        int u,v;
        cin>>u>>v;
        if(u!=w&&v!=w) addEdge(getId({w,u},0,false),getId({w,v},0,false));
        if(u!=y&&v!=y) addEdge(getId({y,u},0,false),getId({y,v},0,false));
        addEdge(getId({u,v},i,false),getId({v,u},i,true));
        addEdge(getId({u,u},0,false),getId({u,v},i,false));
        addEdge(getId({v,v},0,false),getId({v,u},i,true));
    }

    vector<int>dist(3*n+2*m+1,INF);
    queue<int>q;
    int st=x,ed=w==y?z:n+z;
    q.push(st);
    dist[st]=0;

    while(q.size())
    {
        int u=q.front();q.pop();
        if(u==ed) break;

        for(auto &v:adj[u])
            if(dist[u]+1<dist[v])
            {
                dist[v]=dist[u]+1;
                q.push(v);
            }
    }

    cout<<dist[ed]<<endl;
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

//g++ test.cpp -O2 -o out && ./out < in.txt