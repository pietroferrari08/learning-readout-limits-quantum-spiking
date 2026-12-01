// Phase 04 exploratory two-cell benchmark. Build with c++ -O3 -std=c++17.
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

constexpr int N = 10;
constexpr double PI = 3.14159265358979323846;
constexpr double PERTURBATION = .18;
constexpr int ROLLOUTS = 64;
using Vec = std::array<double, N>;
struct D {
    double v;
    Vec g{};
    D(double value = 0) : v(value) {}
};
D operator+(const D& a, const D& b) {
    D r(a.v+b.v); for (int i=0;i<N;++i) r.g[i]=a.g[i]+b.g[i]; return r;
}
D operator-(const D& a, const D& b) {
    D r(a.v-b.v); for (int i=0;i<N;++i) r.g[i]=a.g[i]-b.g[i]; return r;
}
D operator*(const D& a, const D& b) {
    D r(a.v*b.v); for (int i=0;i<N;++i) r.g[i]=a.g[i]*b.v+a.v*b.g[i]; return r;
}
D operator/(const D& a, const D& b) {
    D r(a.v/b.v); for (int i=0;i<N;++i) r.g[i]=(a.g[i]-r.v*b.g[i])/b.v; return r;
}
D chain(const D& a, double value, double derivative) {
    D r(value); for (int i=0;i<N;++i) r.g[i]=derivative*a.g[i]; return r;
}
D sin(const D& a) { return chain(a,std::sin(a.v),std::cos(a.v)); }
D cos(const D& a) { return chain(a,std::cos(a.v),-std::sin(a.v)); }
D tanh(const D& a) { double v=std::tanh(a.v); return chain(a,v,1-v*v); }
D logistic(const D& a) {
    double v=1/(1+std::exp(-a.v)); return chain(a,v,v*(1-v));
}
struct Z { D r, i; };
Z operator+(const Z& a,const Z& b) { return {a.r+b.r,a.i+b.i}; }
Z operator*(const Z& a,const Z& b) { return {a.r*b.r-a.i*b.i,a.r*b.i+a.i*b.r}; }
D norm(const Z& a) { return a.r*a.r+a.i*a.i; }
using State = std::array<Z,2>;
using Matrix = std::array<State,2>;
using Pair = std::array<State,2>;
enum Family { Coherent, Dephased, Classical };
enum Method { Exact, MarginalNll, Score, SPSA };

