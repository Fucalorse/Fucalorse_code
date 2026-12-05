#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

struct Bit
{
    private:
        int n;
        vector<LL>op;
    public:
        Bit(int _n):n(_n),op(_n+1,0LL){}

        void update(int pos,LL k)
        {
            for(int i=pos;i<=n;i+=i&-i)
                op[i]+=k;
        }

        LL query(int pos)
        {
            LL ans=0;
            for(int i=pos;i;i-=i&-i)
                ans+=op[i];
            return ans;
        }

        void update_range(int l,int r,LL k) { update(l,k),update(r+1,-k); }

        LL query_range(int l,int r) { return query(r)-query(l-1); }
};

int n,m;
bool depth[MAX];
int a[MAX],tin[MAX],tout[MAX],timer=0;

void dfs(int ch,int fa,vector<vector<int>>& adj)
{
    tin[ch]=++timer;
    depth[ch]=depth[fa]^1;
    for(auto &to:adj[ch])
    {
        if(to==fa) continue;
        dfs(to,ch,adj);
    }
    tout[ch]=timer;
}

void solve()
{
    timer=0;
    cin>>n>>m;

    for(int i=1;i<=n;i++)
        cin>>a[i];

    vector<vector<int>>adj(n+1);
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(1,0,adj);

    vector<Bit>fu(2,Bit(n));

    // auto print=[&]()->void
    // {
    //     for(int i=1;i<=n;i++)
    //         cout<<fu[depth[i]].query(tin[i])<<' ';
    //     cout<<endl;
    // };
    // print();

    while(m--)
    {
        int opt;
        cin>>opt;

        if(opt==1)
        {
            int x;
            LL val;
            cin>>x>>val;

            fu[depth[x]].update_range(tin[x],tout[x],val);
            fu[depth[x]^1].update_range(tin[x],tout[x],-val);
        }
        else
        {
            int x;
            cin>>x;
            cout<<fu[depth[x]].query(tin[x])+a[x]<<endl;
        }
        // print();
    }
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