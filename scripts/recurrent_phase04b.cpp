// Reuses the Phase 04 instrument, held-out evaluator and exact enumerator.
#define PHASE04_LIBRARY
#include "recurrent_phase04.cpp"

constexpr int updates=160, batch=64, pairs=batch/2;
constexpr std::array<int,6> seeds{0,1,2,3,4,5};
enum Estimator { Narrow, Wide, Shift, Terminal, Suffix };
using Grid=std::array<std::array<double,N>,N>;

void add(Vec& a,const Vec& b,double scale=1) {
    for (int j=0;j<N;++j) a[j]+=scale*b[j];
}
double dot(const Vec& a,const Vec& b) {
    double sum=0;
    for (int j=0;j<N;++j) sum+=a[j]*b[j];
    return sum;
}
struct Prefix {
    Pair state{ground(),ground()};
    int s=0,v=0;
};
Prefix next(const Model& net,const Prefix& h,int t,int length,int a,int q,int s,int v) {
    return {{net.apply(0,input(0,t,length,a,q),h.v,s,h.state[0]),
             net.apply(1,input(1,t,length,a,q),h.s,v,h.state[1])},s,v};
}
Prefix sample_next(const Model& net,const Prefix& h,int t,int length,int a,int q,RNG& rng) {
    auto p=next(net,h,t,length,a,q,1,1);
    int s=uni(rng)<net.mass(p.state[0]).v/net.mass(h.state[0]).v;
    int v=uni(rng)<net.mass(p.state[1]).v/net.mass(h.state[1]).v;
    return next(net,h,t,length,a,q,s,v);
}
D mass(const Model& net,const Prefix& h) {
    return net.mass(h.state[0])*net.mass(h.state[1]);
}
double terminal(const Model& net,const Prefix& h,int a,int q) {
    double one=net.mass(net.apply(1,q,h.s,1,h.state[1])).v/net.mass(h.state[1]).v;
    return target(a,q)?one:1-one;
}
Vec suffix_score(const Model& net,const Prefix& h,int depth,int length,int a,int q) {
    ExactStats result;
    enumerate(net,length,a,q,depth,h.s,h.v,h.state,result);
    D w=mass(net,h), correct=target(a,q)?result.p:w-result.p;
    Vec gradient;
    for(int j=0;j<N;++j) gradient[j]=(correct.g[j]-.5*w.g[j])/w.v;
    return gradient;
}
template<typename F>
void prefixes(const Model& net,const Prefix& h,int t,int depth,int length,int a,int q,const F& visit) {
    if(t==depth) { visit(h); return; }
    for(int s:{0,1}) for(int v:{0,1})
        prefixes(net,next(net,h,t,length,a,q,s,v),t+1,depth,length,a,q,visit);
}

struct Slot { int t,i,gate; };
std::vector<Slot> slots(int length) {
    std::vector<Slot> out;
    for(int t=0;t<length;++t) for(int i=0;i<2;++i)
        if(t<length-1 || i==1) for(int gate=0;gate<3;++gate) out.push_back({t,i,gate});
    return out;
}
double shift_amount(int gate) { return gate==2?PI/4:PI/2; }
double shift_factor(int gate) { return gate==2?1:.5; }
Vec slope(const Vec& theta,int seed,const Slot& slot,const Prefix& h,int length,int a,int q) {
    Vec out{};
    int i=5*slot.i;
    auto sech2=[&](int j){double u=std::tanh(theta[j]); return 1-u*u;};
    if(slot.gate!=0) {
        int j=i+2+slot.gate;
        out[j]=(slot.gate==1 && (seed+slot.i)%2 ? -1:1)*(PI/8)*sech2(j);
        return out;
    }
    int x=input(slot.i,slot.t,length,a,q), s=slot.i?h.s:h.v;
    double z=std::tanh(theta[i])+1.8*std::tanh(theta[i+1])*x+1.5*std::tanh(theta[i+2])*s;
    double v=std::tanh(z), common=(PI/2)*(1-v*v);
    out[i]=common*sech2(i);
    out[i+1]=common*1.8*x*sech2(i+1);
    out[i+2]=common*1.5*s*sech2(i+2);
    return out;
}
double rollout(const Model& net,int length,int a,int q,RNG& rng) {
    Prefix h;
    for(int t=0;t<length-1;++t) h=sample_next(net,h,t,length,a,q,rng);
    return uni(rng)<terminal(net,h,a,q);
}
Vec shifted_sample(const Model& plain,const Model& modified,const Slot& slot,
                   const Vec& theta,int seed,int length,int a,int q,RNG& rng) {
    Prefix h;
    for(int t=0;t<slot.t;++t) h=sample_next(plain,h,t,length,a,q,rng);
    Vec chain_rule=slope(theta,seed,slot,h,length,a,q);
    for(int t=slot.t;t<length-1;++t)
        h=sample_next(t==slot.t?modified:plain,h,t,length,a,q,rng);
    double outcome=uni(rng)<terminal(slot.t==length-1?modified:plain,h,a,q);
    for(double& g:chain_rule) g*=outcome-.5;
    return chain_rule;
}

