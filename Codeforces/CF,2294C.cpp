#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n;
LL a[MAX],f[MAX];

void solve()
{
    cin>>n;

    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        f[i]=f[i-1]+a[i];
    }

    map<LL,int>cnt;
    LL ans=0;
    for(int i=n-1;i>=1;i--)
    {
        if(f[i]==-1)
        {
            if(f[n]==-1) ans+=max(n-i-1,0);
        }
        else
        {
            if((f[n]+1)%(f[i]+1)==0)
            {
                LL now=(f[n]+1)/(f[i]+1)*f[i];
                // cout<<i<<' '<<now<<endl;
                ans+=cnt[now];
            }
        }

        ++cnt[f[i]];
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