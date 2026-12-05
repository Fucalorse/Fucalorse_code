#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n;
string s;

void solve()
{
    cin>>n>>s;s=' '+s;

    vector<vector<int>>dp(n+1,vector<int>(6,0));
    for(int i=1;i<=n;i++)
    {
        for(int j=0;j<=5;j++)
            dp[i][j]=dp[i-1][j];

        if(s[i]=='2')
        {
            dp[i][1]=i;
            dp[i][3]=dp[i-1][2];
        }
        else if(s[i]=='0') dp[i][2]=dp[i-1][1];
        else if(s[i]=='5') dp[i][4]=dp[i-1][3];
        else if(s[i]=='6') dp[i][5]=dp[i-1][3];
    }

    // for(int i=1;i<=n;i++)
    //     cout<<dp[i][4]<<' '<<dp[i][5]<<endl;

    vector<LL>suf(n+2,0LL),diff(n+2,0LL);
    for(int i=n;i>=1;i--)
    {
        int l=dp[i][5]+1,r=dp[i][4];
        if(l<=r)
        {
            ++diff[l];
            --diff[r+1];
            suf[i]=r-l+1;
        }
    }

    for(int i=1;i<=n;i++)
        diff[i]+=diff[i-1];

    LL bad=0;
    vector<LL>ans(n+1);
    for(int i=n;i>=1;i--)
    {
        bad+=suf[i];
        ans[i]=1LL*i*(n-i+1)-bad;
        bad-=diff[i];
    }

    for(int i=1;i<=n;i++)
        cout<<ans[i]<<' ';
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