struct Perturb { int directions; double step; };
Perturb config(Estimator e) { return e==Wide ? Perturb{4,.54}:Perturb{1,.18}; }
struct Work { long episodes=0, heads=0, settings=0; };
Vec estimate(Family family,Estimator method,const Vec& theta,int seed,int length,
             RNG& assignments,RNG& measured,Work& work) {
    Vec out{};
    Model net(family,theta,seed,0,method==Terminal || method==Suffix);
    work.episodes+=batch;
    if(method==Narrow || method==Wide) {
        auto [directions, step]=config(method);
        work.settings+=2*directions;
        for(int dir=0;dir<directions;++dir) {
            Vec delta{},plus=theta,minus=theta;
            for(int j=0;j<N;++j) {delta[j]=sign(assignments); plus[j]+=step*delta[j]; minus[j]-=step*delta[j];}
            Model high(family,plus,seed,0,false), low(family,minus,seed,0,false);
            double difference=0;
            for(int a:{-1,1}) for(int q:{-1,1})
                for(int replicate=0;replicate<pairs/4/directions;++replicate)
                    difference+=rollout(high,length,a,q,measured)-rollout(low,length,a,q,measured);
            add(out,delta,difference/(2*step*pairs));
        }
        return out;
    }
    if(method==Shift) {
        auto positions=slots(length);
        std::uniform_int_distribution<int> choose(0,int(positions.size())-1);
        work.settings+=batch;
        for(int a:{-1,1}) for(int q:{-1,1}) for(int k=0;k<pairs/4;++k) {
            Slot slot=positions[choose(assignments)];
            double delta=shift_amount(slot.gate), scale=positions.size()*shift_factor(slot.gate)/pairs;
            Model high(family,theta,seed,0,false,slot.i,slot.gate,delta);
            Model low(family,theta,seed,0,false,slot.i,slot.gate,-delta);
            add(out,shifted_sample(net,high,slot,theta,seed,length,a,q,measured),scale);
            add(out,shifted_sample(net,low,slot,theta,seed,length,a,q,measured),-scale);
        }
        return out;
    }
    ++work.settings;
    int depth=length-(method==Terminal?1:2);
    work.heads+=batch*(method==Terminal?1:4);
    for(int a:{-1,1}) for(int q:{-1,1}) for(int k=0;k<batch/4;++k) {
        Prefix h;
        for(int t=0;t<depth;++t) h=sample_next(net,h,t,length,a,q,measured);
        add(out,suffix_score(net,h,depth,length,a,q),1./batch);
        // Execute and charge the rest of the same measured episode.
        for(int t=depth;t<length-1;++t) h=sample_next(net,h,t,length,a,q,measured);
        (void)(uni(measured)<terminal(net,h,a,q));
    }
    return out;
}

