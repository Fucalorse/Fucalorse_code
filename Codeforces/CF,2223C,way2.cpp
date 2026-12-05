#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=1e18;

template <typename T>
T __lcm(T a,T b) { return a/__gcd(a,b)*b; }

template <typename T>
pair<T,T> exgcd(T a,T b)
{
    vector<pair<T,T>>st;
    while(b)
    {
        st.push_back({a,b});
        T na=b,nb=a%b;
        a=na,b=nb;
    }

    T x=1,y=0;
    while(st.size())
    {
        auto [a,b]=st.back();st.pop_back();
        T nx=y,ny=x-(a/b)*y;
        x=nx,y=ny;
    }

    return {x,y};
}

int n,q;
int f[MAX],sz[MAX],sent_fa[MAX],deg[MAX];
bool removed[MAX];
LL C[MAX],depth[MAX];
pair<i128,i128> pr[MAX];

void initial()
{
    for(int i=1;i<=n;i++)
    {
        pr[i]={-1,-1};
        removed[i]=false;
        sent_fa[i]=0;
    }
    pr[1]={0,1};
}

void dfs(int ch,pair<i128,i128>pre,vector<vector<int>>& adj)
{
    int d=(int)adj[ch].size();
    for(int i=0;i<(int)adj[ch].size();i++)
    {
        int to=adj[ch][i];
        LL cost=C[to];

        depth[to]=depth[ch]+cost;
        LL A=pre.second,B=((i-depth[ch]-pre.first)%d+d)%d;
        LL g=__gcd(A,(LL)d);
        if(B%g!=0) continue;
        LL mod=d/g;
        auto [u,v]=exgcd(A/g,d/g);
        i128 t=((i128)B/g*u%mod+mod)%mod;
        i128 x0=(i128)t*pre.second+pre.first;
        if(x0>LINF) continue;
        pr[to]={x0,min(__lcm(pre.second,(i128)d),(i128)LINF+1)};
        dfs(to,pr[to],adj);
    }
}

void get_size(int ch,int fa,vector<vector<int>>& adj)
{
    sz[ch]=1;
    for(auto &to:adj[ch])
    {
        if(to==fa||removed[to]) continue;
        get_size(to,ch,adj);
        sz[ch]+=sz[to];
    }
}

int get_sent(int root,vector<vector<int>>& adj)
{
    get_size(root,0,adj);
    int half=sz[root]>>1,u=root,fa=0;

    while(1)
    {
        int nxt=-1;
        for(auto &v:adj[u])
        {
            if(v==fa||removed[v]) continue;
            if(sz[v]>half)
            {
                nxt=v;
                break;
            }
        }

        if(nxt==-1) return u;
        fa=u;
        u=nxt;
    }
}

int divide(int ch,int fa,vector<vector<int>>& jump,vector<vector<int>>& adj)
{
    int sent=get_sent(ch,adj);
    removed[sent]=true;

    for(int i=0;i<(int)adj[sent].size();i++)
    {
        int to=adj[sent][i];
        if(to==fa||removed[to]) continue;
        int nxt_sent=divide(to,sent,jump,adj);
        if(to==f[sent]) sent_fa[sent]=nxt_sent;
        else jump[sent][i]=nxt_sent;
    }

    return sent;
}

void solve()
{
    cin>>n>>q;initial();

    for(int i=2;i<=n;i++)
        cin>>f[i];
    for(int i=2;i<=n;i++)
        cin>>C[i];

    vector<vector<int>>adj(n+1);
    for(int i=2;i<=n;i++)
        adj[f[i]].push_back(i);
    for(int i=1;i<=n;i++)
        deg[i]=(int)adj[i].size();

    dfs(1,pr[1],adj);
    for(int i=2;i<=n;i++)
        adj[i].push_back(f[i]);
    vector<vector<int>>jump(n+1);
    for(int i=1;i<=n;i++)
        jump[i].resize(deg[i]);
    int root=divide(1,0,jump,adj);

    while(q--)
    {
        LL m;
        cin>>m;

        int now=root;
        while(deg[now])
        {
            if(pr[now].first==-1||m%pr[now].second!=pr[now].first) now=sent_fa[now];
            else
            {
                int nxt=jump[now][(m+depth[now])%deg[now]];
                now=nxt;
            }
        }

        cout<<now<<' ';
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