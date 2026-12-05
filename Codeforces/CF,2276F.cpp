#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,k;
int p[MAX];

void solve()
{
    cin>>n>>k;

    for(int i=1;i<=n;i++)
        cin>>p[i];

    int other=0,maxn=0,max_cnt=0;
    vector<int>rest;
    vector<bool>vis(n+1,false);
    for(int i=1;i<=n;i++)
    {
        if(vis[i]) continue;

        vis[i]=true;
        int cnt=1;
        for(int cur=p[i];cur!=i;cur=p[cur])
        {
            ++cnt;
            vis[cur]=true;
        }

        if(cnt==1) ++other;
        else
        {
            if(cnt==k+1) ++max_cnt;
            else if(cnt<=k) rest.push_back(cnt);
        }
        maxn=max(maxn,cnt);
    }

    if(maxn>k+1)
    {
        cout<<"Bob"<<endl;
        return;
    }

    if(k==1)
    {
        if(maxn==2&&other%2==0) cout<<"Bob"<<endl;
        else cout<<"Alice"<<endl;
        return;
    }

    if(maxn==k+1)
    {
        if(max_cnt>1)
        {
            cout<<"Bob"<<endl;
            return;
        }

        int sum=accumulate(rest.begin(),rest.end(),0)+other%(k+1);
        if(sum>=1&&sum<=k) cout<<"Alice"<<endl;
        else cout<<"Bob"<<endl;
    }
    else
    {
        if(maxn==2)
        {
            cout<<"Alice"<<endl;
            return;
        }

        int sum=0;
        vector<int>dp(k+1);
        for(auto &cur:rest)
        {
            if(cur>2) sum+=cur;
            for(int i=k;i>=cur;i--)
                dp[i]=max(dp[i],dp[i-cur]+cur-1);
        }

        if(sum<=k)
        {
            cout<<"Alice"<<endl;
            return;
        }

        if(accumulate(rest.begin(),rest.end(),0)-(int)rest.size()-dp[k]<=k) cout<<"Alice"<<endl;
        else cout<<"Bob"<<endl;
    }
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