#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
#include <immintrin.h>
using namespace std;
constexpr double pi=M_PI, rad=pi/180;
struct V {
    double x,y,z;
    V operator+(V v)const{return {x+v.x,y+v.y,z+v.z};}
    V operator-(V v)const{return {x-v.x,y-v.y,z-v.z};}
    V operator*(double k)const{return {x*k,y*k,z*k};}
    double dot(V v)const{return x*v.x+y*v.y+z*v.z;}
    V cross(V v)const{return {y*v.z-z*v.y,z*v.x-x*v.z,x*v.y-y*v.x};}
    V unit()const{return *this*(1/sqrt(dot(*this)));}
};
V polar(double r,double a,double z=0){return {r*cos(a),r*sin(a),z};}
struct Params {int n;double t,c,p,s,l,g=.04;}; // girdle at the mains, fraction of diameter
struct Plane {V v;double h;};
struct Gem {
    Params q;
    vector<Plane> planes;
    static constexpr int maxp=256;
    alignas(32) double X[maxp],Y[maxp],Z[maxp],H[maxp];
    int count;
    double top,base,minG;
    void add(V a,V b,V c){
        V v=(b-a).cross(c-a).unit();
        if(v.dot(a)<0)v=v*(-1);
        planes.push_back({v,v.dot(a)});
    }
    Gem(Params params):q(params){
        auto [n,t,c,p,s,l,g]=q;
        double a=pi/n, u=cos(a),r=t*u+s*(1-t*u),tc=tan(c*rad),tp=tan(p*rad);
        top=g+(1-t)*tc;base=-g-tp;
        planes.push_back({{0,0,1},top});
        for(int i=0;i<n;++i){
            double f=2*i*a;
            V m=polar(1,f,g),b=polar(1,f,-g), T=polar(t,f,top);
            V star=polar(r,f+a,g+(1-r*u)*tc), joint=polar(1-l,f+a,-g-(1-(1-l)*u)*tp);
            add(m,T,star);
            add(star,T,polar(t,f+2*a,top));
            add(b,joint,{0,0,base});
            for(int j:{0,2}){
                add(star,polar(1,f+a,g),polar(1,f+j*a,g));
                add(joint,polar(1,f+a,-g),polar(1,f+j*a,-g));
            }
        }
        minG=g;
        for(int i=0;i<8*n;++i){
            V xy=polar(1,i*a/4);
            double high=1,low=-1;
            for(auto [v,h]:planes){
                double z=(h-v.dot(xy))/v.z;
                if(v.z>0)high=min(high,z);else low=max(low,z);
            }
            minG=min(minG,(high-low)*.5);
        }
        for(int i=0;i<8*n;++i)planes.push_back({polar(1,(i+.5)*a/4),cos(a/8)});
        count=planes.size();
        assert(count<=maxp && minG>0);
        for(int i=0;i<(count+3)/4*4;++i){
            auto [v,h]=planes[i%count];
            X[i]=v.x;Y[i]=v.y;Z[i]=v.z;H[i]=h;
        }
    }
    // Exit from inside a convex polyhedron. Compare distance ratios without division.
    int hit(V& o,V d)const{
        using D=__m256d;
        D ox=_mm256_set1_pd(o.x),oy=_mm256_set1_pd(o.y),oz=_mm256_set1_pd(o.z);
        D dx=_mm256_set1_pd(d.x),dy=_mm256_set1_pd(d.y),dz=_mm256_set1_pd(d.z);
        D A=_mm256_set1_pd(10), B=_mm256_set1_pd(1), idx=_mm256_setzero_pd();
        for(int i=0;i<count;i+=4){
            D x=_mm256_load_pd(X+i),y=_mm256_load_pd(Y+i),z=_mm256_load_pd(Z+i);
            D num=_mm256_load_pd(H+i)-(x*ox+y*oy+z*oz),den=x*dx+y*dy+z*dz;
            D valid=_mm256_cmp_pd(den,_mm256_set1_pd(1e-12),_CMP_GT_OQ);
            D m=_mm256_and_pd(valid,_mm256_cmp_pd(num*B,den*A,_CMP_LT_OQ));
            A=_mm256_blendv_pd(A,num,m); B=_mm256_blendv_pd(B,den,m);
            idx=_mm256_blendv_pd(idx,_mm256_set1_pd(i),m);
        }
        int j=0;
        for(int k=1;k<4;++k) if(A[k]*B[j]<A[j]*B[k])j=k;
        o=o+d*(A[j]/B[j]);
        return (int(idx[j])+j)%count;
    }
};
double indexAt(double nm){
    double x=nm*nm*1e-6;
    return sqrt(1+.3306*x/(x-.175*.175)+4.3356*x/(x-.106*.106));
}
double fresnel(double ci,double ct,double ratio){
    double s=(ratio*ci-ct)/(ratio*ci+ct),p=(ci-ratio*ct)/(ci+ratio*ct);
    return .5*(s*s+p*p);
}
// 'eye' points toward viewer. 'o' is in the z=0 girdle plane, within the rim.
template<class F> double trace(const Gem& gem,V o,V eye,double n,int limit,double eps,F record){
    V v=gem.planes[gem.hit(o,eye)].v;
    double ci=v.dot(eye),ct=sqrt(1-(1-ci*ci)/(n*n)),f=fresnel(ci,ct,1/n);
    record(v*(2*ci)-eye,f);
    V d=(v*ci-eye)*(1/n)-v*ct;
    double w=1-f;
    for(int k=0;k<limit && w>eps;++k){
        v=gem.planes[gem.hit(o,d)].v;
        ci=v.dot(d);
        double h=1-n*n*(1-ci*ci);
        if(h>0){
            ct=sqrt(h);f=fresnel(ci,ct,n);
            record(d*n+v*(ct-n*ci),w*(1-f));
            w*=f;
        }
        d=d-v*(2*ci);
    }
    return w;
}
struct Pose {
    V ex,ey,eye;
    Pose(double phi,double tilt){
        V a=polar(1,phi);
        eye=a*sin(tilt)+V{0,0,cos(tilt)};
        ey={-a.y,a.x,0};ex=ey.cross(eye);
    }
    V world(V d) const {return {d.dot(ex),d.dot(ey),d.dot(eye)};}
};
