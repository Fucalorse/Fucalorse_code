#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n;
int a[MAX];

void solve()
{
    cin>>n;

    for(int i=1;i<=n;i++)
        cin>>a[i];

    vector<int>op={-INF};
    vector<vector<int>>pos(n+1);
    for(int l=1,r=1;l<=n;l=r)
    {
        while(r<=n&&a[l]==a[r]) ++r;
        op.push_back(a[l]);
    }
    op.push_back(INF);

    int len=(int)op.size();
    for(int i=1;i<len-1;i++)
        pos[op[i]].push_back(i);

    int ans=INF;
    for(int i=1;i<=n;i++)
    {
        auto &vec=pos[i];
        if(vec.empty()) continue;
        int now=(int)op.size()-1;
        for(const auto &id:vec)
        {
            now-=2;
            if(op[id-1]!=op[id+1]) ++now;
        }
        // cout<<i<<' '<<now<<endl;
        ans=min(ans,now);
    }

    cout<<max(0,ans-2)<<endl;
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