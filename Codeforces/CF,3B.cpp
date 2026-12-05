#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

struct node
{
    LL val;
    int id;
    bool operator<(const node &a)const { return val<a.val; }
    bool operator>(const node &a)const { return val>a.val; }
};

int n,v;

void solve()
{
    cin>>n>>v;

    vector<vector<node>>num(3);
    vector<vector<LL>>sum(3);
    for(int i=1;i<=n;i++)
    {
        int t;
        LL p;
        cin>>t>>p;

        num[t].push_back({p,i});
    }

    for(int col:{1,2})
    {
        auto &op=num[col];
        auto &f=sum[col];
        sort(op.begin(),op.end(),greater<node>());
        f.assign((int)op.size()+1,0LL);

        for(int i=0;i<(int)op.size();i++)
            f[i+1]=f[i]+op[i].val;
    }

    LL maxn=-LINF;
    pair<int,int>best;
    for(int a=0;a<=(int)num[1].size();a++)
    {
        if(a>v) break;
        int b=min((v-a)>>1,(int)num[2].size());
        LL total=sum[1][a]+sum[2][b];
        if(total>maxn)
        {
            maxn=total;
            best={a,b};
        }
    }

    auto print=[&](const vector<node>& op,int cnt)->void
    {
        for(int i=0;i<cnt;i++)
            cout<<op[i].id<<' ';
    };

    cout<<maxn<<endl;
    print(num[1],best.first);
    print(num[2],best.second);
    cout<<endl;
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