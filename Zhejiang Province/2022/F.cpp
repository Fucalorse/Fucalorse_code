#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'
const int MAX=1e6+90;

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
                op[i]+=k;
        }

        int query(int pos)
        {
            int ans=0;
            for(int i=pos;i;i-=i&-i)
                ans+=op[i];
            return ans;
        }
};

struct Segment
{
    private:
        struct node
        {
            int l,r;
            int cnt;
            node()
            {
                l=r=0;
                cnt=0;
            }
        };

        int n;
        vector<int>root;
        vector<node>op;

        int dfs(int pre,int l,int r,const int &x,const int &k)
        {
            int cur=(int)op.size();
            op.push_back(op[pre]);
            op[cur].cnt+=k;
            if(l==r) return cur;

            int mid=(l+r)>>1;
            if(x<=mid) op[cur].l=dfs(op[pre].l,l,mid,x,k);
            else op[cur].r=dfs(op[pre].r,mid+1,r,x,k);

            return cur;
        }

        int query(int pre,int cur,int l,int r,const int &st,const int &ed)
        {
            if(r<st||l>ed) return 0;
            if(st<=l&&r<=ed) return op[cur].cnt-op[pre].cnt;

            int mid=(l+r)>>1;
            return query(op[pre].l,op[cur].l,l,mid,st,ed)+query(op[pre].r,op[cur].r,mid+1,r,st,ed);
        }
    public:
        Segment(int _n)
        {
            n=_n;
            root.push_back(0);
            op.emplace_back();
        }

        void update(int x,int k)
        {
            int pre=root.back(),now=(int)root.size();
            if(k==0)
            {
                root.push_back(pre);
                return;
            }
            root.push_back(0);
            root[now]=dfs(pre,1,n,x,k);
        }

        int get(int pre,int cur,int st,int ed)
        {
            if(st>ed) return 0;
            return query(root[pre],root[cur],1,n,st,ed);
        }
};

int n,m;
int p[MAX],C[MAX],A[MAX],B[MAX];

void cal_l()
{
    Bit fu(n);
    for(int i=1;i<=n;i++)
    {
        A[i]=fu.query(p[i]-1);
        fu.update(p[i],1);
    }
}

void cal_r()
{
    Bit fu(n);
    for(int i=n;i>=1;i--)
    {
        B[i]=fu.query(p[i]-1);
        fu.update(p[i],1);
    }
}

void solve()
{
    cin>>n;

    for(int i=1;i<=n;i++)
        cin>>p[i];

    cal_l(),cal_r();
    LL base=0;
    vector<Segment>fu(5,Segment(n));
    for(int i=1;i<=n;i++)
    {
        C[i]=min(A[i],B[i]);
        base+=C[i];
        int target;
        if(A[i]<B[i])
        {
            if(B[i]-A[i]==1) target=0;
            else target=1;
        }
        else if(A[i]>B[i])
        {
            if(A[i]-B[i]==1) target=2;
            else target=3;
        }
        else target=4;
        
        for(int col=0;col<=4;col++)
        {
            if(col==target) fu[col].update(p[i],1);
            else fu[col].update(p[i],0);
        }
    }

    auto get=[&](int u,int v)->int
    {
        int u_cntA=0,v_cntA=0;
        for(int col=0;col<=4;col++)
        {
            u_cntA+=fu[col].get(0,u-1,1,p[v]-1);
            v_cntA+=fu[col].get(0,v-1,1,p[u]-1);
        }
        if(p[u]>p[v]) v_cntA++;
        // if(p[u]>p[v]&&u==2&&v==6) cout<<u_cntA<<endl;

        int u_cntB=p[v]-1-u_cntA,v_cntB=p[u]-1-v_cntA;
        return min(u_cntA,u_cntB)-C[u]+min(v_cntA,v_cntB)-C[v];
    };

    cin>>m;
    while(m--)
    {
        int u,v;
        cin>>u>>v;
        if(u>v) swap(u,v);

        if(u==v) cout<<base<<endl;
        else
        {
            int minn=min(p[u],p[v]),maxn=max(p[u],p[v]);
            auto cal=[&](int col)->int { return fu[col].get(u-1,v,minn+1,maxn-1); };

            LL ans=0;
            if(p[u]<p[v])
            {
                int small_con=cal(0)+cal(1);
                int large_con=cal(3);
                int equal_con=cal(4);
                // cout<<small_con<<' '<<large_con<<' '<<equal_con<<' ';

                ans=base-small_con+large_con-equal_con+get(u,v);
            }
            else
            {
                int small_con=cal(2)+cal(3);
                int large_con=cal(1);
                int equal_con=cal(4);
                // cout<<small_con<<' '<<large_con<<' '<<equal_con<<' ';

                ans=base-small_con+large_con-equal_con+get(u,v);    
            }

            cout<<ans<<endl;
        }
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}

// g++ F.cpp -O2 -o out && ./out < in.txt