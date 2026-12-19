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
    a[n+1]=a[n]+1;

    const int FULL=7;
    vector<vector<LL>>dp(FULL+1,vector<LL>(3)),ndp(FULL+1,vector<LL>(3)),wait(FULL+1,vector<LL>(3));
    dp[0][0]=1;
    LL ans=0;

    for(int pos=n;pos>=1;pos--)
    {
        for(int cur=0;cur<=FULL;cur++)
        {
            fill(ndp[cur].begin(),ndp[cur].end(),0LL);
            fill(wait[cur].begin(),wait[cur].end(),0LL);
        }

        int dx=a[pos+1]-a[pos];
        for(int preMask=0;preMask<=FULL;preMask++)
            for(int k=0;k<=2;k++)
            {
                int curMask=dx-1>=4?0:(preMask<<(dx-1))&FULL;
                wait[curMask][k]=(wait[curMask][k]+dp[preMask][k])%MOD;
            }
        for(int mask=0;mask<=FULL;mask++)
            for(int k=0;k<=2;k++)
                dp[mask][k]=wait[mask][k];

        for(int preMask=0;preMask<=FULL;preMask++)
            for(int k=0;k<=2;k++)
            {
                if(dp[preMask][k]==0) continue;

                int curMask=(preMask<<1)&FULL;

                int curK;
                if(__builtin_popcount(preMask)!=2) curK=k+1;
                else curK=k;
                ndp[curMask][k]=(ndp[curMask][k]+dp[preMask][k])%MOD;
                if(curK<=2) ndp[curMask|1][curK]=(ndp[curMask|1][curK]+dp[preMask][k])%MOD;
            }

        swap(dp,ndp);
        for(int k=0;k<=2;k++)
            ans=(ans+dp[1][k]+dp[3][k]+dp[5][k]+dp[7][k])%MOD;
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

//g++ test.cpp -O2 -o out && ./out < fufu.txt