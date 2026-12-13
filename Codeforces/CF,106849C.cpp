#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=1e6,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

LL qpow(LL a,LL p)
{
    LL ans=1;
    while(p)
    {
        if(p&1) ans=ans*a%MOD;
        a=a*a%MOD;
        p>>=1;
    }
    return ans;
}

int r,c,u,l;
LL fac[MAX],inv[MAX];

LL C(int n,int m) { return fac[n]*inv[n-m]%MOD*inv[m]%MOD; }

void create()
{
    fac[0]=1;
    for(int i=1;i<=LEN;i++)
        fac[i]=fac[i-1]*i%MOD;

    inv[LEN]=qpow(fac[LEN],MOD-2);
    for(int i=LEN-1;i>=0;i--)
        inv[i]=inv[i+1]*(i+1)%MOD;
}

LL cal(int n,int limit)
{
    if(limit==0) return 1LL;

    vector<LL>dp(n+2,1LL);
    dp[0]=dp[n+1]=0LL;
    for(int j=1;j<=limit;j++)
        for(int i=1;i<=n;i++)
            dp[i]=(dp[i-1]+dp[i+1])%MOD;

    return dp[n];
}

void solve()
{
    cin>>r>>c>>u>>l;

    int a=r-1+2*u,b=c-1+2*l;
    cout<<cal(r,u)*cal(c,l)%MOD*C(a+b,a)%MOD<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);

    create();
    int T=1;
    // cin>>T;
    while(T--) solve();

    return 0;
}