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

    int maxn=0,sum=0;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        maxn=max(maxn,a[i]);
        sum+=a[i];
    }

    if(maxn==1)
    {
        cout<<-1<<endl;
        return;
    }

    int cnt=0;
    for(int i=2;i<=n-1;i++)
        cnt+=a[i]==1;

    int ans=sum-1;
    if(cnt==n-2) ans-=cnt;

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