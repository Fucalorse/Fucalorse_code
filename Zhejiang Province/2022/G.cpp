#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;
const double EPS=1e-7;

int sgn(double x)
{
    if(fabs(x)<=EPS) return 0;
    if(x>EPS) return 1;
    return -1;
}

struct point
{
    LL x,y;
}op[MAX],S,T;

struct node
{
    int id;
    double val;
    bool operator<(const node &other)const { return sgn(val-other.val)>0; }
};

int n;
LL v1,v2;

double Dist(const point &a,const point &b)
{
    double dx=a.x-b.x,dy=a.y-b.y;
    return sqrt(dx*dx+dy*dy);
}

void solve()
{
    cin>>n;
    
    for(int i=1;i<=n;i++)
        cin>>op[i].x>>op[i].y;
    cin>>S.x>>S.y>>T.x>>T.y;
    cin>>v1>>v2;
    op[0]=S,op[n+1]=T;

    vector<int>rest={0};
    for(int i=1;i<=n;i++)
        rest.push_back(i);
    rest.push_back(n+1);

    priority_queue<node>q;
    vector<double>dist(n+2,1e30);
    vector<bool>vis(n+2,false);
    q.push({0,0.00});
    dist[0]=0;
    while(q.size())
    {
        auto [id,val]=q.top();q.pop();
        if(vis[id]) continue;
        vis[id]=true;

        for(auto &to:rest)
        {
            if(to==id) continue;
            double cost;
            if(id==0) cost=Dist(op[id],op[to])/v1;
            else
            {
                double interval_dist=Dist(op[id],op[to]);
                if(sgn(3*v2-interval_dist)>=0) cost=interval_dist/v2;
                else cost=3+(interval_dist-3*v2)/v1;
            }

            if(dist[id]+cost<dist[to])
            {
                dist[to]=dist[id]+cost;
                if(!vis[to]) q.push({to,dist[to]});
            }
        }
    }

    cout<<fixed<<setprecision(20);
    cout<<dist[n+1]<<endl;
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