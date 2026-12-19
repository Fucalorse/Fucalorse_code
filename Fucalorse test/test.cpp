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

    map<pair<int,int>,vector<pair<int,int>>>adj;
    map<pair<int,int>,int>dist;

    auto addEdge=[&](pair<int,int>cur,pair<int,int>nxt)->void
    {
        adj[cur].push_back(nxt);
        adj[nxt].push_back(cur);
        dist[cur]=dist[nxt]=INF;
    };

    for(int i=1;i<=m;i++)
    {
        int u,v;
        cin>>u>>v;
        if(u!=w&&v!=w) addEdge({w,u},{w,v});
        if(u!=y&&v!=y) addEdge({y,u},{y,v});
        addEdge({u,v},{v,u});
        addEdge({u,u},{u,v});
        addEdge({v,v},{v,u});
    }


    queue<pair<int,int>>q;
    q.push({w,x});
    dist[{w,x}]=0;
    while(q.size())
    {
        auto cur=q.front();q.pop();

        for(auto &nxt:adj[cur])
        {
            if(dist[cur]+1<dist[nxt])
            {
                dist[nxt]=dist[cur]+1;
                q.push({nxt});
            }
        }
    }

    cout<<dist[{y,z}]<<endl;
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

<<<<<<< HEAD
//g++ test.cpp -O2 -o out && ./out < fufu.txt
=======
//g++ test.cpp -O2 -o out && ./out < in.txt
>>>>>>> 7ad8541 (update)