struct Moments {
    Vec mean{};
    double draw_trace=0, allocation_trace=0;
};
Moments model_moments(Family family,Estimator method,const Vec& theta,int seed,int length) {
    Model net(family,theta,seed);
    Moments out;
    int depth=length-(method==Terminal?1:2);
    for(int a:{-1,1}) for(int q:{-1,1}) {
        Vec conditional{};
        double second=0;
        prefixes(net,{},0,depth,length,a,q,[&](const Prefix& h) {
            double weight=mass(net,h).v;
            if(weight<=0) return;
            Vec g=suffix_score(net,h,depth,length,a,q);
            add(conditional,g,weight);
            second+=weight*norm2(g);
        });
        add(out.mean,conditional,.25);
        out.draw_trace+=(second-norm2(conditional))/(4*batch);
    }
    return out;
}
Moments spsa_moments(Family family,Estimator method,const Vec& theta,int seed,int length) {
    auto [directions, step]=config(method);
    constexpr int masks=1<<(N-1);
    Moments out;
    double second=0;
    for(int mask=0;mask<masks;++mask) {
        Vec delta{},plus=theta,minus=theta;
        for(int j=0;j<N;++j) {
            delta[j]=(mask & (1<<j))?-1:1; plus[j]+=step*delta[j]; minus[j]-=step*delta[j];
        }
        Model high(family,plus,seed,0,false),low(family,minus,seed,0,false);
        double difference=0,noise=0;
        for(int a:{-1,1}) for(int q:{-1,1}) {
            double u=exact(high,length,a,q).p.v,v=exact(low,length,a,q).p.v;
            if(!target(a,q)) {u=1-u; v=1-v;}
            difference+=(u-v)/4; noise+=(u*(1-u)+v*(1-v))/4;
        }
        double directional=difference/(2*step);
        add(out.mean,delta,directional/masks);
        second+=N*directional*directional/masks;
        out.draw_trace+=N*noise/(masks*pairs*4*step*step);
    }
    out.allocation_trace=(second-norm2(out.mean))/directions;
    return out;
}
struct Arm { Vec mean{}; double second=0; };
Arm shift_arm(const Model& plain,const Model& changed,const Slot& slot,
              const Vec& theta,int seed,int length,int a,int q) {
    Arm out;
    prefixes(plain,{},0,slot.t,length,a,q,[&](const Prefix& h) {
        ExactStats stats;
        if(slot.t==length-1) {
            stats.p=plain.mass(h.state[0])*changed.mass(changed.apply(1,q,h.s,1,h.state[1]));
        } else {
            for(int s:{0,1}) for(int v:{0,1}) {
                auto next_h=next(changed,h,slot.t,length,a,q,s,v);
                enumerate(plain,length,a,q,slot.t+1,s,v,next_h.state,stats);
            }
        }
        double weight=mass(plain,h).v;
        double signed_return=(target(a,q)?stats.p.v:weight-stats.p.v)-.5*weight;
        Vec c=slope(theta,seed,slot,h,length,a,q);
        add(out.mean,c,signed_return);
        out.second+=.25*weight*norm2(c);
    });
    return out;
}
Moments shift_moments(Family family,const Vec& theta,int seed,int length) {
    auto positions=slots(length);
    Model plain(family,theta,seed,0,false);
    Moments out;
    for(int a:{-1,1}) for(int q:{-1,1}) {
        Vec conditional{};
        double second=0,noise=0;
        for(Slot slot:positions) {
            double delta=shift_amount(slot.gate), scale=positions.size()*shift_factor(slot.gate);
            Arm plus=shift_arm(plain,Model(family,theta,seed,0,false,slot.i,slot.gate,delta),slot,theta,seed,length,a,q);
            Arm minus=shift_arm(plain,Model(family,theta,seed,0,false,slot.i,slot.gate,-delta),slot,theta,seed,length,a,q);
            Vec differ{};
            add(differ,plus.mean,scale);
            add(differ,minus.mean,-scale);
            add(conditional,differ,1./positions.size());
            second+=norm2(differ)/positions.size();
            noise+=scale*scale*(plus.second-norm2(plus.mean)+minus.second-norm2(minus.mean))/positions.size();
        }
        add(out.mean,conditional,.25);
        out.allocation_trace+=(second-norm2(conditional))/(4*pairs);
        out.draw_trace+=noise/(4*pairs);
    }
    return out;
}
const char* name(Estimator e) {
    constexpr const char* names[]={"spsa018","spsa054x4","occurrence_shift","terminal_rb","two_bin_rb"};
    return names[e];
}
void print_array(const Vec& v) {
    std::cout<<"[";
    for(int j=0;j<N;++j) std::cout<<(j?",":"")<<v[j];
    std::cout<<"]";
}
void print_moment(Family f,Estimator e,const Vec& theta,int seed,int length,int stage) {
    auto start=std::chrono::steady_clock::now();
    Vec g=exact_objective(Model(f,theta,seed),length).g;
    Moments m=e==Shift?shift_moments(f,theta,seed,length):
        (e==Terminal || e==Suffix)?model_moments(f,e,theta,seed,length):spsa_moments(f,e,theta,seed,length);
    Vec b=m.mean; add(b,g,-1);
    double bias=std::sqrt(norm2(b)), signal=std::sqrt(norm2(g)), estimated=std::sqrt(norm2(m.mean));
    if(e>=Shift && bias>2e-10) throw std::runtime_error("unbiased estimator check failed");
    double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    std::cout<<"{\"family\":"<<f<<",\"length\":"<<length<<",\"seed\":"<<seed<<",\"stage\":"<<stage
             <<",\"method\":\""<<name(e)<<"\",\"gradient_norm\":"<<signal<<",\"bias_norm\":"<<bias
             <<",\"relative_bias\":"<<bias/signal<<",\"draw_trace\":"<<m.draw_trace
             <<",\"allocation_trace\":"<<m.allocation_trace<<",\"snr\":"
             <<estimated/std::sqrt(m.draw_trace+m.allocation_trace)
             <<",\"alignment\":"<<dot(g,m.mean)/(signal*estimated)
             <<",\"seconds\":"<<seconds<<"}\n";
}

