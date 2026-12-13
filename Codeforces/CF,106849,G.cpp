#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,m;
int a[MAX];

void solve()
{
    cin>>n>>m;

    vector<int>pre(n+1,0),cnt(n+1,0);
    for(int i=1;i<=m;i++)
    {
        cin>>a[i];
        int to=pre[a[i]]?pre[a[i]]:a[i]%n+1;
        ++cnt[to];
        pre[to]=a[i];
    }

    for(int i=1;i<=n;i++)
        cout<<cnt[i]<<' ';
    cout<<endl;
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