#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

struct Dsu
{
    private:
        vector<int>fa;
    public:
        Dsu(int _n)
        {
            fa.assign(_n+1,0);
            for(int i=1;i<=_n;i++)
                fa[i]=i;
        }

        int find(int x)
        {
            if(x!=fa[x]) fa[x]=find(fa[x]);
            return fa[x];
        }

        bool merge(int x,int y)
        {
            int px=find(x),py=find(y);
            if(px==py) return false;

            fa[px]=py;
            return true;
        }
};

int n,m;

void solve()
{
    cin>>n>>m;

    Dsu fu(n);
    int total_set=n;
    vector<int>deg(n+1,0);
    for(int i=1;i<=m;i++)
    {
        int u,v;
        cin>>u>>v;
        ++deg[u];
        ++deg[v];

        if(fu.merge(u,v)) --total_set;
    }

    int cnt=0;
    bool valid=true;
    for(int i=1;i<=n;i++)
    {
        if(deg[i]==0)
        {
            valid=false;
            break;
        }

        cnt+=deg[i]>=2;
    }

    if(!valid)
    {
        cout<<"Brain Melt"<<endl;
        return;
    }

    if(total_set>1) cout<<"Many"<<endl;
    else
    {
        if(cnt>=2) cout<<"Many"<<endl;
        else cout<<2<<endl;
    }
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