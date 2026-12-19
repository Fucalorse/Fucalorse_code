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
    
    int ans=0;
    for(int l=1,r=1;l<=n;l=r)
    {
        while(r<=n&&a[l]==a[r]) ++r;
        int cnt=r-l;
        for(int i=r;i<=n;i++)
            if(a[i]%a[l]==0) ++cnt;
        ans=max(ans,cnt);
    }

    cout<<n-ans<<endl;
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