void adam(Vec& theta,Vec& m,Vec& v,const Vec& grad,int t) {
    for(int j=0;j<N;++j) {
        m[j]=.9*m[j]+.1*grad[j]; v[j]=.999*v[j]+.001*grad[j]*grad[j];
        theta[j]+=.05*(m[j]/(1-std::pow(.9,t)))/(std::sqrt(v[j]/(1-std::pow(.999,t)))+1e-8);
    }
}
Vec learn(Family f,Estimator method,int seed,int length) {
    Vec theta=initialize(seed), m{},v{};
    RNG assignments(91000+seed), measured(92000+seed);
    Work work;
    auto started=std::chrono::steady_clock::now();
    auto population=[&]{return exact_objective(Model(f,theta,seed,0,false),length).v;};
    std::cout<<"{\"family\":"<<f<<",\"length\":"<<length<<",\"seed\":"<<seed
             <<",\"method\":\""<<name(method)<<"\",\"curve\":["<<population();
    for(int step=1;step<=updates;++step) {
        Vec grad=estimate(f,method,theta,seed,length,assignments,measured,work);
        adam(theta,m,v,grad,step);
        if(step%40==0) std::cout<<","<<population();
    }
    double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-started).count();
    std::cout<<"],\"episodes\":"<<work.episodes<<",\"shots\":"<<work.episodes*(2*length-1)
             <<",\"model_suffix_leaves\":"<<work.heads<<",\"setting_executions\":"<<work.settings
             <<",\"seconds\":"<<seconds<<",\"heldout\":";
    scores_json(evaluate(f,theta,seed,length));
    std::cout<<",\"theta\":"; print_array(theta); std::cout<<"}\n";
    return theta;
}

