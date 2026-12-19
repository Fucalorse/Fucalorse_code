#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n;
int a[MAX],d[MAX];

bool checkBoundary(int u,int v,int mid)
{
    if(u==1&&v==n) return false;
    if(u==1)
    {
        if(abs(2*a[u]-a[v+1])<=mid) return true;
        return false;
    }

    if(v==n)
    {
        if(abs(2*a[v]-a[u-1])<=mid) return true;
        return false;
    }

    return abs(2*a[u]-a[v+1])<=mid&&abs(2*a[v]-a[u-1])<=mid;
}

bool check(int mid)
{
    int L=-1,R=-1,cnt=0;
    for(int i=1;i<n;i++)
    {
        if(abs(a[i]-a[i+1])<=mid) continue;

        ++cnt;
        if(L==-1) L=i;
        else R=i;
    }
    
    if(cnt>2) return false;

    if(cnt==0) return true;
    else if(cnt==1)
    {
        int pos=L;
        for(int i=pos,maxn=0;i>=1;i--)
        {
            if(checkBoundary(i,pos,mid)) return true;
            maxn=max(maxn,2*d[i-1]);
            if(maxn>mid) break;
        }
        
        pos=L+1;
        for(int i=pos,maxn=0;i<=n;i++)
        {
            if(checkBoundary(pos,i,mid)) return true;
            maxn=max(maxn,2*d[i]);
            if(maxn>mid) break;
        }

        return false;
    }
    else
    {
        for(int cur=L+1;cur<R;cur++)
            if(2*d[cur]>mid) return false;
        return checkBoundary(L+1,R,mid);
    }
}

void solve()
{
    cin>>n;

    int maxn=0;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        maxn=max(maxn,a[i]);
    }

    for(int i=1;i<n;i++)
        d[i]=abs(a[i]-a[i+1]);

    int l=0,r=maxn;
    while(l<=r)
    {
        int mid=(l+r)>>1;
        if(check(mid)) r=mid-1;
        else l=mid+1;
    }

    cout<<l<<endl;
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

//g++ test.cpp -O2 -o out && ./out < fufu.txt