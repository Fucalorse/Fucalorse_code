#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,m;

void solve()
{
    cin>>n>>m;

    if(n==m)
    {
        if(n<=4) cout<<'*'<<endl;
        else cout<<1<<' '<<2<<endl;
    }
    else
    {
        if(n==2||m==2) cout<<'*'<<endl;
        else cout<<1<<' '<<1<<endl;
    }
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