// Exact observable trace-distance bound for a fixed preterminal carrier and a free cue-dependent head.
double carrier(Family f,const Vec& theta,int seed,int length) {
    Model net(f,theta,seed,0,false);
    std::array<std::array<double,4>,2> signed_state{};
    for (int a:{-1,1}) prefixes(net,{},0,length-1,length,a,1,[&](const Prefix& h) {
        double sender=net.mass(h.state[0]).v;
        const Z& u=h.state[1][0]; const Z& v=h.state[1][1];
        auto& m=signed_state[h.s];
        m[0]+=a*sender*net.mass(h.state[1]).v;
        if(f==Coherent) {
            m[1]+=a*sender*2*(u.r.v*v.r.v+u.i.v*v.i.v);
            m[2]+=a*sender*2*(u.r.v*v.i.v-u.i.v*v.r.v);
            m[3]+=a*sender*(norm(u).v-norm(v).v);
        } else {
            m[3]+=a*sender*(u.r.v-v.r.v);
        }
    });
    double value=.5;
    for(auto x:signed_state) value+=std::max(std::abs(x[0]),std::sqrt(x[1]*x[1]+x[2]*x[2]+x[3]*x[3]))/4;
    return value;
}
void temporal_walk(const Model& plain,const Model& diff,int selected,int length,
                   int a,int q,int t,const Prefix& h,D& good) {
    const Model& local=t==selected?diff:plain;
    if(t==length-1) {
        good=good+local.mass(h.state[0])*local.mass(local.apply(1,q,h.s,target(a,q),h.state[1]))/4;
        return;
    }
    for(int s:{0,1}) for(int v:{0,1})
        temporal_walk(plain,diff,selected,length,a,q,t+1,next(local,h,t,length,a,q,s,v),good);
}
std::vector<double> temporal(Family f,const Vec& theta,int seed,int length) {
    Model plain(f,theta,seed,0,false), diff(f,theta,seed);
    std::vector<double> norms;
    Vec sum{};
    for(int chosen=0;chosen<length;++chosen) {
        D term;
        for(int a:{-1,1}) for(int q:{-1,1}) temporal_walk(plain,diff,chosen,length,a,q,0,{},term);
        norms.push_back(std::sqrt(norm2(term.g)));
        add(sum,term.g);
    }
    add(sum,exact_objective(diff,length).g,-1);
    if(norm2(sum)>1e-20) throw std::runtime_error("occurrence decomposition");
    return norms;
}

