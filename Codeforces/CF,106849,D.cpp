#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

string s;

void solve()
{
    cin>>s;
    int n=(int)s.size();s=' '+s;

    int cnt=0;
    for(int i=1;i<=n;i++)
        cnt+=s[i]=='1';

    int maxn=-INF,minn=INF;
    for(int i=1;i<=n;i++)
    {
        if((s[i]=='1'&&(i-1)%2==0)||(s[i]=='0'&&(i-1)%2==1)) cnt=n-cnt+1;
        else cnt=n-1-cnt;

        // cout<<cnt<<endl;
        maxn=max(maxn,cnt);
        minn=min(minn,cnt);
    }

    cout<<minn<<' '<<maxn<<endl;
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