struct Model {
    Family family;
    Matrix table[2][3][2][2]{};
    // cut=1 suppresses sender-to-receiver edge, cut=2 suppresses the return edge.
    Model(Family f, const Vec& theta, int seed, int cut=0, bool derivatives=true,
          int shift_unit=-1, int shift_gate=-1, double offset=0) : family(f) {
        for (int i=0;i<2;++i) {
            D w[5];
            for (int j=0;j<5;++j) {
                w[j]=theta[5*i+j]; if (derivatives) w[j].g[5*i+j]=1;
            }
            D b=tanh(w[0]), g=1.8*tanh(w[1]), r=1.5*tanh(w[2]);
            if ((cut==1 && i==1)||(cut==2 && i==0)) r=0;
            double sign=((seed+i)%2==0)?1:-1;
            D beta=sign*(PI/4+(PI/8)*tanh(w[3])), gamma=PI/4+(PI/8)*tanh(w[4]);
            if (i==shift_unit && shift_gate==1) beta=beta+offset;
            if (i==shift_unit && shift_gate==2) gamma=gamma+offset;
            for (int x=-1;x<=1;++x) for (int prev=0;prev<2;++prev) {
                D h=b+g*x+r*prev;
                for (int from=0;from<2;++from) {
                    if (family==Classical) {
                        int memory=2*from-1;
                        D pn=logistic(2*h+4*tanh(w[3])*memory);
                        D pe=logistic(2*h+4*tanh(w[4])*memory*(1+2*x));
                        for (int s=0;s<2;++s) for (int to=0;to<2;++to)
                            table[i][x+1][prev][s][to][from].r=(s?pe:1-pe)*(to?pn:1-pn);
                        continue;
                    }
                    D t=(PI/4)*(1+tanh(h));
                    if (i==shift_unit && shift_gate==0) t=t+offset/2;
                    D cb=cos(beta/2), sb=sin(beta/2);
                    State memory = from ? State{{{0-sb,0},{cb,0}}} : State{{{cb,0},{sb,0}}};
                    State ancilla{{{cos(t),0},{0,0-sin(t)}}};
                    Z cc{cos(gamma),0}, ss{0,0-sin(gamma)};
                    for (int s=0;s<2;++s) for (int to=0;to<2;++to) {
                        Z k=cc*(ancilla[s]*memory[to])+ss*(ancilla[to]*memory[s]);
                        table[i][x+1][prev][s][to][from]=family==Coherent?k:Z{norm(k),0};
                    }
                }
            }
        }
    }
    State apply(int unit,int x,int prev,int s,const State& state) const {
        const Matrix& k=table[unit][x+1][prev][s];
        return {{k[0][0]*state[0]+k[0][1]*state[1],k[1][0]*state[0]+k[1][1]*state[1]}};
    }
    D mass(const State& state) const {
        return family==Coherent ? norm(state[0])+norm(state[1]) : state[0].r+state[1].r;
    }
};
State ground() { return {{{1,0},{0,0}}}; }
int input(int unit,int t,int length,int a,int cue) {
    if (unit==1) return t==length-1 ? cue : 0;
    if (t==0) return a;
    return t==1 ? -a : 0;
}
int target(int a,int q) { return a==q; }
struct Draw {
    double p,reward,expected;
    Vec raw{},centered{},conditional{};
};
Draw score(const D& m0,const D& m1,const D& p,bool observed,bool desired) {
    D selected=observed?p:1-p, success=desired?p:1-p;
    Draw out{p.v,double(observed==desired),success.v};
    for (int i=0;i<N;++i) {
        double pre=m0.g[i]/m0.v+m1.g[i]/m1.v;
        double all=pre+selected.g[i]/selected.v;
        out.raw[i]=out.reward*all;
        out.centered[i]=(out.reward-.5)*all;
        out.conditional[i]=(out.expected-.5)*pre+success.g[i];
    }
    return out;
}
double norm2(const Vec& a) { double out=0; for (double x:a) out+=x*x; return out; }
struct GradientStats {
    std::array<double,3> second{};
    std::array<Vec,3> first{};
    void add(const Draw& draw,double mass) {
        std::array<Vec,3> values{draw.raw,draw.centered,draw.conditional};
        for (int i=0;i<3;++i) {
            second[i]+=mass*norm2(values[i]);
            for(int j=0;j<N;++j) first[i][j]+=mass*values[i][j];
        }
    }
};
struct ExactStats {
    D p;
    double activity=0, mX=0, mY=0, mZ=0;
};
void enumerate(const Model& net, int length, int a, int q, int t, int first, int second,
               const Pair& state, ExactStats& out, GradientStats* gradient=nullptr) {
    if (t==length-1) {
        double sender=net.mass(state[0]).v;
        D ones=net.mass(net.apply(1,q,first,1,state[1]));
        out.p=out.p+net.mass(state[0])*ones;
        out.activity+=sender*ones.v;
        if (gradient && sender>0 && net.mass(state[1]).v>0) {
            D m0=net.mass(state[0]), m1=net.mass(state[1]), p=ones/m1;
            for(int v=0;v<2;++v) {
                double weight=m0.v*m1.v*(v?p.v:1-p.v)/4;
                if (weight>0) gradient->add(score(m0,m1,p,v,target(a,q)),weight);
            }
        }
        const auto& u=state[1][0]; const auto& v=state[1][1];
        if (net.family==Coherent) {
            out.mX+=sender*2*(u.r.v*v.r.v+u.i.v*v.i.v);
            out.mY+=sender*2*(u.r.v*v.i.v-u.i.v*v.r.v);
            out.mZ+=sender*(norm(u).v-norm(v).v);
        } else {
            out.mZ+=sender*(u.r.v-v.r.v);
        }
        return;
    }
    for (int s=0;s<2;++s) for (int v=0;v<2;++v) {
        Pair next{net.apply(0,input(0,t,length,a,q),second,s,state[0]),
                  net.apply(1,0,first,v,state[1])};
        out.activity+=(s+v)*net.mass(next[0]).v*net.mass(next[1]).v;
        enumerate(net,length,a,q,t+1,s,v,next,out,gradient);
    }
}
ExactStats exact(const Model& net,int length,int a,int q) {
    ExactStats out; enumerate(net,length,a,q,0,0,0,{ground(),ground()},out); return out;
}
D exact_objective(const Model& net,int length,bool nll=false) {
    D objective;
    for (int a:{-1,1}) for (int q:{-1,1}) {
        D p=exact(net,length,a,q).p;
        D success=target(a,q)?p:1-p;
        objective=objective+(nll?chain(success,std::log(success.v),1/success.v):success)/4;
    }
    return objective;
}

