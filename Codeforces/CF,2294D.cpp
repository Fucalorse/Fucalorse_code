#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=7,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n;
int a[MAX];

void solve()
{
    cin>>n;

    int full=0;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        full|=a[i];
    }

    if(full==0)
    {
        cout<<0<<endl;
        return;
    }

    int S=1<<LEN;
    vector<int>dp(S,INF);
    dp[0]=0;
    for(int mask=0;mask<S;++mask)
    {
        for(int i=1;i<=n;i++)
        {
            int nxt=mask|a[i];
            dp[nxt]=min(dp[nxt],dp[mask]+1);
        }
    }

    for(int bit=0;bit<LEN;bit++)
        for(int mask=1;mask<S;mask++)
            if(!((mask>>bit)&1)) dp[mask]=min(dp[mask],dp[mask|(1<<bit)]);

    int minn=INF;
    for(int bit=LEN-1;bit>=0;bit--)
        if((full>>bit)&1)
        {
            int cur=0,cnt=0;
            for(int i=1;i<=n;i++)
                if((a[i]>>bit)&1)
                {
                    cur|=a[i];
                    ++cnt;
                }

            int need=(full&(~cur))>>bit<<bit;
            if(dp[need]!=INF) minn=min(minn,cnt+dp[need]);
        }

    cout<<n-minn<<endl;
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