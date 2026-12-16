#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,m;
string p,q;

void solve()
{
    cin>>n>>m>>p>>q;

    map<char,int>cnt;
    for(auto &c:p)
        ++cnt[c];
    for(auto &c:q)
        --cnt[c];

    vector<char>wait={'s','i','x'};
    for(auto &[type,val]:cnt)
    {
        if(val==0) continue;
        if(find(wait.begin(),wait.end(),type)==wait.end())
        {
            cout<<"NO"<<endl;
            return;
        }
    }
    
    for(auto &cur:wait)
        if(cnt[cur]!=1)
        {
            cout<<"NO"<<endl;
            return;
        }

    cout<<"YES"<<endl;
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