using RNG=std::mt19937_64;
double uni(RNG& rng) { return double(rng() >> 11)*0x1.0p-53; }
int sign(RNG& rng) { return uni(rng)<.5?-1:1; }
Draw sample(const Model& net,int length,int a,int q,RNG& rng) {
    Pair state{ground(),ground()};
    int previous[2]={0,0}, chosen[2];
    for (int t=0;t<length-1;++t) {
        for (int i=0;i<2;++i) {
            State one=net.apply(i,input(i,t,length,a,q),previous[1-i],1,state[i]);
            double p=net.mass(one).v/net.mass(state[i]).v;
            chosen[i]=uni(rng)<p;
            state[i]=chosen[i]?one:net.apply(i,input(i,t,length,a,q),previous[1-i],0,state[i]);
        }
        previous[0]=chosen[0]; previous[1]=chosen[1];
    }
    D m0=net.mass(state[0]),m1=net.mass(state[1]);
    D p=net.mass(net.apply(1,q,previous[0],1,state[1]))/m1;
    return score(m0,m1,p,uni(rng)<p.v,target(a,q));
}
Vec initialize(int seed) {
    RNG rng(3300+seed); Vec t;
    for (int i=0;i<N;++i) t[i]=(uni(rng)-.5)*.8;
    for (int i=0;i<2;++i) { t[5*i+1]+=.7; t[5*i+2]+=((seed+i)%2==0)?.55:-.55; }
    return t;
}
using Points=std::vector<std::array<double,2>>;
Points diagnostics(const Model& net,int length,int draws,int seed) {
    Points points; points.reserve(draws); RNG rng(seed);
    for (int n=0;n<draws;++n) {
        int a=sign(rng),q=sign(rng);
        points.push_back({sample(net,length,a,q,rng).p,double(target(a,q))});
    }
    return points;
}
std::array<double,2> threshold(Points points) {
    std::sort(points.begin(),points.end(),[](auto a,auto b){return a[0]<b[0];});
    int negatives=0; for(auto p:points) negatives+=p[1]==0;
    int correct=int(points.size())-negatives, best=-1; std::array<double,2> rule;
    auto test=[&](double cut) {
        bool aligned=2*correct>=int(points.size());
        int achievable=aligned?correct:int(points.size())-correct;
        if (achievable>best) { best=achievable; rule={cut,double(aligned)}; }
    };
    test(-1);
    for (size_t i=0;i<points.size();++i) {
        correct+=points[i][1]==0?1:-1;
        if (i+1==points.size()) test(2);
        else if (points[i][0]!=points[i+1][0])
            test(points[i+1][0]); // Predicate is p >= cut, keeping ties together.
    }
    return rule;
}
struct Scores { double test,p,mem,activity,feed,cut; };
Scores evaluate(Family f,const Vec& theta,int seed,int length) {
    Model net(f,theta,seed,0,false);
    auto rule=threshold(diagnostics(net,length,768,45500+seed));
    RNG rng(55500+seed); double correct=0, probe=0;
    for (int n=0;n<3072;++n) {
        int a=sign(rng),q=sign(rng);
        auto d=sample(net,length,a,q,rng);
        correct+=d.reward; probe+=((d.p>=rule[0])==bool(rule[1]))==bool(target(a,q));
    }
    double dx=0,dy=0,dz=0,activity=0;
    for(int a:{-1,1}) for(int q:{-1,1}) {
        auto r=exact(net,length,a,q);
        dx+=a*r.mX/2; dy+=a*r.mY/2; dz+=a*r.mZ/2; activity+=r.activity/4;
    }
    return {correct/3072,probe/3072,.5+std::sqrt(dx*dx+dy*dy+dz*dz)/4,
            activity/(2*(length-1)+1),
            exact_objective(Model(f,theta,seed,2,false),length).v,
            exact_objective(Model(f,theta,seed,1,false),length).v};
}
void variance(const Model& net,int length) {
    Vec oracle=exact_objective(net,length).g;
    GradientStats stats;
    for(int a:{-1,1}) for(int q:{-1,1}) {
        ExactStats discarded;
        enumerate(net,length,a,q,0,0,0,{ground(),ground()},discarded,&stats);
    }
    std::cout<<"{\"norm\":"<<std::sqrt(norm2(oracle))<<",\"trace\":[";
    for(int i=0;i<3;++i) {
        for(int j=0;j<N;++j)
            if(std::abs(stats.first[i][j]-oracle[j])>1e-11)
                throw std::runtime_error("mean score differs from exact gradient");
        std::cout<<(i?",":"")<<stats.second[i]-norm2(stats.first[i]);
    }
    std::cout<<"]}";
}
void scores_json(Scores r) {
    std::cout<<"{\"sampled\":"<<r.test<<",\"probability\":"<<r.p
             <<",\"memory\":"<<r.mem<<",\"activity\":"<<r.activity
             <<",\"no_return\":"<<r.feed<<",\"no_forward\":"<<r.cut<<"}";
}
void run(Family f,Method method,int seed,int length,int steps,int batch,bool minimal) {
    Vec theta=initialize(seed), m{},v{};
    RNG rng(77100+seed), measurements(78100+seed);
    Model init(f,theta,seed);
    auto started=std::chrono::steady_clock::now();
    std::cout<<"{\"family\":"<<f<<",\"method\":"<<method<<",\"seed\":"<<seed
             <<",\"length\":"<<length<<",\"steps\":"<<steps<<",\"batch\":"<<batch
             <<",\"curve\":["<<exact_objective(init,length).v;
    for (int t=1;t<=steps;++t) {
        Vec grad{};
        Model net(f,theta,seed);
        if (method==Exact || method==MarginalNll)
            grad=exact_objective(net,length,method==MarginalNll).g;
        else if (method==Score) {
            for (int n=0;n<batch;++n) {
                int a=sign(rng),q=sign(rng); auto d=sample(net,length,a,q,measurements);
                for (int j=0;j<N;++j) grad[j]+=d.conditional[j]/batch;
            }
        } else {
            Vec perturb{}, plus=theta, minus=theta;
            const double delta=PERTURBATION;
            for (int j=0;j<N;++j) {
                perturb[j]=sign(measurements); plus[j]+=delta*perturb[j]; minus[j]-=delta*perturb[j];
            }
            Model nplus(f,plus,seed,0,false), nminus(f,minus,seed,0,false);
            double diff=0;
            for (int n=0;n<batch/2;++n) {
                int a=sign(rng),q=sign(rng);
                double high=sample(nplus,length,a,q,measurements).reward;
                double low=sample(nminus,length,a,q,measurements).reward;
                diff+=(high-low)/(batch*delta);
            }
            for (int j=0;j<N;++j) grad[j]=diff*perturb[j];
        }
        for(int j=0;j<N;++j) {
            m[j]=.9*m[j]+.1*grad[j]; v[j]=.999*v[j]+.001*grad[j]*grad[j];
            theta[j]+=.05*(m[j]/(1-std::pow(.9,t)))/(std::sqrt(v[j]/(1-std::pow(.999,t)))+1e-8);
        }
        if(t%(steps/4)==0) std::cout<<","<<exact_objective(Model(f,theta,seed,0,false),length).v;
    }
    auto finished=std::chrono::steady_clock::now();
    std::cout<<"],\"training_seconds\":"<<std::chrono::duration<double>(finished-started).count();
    if(!minimal) {
        std::cout<<",\"before\":"; scores_json(evaluate(f,initialize(seed),seed,length));
        std::cout<<",\"after\":"; scores_json(evaluate(f,theta,seed,length));
        std::cout<<",\"variance_before\":"; variance(init,length);
        std::cout<<",\"variance_after\":"; variance(Model(f,theta,seed),length);
        std::cout<<",\"theta\":[";
        for (int i=0;i<N;++i) std::cout<<(i?",":"")<<theta[i];
        std::cout<<"]";
    }
    std::cout<<"}\n";
}
void check() {
    for(Family f:{Coherent,Dephased,Classical}) for(bool nll:{false,true}) {
        Vec theta=initialize(0); D exactgrad=exact_objective(Model(f,theta,0),4,nll);
        for (int j=0;j<N;++j) {
            Vec high=theta,low=theta; high[j]+=1e-5; low[j]-=1e-5;
            double numerical=(exact_objective(Model(f,high,0,0,false),4,nll).v
                              -exact_objective(Model(f,low,0,0,false),4,nll).v)/2e-5;
            if(std::abs(numerical-exactgrad.g[j])>2e-8) throw std::runtime_error("gradient check");
        }
        Model net(f,theta,0,1,false);
        if(std::abs(exact_objective(net,4).v-.5)>1e-12) throw std::runtime_error("forward cut");
    }
    // Independently derived two-bin witness from Phase 02.
    Vec theta{};
    theta[1]=std::atanh((std::log(2.)/2)/1.8);
    theta[3]=std::atanh((std::atan(.5)-PI/4)/(PI/8));
    theta[4]=std::atanh((PI/3-PI/4)/(PI/8));
    Model coherent(Coherent,theta,1,0,false), dephased(Dephased,theta,1,0,false);
    for(int d:{-1,1}) {
        double signed_difference=0;
        for(int a:{-1,1}) for(int s=0;s<2;++s) for(int v=0;v<2;++v) {
            double p=coherent.mass(coherent.apply(0,d,0,v,coherent.apply(0,a,0,s,ground()))).v;
            double pbar=dephased.mass(dephased.apply(0,d,0,v,dephased.apply(0,a,0,s,ground()))).v;
            if(std::abs(p-pbar)>1e-12) throw std::runtime_error("witness dephasing check");
            if(s==0 && v==1) signed_difference+=a*p;
        }
        if(std::abs(signed_difference-(16-d+9*std::sqrt(5.))/128)>1e-12)
            throw std::runtime_error("archived two-bin gate check");
    }
    std::cout<<"Gradients, forward cut and archived gate witness passed.\n";
}
// At initialization, split SPSA variance into direction and rollout components.
void perturbation_diagnosis(int seed,int length) {
    Vec theta=initialize(seed), average{};
    Vec truth=exact_objective(Model(Coherent,theta,seed),length).g;
    double direction_second=0, rollout_variance=0;
    // Antipodal directions give identical score vectors and variances.
    constexpr int directions=1 << (N-1);
    for (int mask=0;mask<directions;++mask) {
        Vec direction{}, plus=theta, minus=theta;
        for (int j=0;j<N;++j) {
            direction[j]=(mask & (1 << j)) ? -1 : 1;
            plus[j]+=PERTURBATION*direction[j];
            minus[j]-=PERTURBATION*direction[j];
        }
        Model high(Coherent,plus,seed,0,false), low(Coherent,minus,seed,0,false);
        double diff=0, second=0;
        for (int a:{-1,1}) for (int q:{-1,1}) {
            double u=exact(high,length,a,q).p.v, v=exact(low,length,a,q).p.v;
            if (!target(a,q)) {u=1-u; v=1-v;}
            diff+=(u-v)/4;
            // Both sides see the same input pair, with independent measurements.
            second+=(u*(1-u)+v*(1-v)+(u-v)*(u-v))/4;
        }
        double estimate=diff/(2*PERTURBATION);
        for(int j=0;j<N;++j) average[j]+=estimate*direction[j]/directions;
        direction_second+=N*estimate*estimate/directions;
        rollout_variance+=N*(second-diff*diff)/
            (directions*(ROLLOUTS/2)*4*PERTURBATION*PERTURBATION);
    }
    Vec error=average; for(int j=0;j<N;++j) error[j]-=truth[j];
    std::cout<<"{\"seed\":"<<seed<<",\"length\":"<<length<<",\"direction_trace\":"
             <<direction_second-norm2(average)<<",\"rollout_trace\":"<<rollout_variance
             <<",\"mean_norm\":"<<std::sqrt(norm2(average))
             <<",\"relative_mean_error\":"<<std::sqrt(norm2(error)/norm2(truth))<<"}\n";
}
#ifndef PHASE04_LIBRARY
int main(int argc,char** argv) {
    std::cout<<std::setprecision(12);
    std::string mode=argc>1?argv[1]:"";
    if(mode=="check") check();
    else if(mode=="feasibility") {
        for(Family f:{Coherent,Dephased,Classical}) for(int length:{4,5})
            run(f,Exact,0,length,80,ROLLOUTS,true);
    } else if(mode=="explore") {
        for (int seed:{0,1,2}) for (int length:{4,5}) for(Family f:{Coherent,Dephased,Classical})
            for(Method method:{Exact,MarginalNll,Score,SPSA})
                run(f,method,seed,length,160,ROLLOUTS,false);
    } else if(mode=="perturbation") {
        for(int seed:{0,1,2}) for(int length:{4,5}) perturbation_diagnosis(seed,length);
    } else {
        std::cerr<<"usage: recurrent_phase04 check|feasibility|explore|perturbation\n"; return 2;
    }
}
#endif
