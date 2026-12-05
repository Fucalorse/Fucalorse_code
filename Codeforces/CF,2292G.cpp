#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int m;
LL k;
LL a[MAX];

void solve()
{
    cin>>m>>k;

    for(int i=1;i<=m;i++)
        cin>>a[i];

    sort(a+1,a+m+1);

    LL ans=-LINF;
    for(int len=1;len<=m;len<<=1)
    {
        vector<pair<int,int>>op;
        int cur=len,pos=0;
        while(cur>1)
        {
            op.push_back({cur>>1,pos-1});
            cur>>=1;
            ++pos;
        }

        op.push_back({1,pos});
        sort(op.begin(),op.end(),[&](const pair<int,int>& a,const pair<int,int>& b){
            return a.second>b.second;
        });

        // if(len==4)
        // {
        //     for(auto &[cnt,dx]:op)
        //         cout<<cnt<<' '<<dx<<endl;
        // }

        int l=1,r=m;
        LL now=-1LL*(len-1)*k;
        for(auto [cnt,dx]:op)
        {
            if(dx==0) continue;

            if(dx<0)
            {
                while(cnt--)
                {
                    now+=a[l]*dx;
                    l++;
                }
            }
            else
            {
                while(cnt--)
                {
                    now+=a[r]*dx;
                    r--;
                }
            }
        }

        // if(len==4) cout<<now<<endl;
        ans=max(ans,now);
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