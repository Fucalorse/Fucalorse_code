#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
#define PI acos(-1)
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
    double x,y;
    point operator+(const point &other)const { return {x+other.x,y+other.y}; }
};

ostream& operator<<(ostream& out,const point &cur)
{
    out<<cur.x<<' '<<cur.y;
    return out;
}

point rotate(point cur,double alpha)
{
    double nx=cur.x*cos(alpha/180*PI)-cur.y*sin(alpha/180*PI);
    double ny=cur.x*sin(alpha/180*PI)+cur.y*cos(alpha/180*PI);
    return {nx,ny};
}

double cross(point a,point b) { return a.x*b.y-a.y*b.x; }

int ds,dt;

void solve()
{
    cin>>ds>>dt;

    int theta=min(abs(ds-dt),360-abs(ds-dt));
    point st={cos(1.00*ds/180*PI),sin(1.00*ds/180*PI)};
    point ed={cos(1.00*dt/180*PI),sin(1.00*dt/180*PI)};
    if(theta==0)
    {
        cout<<0<<endl;
        cout<<st<<endl;
        return;
    }

    if(theta<=90)
    {
        cout<<2<<endl;
        cout<<st<<endl;
        cout<<(st+ed)<<endl;
        cout<<ed<<endl;
    }
    else if(theta<=131)
    {
        double alpha=1.00*theta/2;
        double len=sqrt(1-pow(sin(alpha/180*PI)-0.5,2))+cos(alpha/180*PI);
        point a={len,0.5},b={len,-0.5};

        double rotateAngle;
        point na,nb;
        if(sgn(cross(st,ed))>0)
        {
            rotateAngle=alpha+ds;
            na=rotate(a,rotateAngle);
            nb=rotate(b,rotateAngle);
        }
        else
        {
            rotateAngle=-alpha+ds;
            na=rotate(b,rotateAngle);
            nb=rotate(a,rotateAngle);
        }

        cout<<3<<endl;
        cout<<st<<endl;
        cout<<nb<<endl;
        cout<<na<<endl;
        cout<<ed<<endl;
    }
    else
    {
        double alpha=1.00*theta/2;
        point up={cos(alpha/180*PI),sin(alpha/180*PI)};
        point down={cos(alpha/180*PI),-sin(alpha/180*PI)};
        point base={1,0};
        point p1=up+base,p2=down+base;

        cout<<4<<endl;
        cout<<st<<endl;
        if(sgn(cross(st,ed))>0)
        {
            double rotateAngle=alpha+ds;
            cout<<rotate(p2,rotateAngle)<<endl;
            cout<<rotate(base,rotateAngle)<<endl;
            cout<<rotate(p1,rotateAngle)<<endl;
        }
        else
        {
            double rotateAngle=-alpha+ds;
            cout<<rotate(p1,rotateAngle)<<endl;
            cout<<rotate(base,rotateAngle)<<endl;
            cout<<rotate(p2,rotateAngle)<<endl;
        }
        cout<<ed<<endl;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);

    cout<<fixed<<setprecision(20);
    int T=1;
    cin>>T;
    while(T--) solve();

    return 0;
}