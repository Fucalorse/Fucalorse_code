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

    sort(a+1,a+n+1);
    vector<LL>pre(n+2,0LL),suf(n+2,0LL);
    LL sum=0;
    for(int i=1;i<=n;i++)
    {
        LL now=1LL*(i-1)*a[i];
        pre[i]=now-sum;
        sum+=a[i];
    }

    sum=0;
    for(int i=n;i>=1;i--)
    {
        LL now=1LL*(n-i)*a[i];
        suf[i]=sum-now;
        sum+=a[i];
    }

    LL minCost=LINF,minStep=LINF;
    for(int i=1;i<=n;i++)
    {
        LL nowCost=pre[i]+suf[i],nowStep=a[i]-a[1]+a[n]-a[i];
        if(nowCost<minCost)
        {
            minCost=nowCost;
            minStep=nowStep;
        }
        
        if(nowCost==minCost&&nowStep<minStep) minStep=nowStep;
    }

    cout<<minCost<<' '<<minStep<<endl;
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