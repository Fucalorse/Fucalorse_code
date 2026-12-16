#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=2e5,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n;
LL pw2[MAX];
int x[MAX],y[MAX],carry[MAX],depth[MAX],b[MAX],maxDepth=0;
bool visBit[MAX][2];

void create()
{
    pw2[0]=1;
    for(int i=1;i<=LEN;i++)
        pw2[i]=pw2[i-1]*2%MOD;
}

void dfs(int ch,int fa,vector<vector<int>>& adj)
{
    depth[ch]=depth[fa]+1;
    b[ch]=y[ch]^x[ch]^carry[fa];
    carry[ch]=(b[ch]+x[ch]+carry[fa])>>1;
    visBit[depth[ch]][b[ch]]=true;
    maxDepth=max(maxDepth,depth[ch]);

    for(auto &to:adj[ch])
    {
        if(to==fa) continue;
        dfs(to,ch,adj);
    }
}

void solve()
{
    cin>>n;

    vector<vector<int>>adj(n+1);
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    string s;
    cin>>s;
    for(int i=0;i<(int)s.size();i++)
        x[i+1]=s[i]-'0';
    cin>>s;
    for(int i=0;i<(int)s.size();i++)
        y[i+1]=s[i]-'0';

    maxDepth=0;
    for(int i=1;i<=n;i++)
        visBit[i][0]=visBit[i][1]=false;
    dfs(1,0,adj);
    
    // for(int i=1;i<=n;i++)
    //     cout<<b[i]<<' ';
    // cout<<endl;

    LL ans=0;
    for(int i=1;i<=maxDepth;i++)
    {
        if(visBit[i][0]&&visBit[i][1])
        {
            cout<<-1<<endl;
            return;
        }

        if(visBit[i][1])
        {
            LL now=pw2[i-1];
            ans=(ans+now)%MOD;
        }
    }

    cout<<ans<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);

    create();
    int T=1;
    cin>>T;
    while(T--) solve();

    return 0;
}

//g++ CF,2278G.cpp -O2 -o out && ./out < in.txt