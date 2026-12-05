#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

struct Edge
{
    int u,v;
}edge[MAX];

int n,m;

pair<vector<LL>,vector<LL>> cal(const vector<int>& eid)
{
    vector<LL>CU(m,0LL),CV(m,0LL),last(n,0LL),cnt(n+1,1LL);
    for(int i=0;i<(int)eid.size();i++)
    {
        const auto &[u,v]=edge[eid[i]];

        CU[i]=cnt[u]-last[eid[i]];
        CV[i]=cnt[v]-last[eid[i]];
        LL merged=cnt[u]+cnt[v]-last[eid[i]];
        cnt[u]=cnt[v]=last[eid[i]]=merged;
    }
    return {CU,CV};
}

void solve()
{
    cin>>n>>m;
    
    vector<int>eid(m);
    for(int i=1;i<n;i++)
        cin>>edge[i].u>>edge[i].v;
    for(int i=0;i<m;i++)
        cin>>eid[i];

    auto [LU,LV]=cal(eid);
    reverse(eid.begin(),eid.end());
    auto [RU,RV]=cal(eid);
    reverse(RU.begin(),RU.end());
    reverse(RV.begin(),RV.end());

    for(int i=0;i<m;i++)
    {
        LL now=LU[i]*RV[i]+LV[i]*RU[i];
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