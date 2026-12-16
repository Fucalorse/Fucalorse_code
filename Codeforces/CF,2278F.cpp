#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,m;

void solve()
{
    cin>>n>>m;

    int up=m+2;
    vector<LL>dp(up+1,0LL),pre(up+1,0LL);
    dp[up]=pre[up]=1;
    
    LL ans=0;
    for(int i=2;i<=n;i++)
    {
        for(int cur=1;cur<=up;cur++)
            pre[cur]=(pre[cur-1]+dp[cur])%MOD;

        for(int cur=2;cur<=up;cur++)
        {
            int l=cur,r=min(up,2*cur-1);
            dp[cur]=(pre[r]-pre[l-1]+MOD)%MOD;
        }

        ans=(ans+dp[2])%MOD;
    }

    cout<<ans<<endl;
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