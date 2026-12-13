#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

struct Bit
{
    private:
        int n;
        vector<int>op;
    public:
        Bit(int _n):n(_n),op(_n+1){}

        void update(int pos,int k)
        {
            for(int i=pos;i<=n;i+=i&-i)
                op[i]=max(op[i],k);
        }

        int query(int pos)
        {
            int ans=0;
            for(int i=pos;i;i-=i&-i)
                ans=max(ans,op[i]);
            return ans;
        }
};

struct data_num
{
    int x,y;
    bool operator<(const data_num& a)const
    {
        if(x!=a.x) return x<a.x;
        return y<a.y;
    }
}op[MAX];

int n;

void solve()
{
    cin>>n;
    
    int maxn=0;
    for(int i=1;i<=n;i++)
    {
        cin>>op[i].x>>op[i].y;
        maxn=max(maxn,op[i].y);
    }

    sort(op+1,op+n+1);

    Bit fu(maxn);
    int ans=0;
    vector<int>dp(n+1,0);
    for(int i=1;i<=n;i++)
    {
        dp[i]=fu.query(op[i].y)+1;
        fu.update(op[i].y,dp[i]);
        ans=max(ans,dp[i]);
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