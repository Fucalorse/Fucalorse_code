#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,limit;
int a[MAX];

void solve()
{
    cin>>n>>limit;
    --limit;

    for(int i=1;i<=n;i++)
        cin>>a[i];

    sort(a+1,a+n+1);

    LL base=0;
    for(int i=1;i<n;i++)
        base+=a[i];
        
    LL ans=base;
    for(int cur=1,r=1;cur*cur<=limit;++cur)
    {
        while(r<=n&&a[r]<cur) ++r;
        base-=n-r;
        ans=min(ans,base+max(0,a[n]-limit/cur));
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

//g++ test.cpp -O2 -o out && ./out < in.txt