struct Optimized { Vec theta; int evaluations; };
Optimized exact_adam(Family f,int seed,int length,int steps,bool nll=false,bool restart=false) {
    Vec theta=initialize(seed+(restart?6:0)),m{},v{};
    for(int t=1;t<=steps;++t) adam(theta,m,v,exact_objective(Model(f,theta,seed),length,nll).g,t);
    return {theta,steps};
}
Optimized bfgs(Family f,int seed,int length,bool restart) {
    Vec theta=initialize(seed+(restart?6:0));
    Grid H{};
    for(int j=0;j<N;++j) H[j][j]=1;
    D current=exact_objective(Model(f,theta,seed),length);
    int count=1;
    for(int i=0;i<120 && count<640;++i) {
        if(norm2(current.g)<1e-18) break;
        Vec direction{};
        for(int j=0;j<N;++j) direction[j]=dot(H[j],current.g);
        if(dot(direction,current.g)<=0) direction=current.g;
        double step=std::min(1.,4/std::sqrt(norm2(direction)));
        Vec updated;
        D trial;
        bool accepted=false;
        for(int backtrack=0;backtrack<18 && count<640;++backtrack) {
            updated=theta; add(updated,direction,step);
            trial=exact_objective(Model(f,updated,seed),length); ++count;
            if(trial.v>=current.v+1e-4*step*dot(direction,current.g)) {
                accepted=true; break;
            }
            step*=.5;
        }
        if(!accepted) break;
        Vec s=updated,y=current.g,hy{};
        add(s,theta,-1); add(y,trial.g,-1);
        double curvature=dot(s,y);
        if(curvature>1e-14) {
            for(int j=0;j<N;++j) hy[j]=dot(H[j],y);
            double coefficient=(curvature+dot(y,hy))/(curvature*curvature);
            for(int j=0;j<N;++j) for(int k=0;k<N;++k)
                H[j][k]+=coefficient*s[j]*s[k]-(hy[j]*s[k]+s[j]*hy[k])/curvature;
        }
        current=trial; theta=updated;
    }
    return {theta,count};
}
void arch_row(Family f,int seed,int length,int mode) {
    auto start=std::chrono::steady_clock::now();
    Optimized result = mode<3 ? exact_adam(f,seed,length,mode==0?160:640,mode==2) :
        bfgs(f,seed,length,mode==4);
    double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    const Vec& theta=result.theta;
    D reward=exact_objective(Model(f,theta,seed),length);
    double free_head=carrier(f,theta,seed,length);
    if(reward.v>free_head+1e-10) throw std::runtime_error("carrier upper bound");
    std::cout<<"{\"family\":"<<f<<",\"length\":"<<length<<",\"seed\":"<<seed<<",\"mode\":"<<mode
             <<",\"exact_evaluations\":"<<result.evaluations<<",\"reward\":"<<reward.v
             <<",\"free_head\":"<<free_head<<",\"marginal_nll\":"<<-exact_objective(Model(f,theta,seed),length,true).v
             <<",\"gradient_norm\":"<<std::sqrt(norm2(reward.g))<<",\"seconds\":"<<seconds
             <<",\"heldout\":";
    scores_json(evaluate(f,theta,seed,length)); std::cout<<",\"theta\":"; print_array(theta);
    std::cout<<"}\n";
}
void temporal_row(Family f,int seed,int length,int stage) {
    Vec theta=stage?exact_adam(f,seed,length,stage).theta:initialize(seed);
    D objective=exact_objective(Model(f,theta,seed),length);
    std::cout<<"{\"family\":"<<f<<",\"length\":"<<length<<",\"seed\":"<<seed<<",\"stage\":"<<stage
             <<",\"exact\":"<<objective.v<<",\"total_gradient_norm\":"<<std::sqrt(norm2(objective.g))<<",\"bin_norms\":[";
    auto norms=temporal(f,theta,seed,length);
    for(int i=0;i<length;++i) std::cout<<(i?",":"")<<norms[i];
    std::cout<<"]}\n";
}
#ifndef PHASE04B_LIBRARY
int main(int argc,char** argv) {
    std::cout<<std::setprecision(12);
    std::string mode=argc>1?argv[1]:"";
    if(mode=="check") {
        check();
        for(Family f:{Coherent,Dephased}) for(Estimator e:{Shift,Terminal,Suffix})
            print_moment(f,e,initialize(0),0,5,0);
    } else if(mode=="train") {
        for(int seed:seeds) for(int length:{4,5}) for(Family f:{Coherent,Classical})
            for(Estimator e:{Narrow,Wide,Shift,Terminal,Suffix})
                if(e!=Shift || f==Coherent) learn(f,e,seed,length);
    } else if(mode=="moments") {
        for(int seed:seeds) for(int length:{4,5}) for(Family f:{Coherent,Classical})
            for(int stage:{0,80,160}) {
                Vec theta=stage?exact_adam(f,seed,length,stage).theta:initialize(seed);
                for(Estimator e:{Narrow,Wide,Shift,Terminal,Suffix})
                    if(e!=Shift || f==Coherent) print_moment(f,e,theta,seed,length,stage);
            }
    } else if(mode=="arch") {
        for(int seed:seeds) for(int length:{4,5}) for(Family f:{Coherent,Dephased,Classical})
            for(int method=0;method<5;++method) arch_row(f,seed,length,method);
    } else if(mode=="temporal") {
        for(int seed:seeds) for(int length:{4,5}) for(Family f:{Coherent,Classical})
            for(int stage:{0,160}) temporal_row(f,seed,length,stage);
    } else {
        std::cerr<<"usage: recurrent_phase04b check|train|moments|arch|temporal\n";
        return 2;
    }
}
#endif
