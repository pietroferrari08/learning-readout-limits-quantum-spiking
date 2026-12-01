// Build with c++ -O3 -std=c++17. The Python driver supplies frozen carriers.
#define PHASE04B_LIBRARY
#include "recurrent_phase04b.cpp"
#include <complex>

using Axis = std::array<double,3>;
using C = std::complex<double>;
using QubitMatrix = std::array<std::array<C,2>,2>;
struct Block { double trace=0; Axis d{}; };
using Blocks = std::array<Block,2>;
using Ensemble = std::array<Blocks,2>;

constexpr double low = PI/8, high = 3*PI/8;
constexpr double gamma_readout = high-PI/100;
const double strength = std::sin(gamma_readout);
const Axis z_axis{0,0,1};

double inner(const Axis& a,const Axis& b) {
    return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
Axis scale(Axis a,double k) {
    for(auto& x:a) x*=k;
    return a;
}
Axis sum(const Axis& a,const Axis& b) {
    return {a[0]+b[0],a[1]+b[1],a[2]+b[2]};
}
double size(const Axis& a) { return std::sqrt(inner(a,a)); }
Axis direction(const Axis& a) { return size(a)>1e-14 ? scale(a,1/size(a)) : z_axis; }
void require(double actual,double expected) {
    if(!std::isfinite(actual) || std::abs(actual-expected)>2e-10)
        throw std::runtime_error("Phase 05 instrument or archive check failed");
}
Ensemble freeze(Family f,const Vec& theta,int seed,int length) {
    const Model net(f,theta,seed,0,false);
    Ensemble out{};
    for(int a:{-1,1}) {
        auto& per_label=out[(a+1)/2];
        prefixes(net,{},0,length-1,length,a,1,[&](const Prefix& h) {
            double weight=net.mass(h.state[0]).v;
            const Z& u=h.state[1][0];
            const Z& v=h.state[1][1];
            auto& m=per_label[h.s];
            m.trace+=weight*net.mass(h.state[1]).v;
            if(f==Coherent) {
                m.d=sum(m.d,scale({2*(u.r.v*v.r.v+u.i.v*v.i.v),
                                   2*(u.r.v*v.i.v-u.i.v*v.r.v),
                                   norm(u).v-norm(v).v},weight));
            } else {
                m.d[2]+=weight*(u.r.v-v.r.v);
            }
        });
        require(per_label[0].trace+per_label[1].trace,1);
    }
    return out;
}

struct Head { double b,g,w,beta,gamma; };
Head native(const Vec& t,int seed) {
    double sign_beta=seed%2==1?1:-1;
    return {std::tanh(t[5]),1.8*std::tanh(t[6]),1.5*std::tanh(t[7]),
            sign_beta*(PI/4+low*std::tanh(t[8])),PI/4+low*std::tanh(t[9])};
}
double angle(const Head& h,int s,int q) {
    return PI/2*(1+std::tanh(h.b+h.g*q+h.w*s));
}
double score_native(const Blocks& blocks,const Head& h) {
    double value=.5;
    Axis x{std::cos(h.beta),0,std::sin(h.beta)};
    for(int s:{0,1}) {
        double plus=angle(h,s,1),minus=angle(h,s,-1);
        value+=(std::pow(std::cos(h.gamma),2)*(std::cos(minus)-std::cos(plus))*blocks[s].trace
            +std::sin(h.gamma)*std::cos(h.gamma)*(std::sin(plus)-std::sin(minus))*inner(x,blocks[s].d))/8;
    }
    return value;
}
double best_angle(double a,double b,double lo,double hi) {
    auto value=[&](double u){return a*std::cos(u)+b*std::sin(u);};
    double phi=std::atan2(b,a);
    if(lo<=phi && phi<=hi) return phi;
    return value(lo)>value(hi)?lo:hi;
}
struct Candidate { double score; Head head; };
Candidate maximize_rotations(const Blocks& blocks,Axis drive,int seed) {
    Head h{drive[0],drive[1],drive[2],0,0};
    double a=0;
    Axis b{};
    for(int s:{0,1}) {
        double plus=angle(h,s,1),minus=angle(h,s,-1);
        a+=(std::cos(minus)-std::cos(plus))*blocks[s].trace;
        b=sum(b,scale(blocks[s].d,std::sin(plus)-std::sin(minus)));
    }
    // Keep tanh parameters finite even when the closed-box optimum is an endpoint.
    constexpr double pad=1e-10;
    h.beta=seed%2==1?best_angle(b[0],b[2],low+pad,high-pad)
                    :best_angle(b[0],b[2],-high+pad,-low-pad);
    double projection=b[0]*std::cos(h.beta)+b[2]*std::sin(h.beta);
    // sin(2 gamma)>0 throughout the domain, so beta is optimized first.
    h.gamma=best_angle(a,projection,2*(low+pad),2*(high-pad))/2;
    return {score_native(blocks,h),h};
}
Candidate optimize_native(const Blocks& blocks,const Head& baseline,int seed) {
    const Axis radius{1-1e-10,1.8-1e-10,1.5-1e-10};
    constexpr int grid=12;
    std::vector<Candidate> starts{{score_native(blocks,baseline),baseline}};
    for(int i=0;i<=grid;++i) for(int j=0;j<=grid;++j) for(int k=0;k<=grid;++k)
        starts.push_back(maximize_rotations(blocks,{radius[0]*(2.*i/grid-1),radius[1]*(2.*j/grid-1),
                                                    radius[2]*(2.*k/grid-1)},seed));
    std::partial_sort(starts.begin(),starts.begin()+8,starts.end(),
                      [](auto a,auto b){return a.score>b.score;});
    Candidate best=starts.front();
    for(int start=0;start<8;++start) {
        auto current=starts[start];
        for(double step=1./6;step>1e-7;step/=2) {
            bool improved;
            do {
                improved=false;
                Axis center{current.head.b,current.head.g,current.head.w};
                for(int i=-1;i<=1;++i) for(int j=-1;j<=1;++j) for(int k=-1;k<=1;++k) {
                    Axis candidate=sum(center,scale({i*radius[0],j*radius[1],k*radius[2]},step));
                    for(int l=0;l<3;++l) candidate[l]=std::clamp(candidate[l],-radius[l],radius[l]);
                    auto next=maximize_rotations(blocks,candidate,seed);
                    if(next.score>current.score+1e-13) { current=next; improved=true; }
                }
            } while(improved);
        }
        if(current.score>best.score) best=current;
    }
    return best;
}

double fixed_native_basis_logic(const Blocks& blocks,int seed) {
    // Take a maximum over the decision to ignore, keep or invert the shot in each block.
    double value=0;
    for(int choice0:{-1,0,1}) for(int choice1:{-1,0,1}) {
        double base=0;
        Axis objective{};
        const std::array<int,2> choice{choice0,choice1};
        for(int s:{0,1}) {
            if(choice[s]==0) base+=std::abs(blocks[s].trace);
            else objective=sum(objective,scale(blocks[s].d,strength*choice[s]));
        }
        // R_y(beta) rotates the base observable back by beta.
        double a=std::cos(gamma_readout)*objective[0]-strength*objective[2];
        double b=strength*objective[0]+std::cos(gamma_readout)*objective[2];
        double beta=seed%2==1?best_angle(a,b,low+1e-10,high-1e-10)
                            :best_angle(a,b,-high+1e-10,-low-1e-10);
        value=std::max(value,base+a*std::cos(beta)+b*std::sin(beta));
    }
    return .5+value/4;
}

QubitMatrix dagger(const QubitMatrix& a) {
    QubitMatrix result{};
    for(int i=0;i<2;++i) for(int j=0;j<2;++j) result[i][j]=std::conj(a[j][i]);
    return result;
}
QubitMatrix multiply(const QubitMatrix& a,const QubitMatrix& b) {
    QubitMatrix result{};
    for(int i=0;i<2;++i) for(int j=0;j<2;++j) for(int k=0;k<2;++k)
        result[i][j]+=a[i][k]*b[k][j];
    return result;
}
QubitMatrix density(const Block& b) {
    return {{ {{(b.trace+b.d[2])/2,C(b.d[0],-b.d[1])/2.}},
               {{C(b.d[0],b.d[1])/2.,(b.trace-b.d[2])/2}} }};
}
// Its first column has Bloch vector n, its second has Bloch vector -n.
QubitMatrix frame(const Axis& n) {
    double polar=std::acos(std::clamp(n[2],-1.,1.));
    double c=std::cos(polar/2),s=std::sin(polar/2);
    C phase=std::polar(1.,std::atan2(n[1],n[0]));
    return {{{{c,-s*std::conj(phase)}},{{s*phase,c}}}};
}
QubitMatrix rotation_y(double beta) {
    double c=std::cos(beta/2),s=std::sin(beta/2);
    return {{{{c,-s}},{{s,c}}}};
}
// Kraus matrix from projecting the fresh pointer after exp(-i gamma SWAP).
QubitMatrix kraus(int output,double phi,double gamma,const QubitMatrix& rotation) {
    std::array<C,2> ancilla{std::cos(phi/2),C(0,-std::sin(phi/2))};
    QubitMatrix out{};
    for(int i=0;i<2;++i) for(int j=0;j<2;++j)
        out[i][j]=std::cos(gamma)*ancilla[output]*rotation[i][j]
            +C(0,-std::sin(gamma))*ancilla[i]*rotation[output][j];
    return out;
}
double trace(const QubitMatrix& a) { return std::real(a[0][0]+a[1][1]); }
template<typename Instrument>
double circuit_score(const Ensemble& e,const Instrument& instrument) {
    double value=0;
    for(int q:{-1,1}) for(int s:{0,1}) {
        auto e0=instrument(0,q,s),e1=instrument(1,q,s);
        require(trace(e0)+trace(e1),2);
        for(int i=0;i<2;++i) for(int j=0;j<2;++j)
            require(std::abs(e0[i][j]+e1[i][j]-double(i==j)),0);
        for(int a:{-1,1}) {
            auto rho=density(e[(a+1)/2][s]);
            double p=trace(multiply(rho,a==q?e1:e0));
            if(p< -1e-12 || p>e[(a+1)/2][s].trace+1e-12)
                throw std::runtime_error("invalid Born probability");
            value+=p/4;
        }
    }
    return value;
}
void show_axis(const Axis& a) {
    std::cout<<"["<<a[0]<<","<<a[1]<<","<<a[2]<<"]";
}
void row(Family family,int seed,int length,const Vec& theta) {
    auto e=freeze(family,theta,seed,length);
    Blocks blocks;
    double public_score=.5,diag=.5,free=.5,plane=.5,unsharp=.5,common=.5;
    for(int s:{0,1}) {
        blocks[s]={e[1][s].trace-e[0][s].trace,sum(e[1][s].d,scale(e[0][s].d,-1))};
        const auto& b=blocks[s];
        public_score+=std::abs(b.trace)/4;
        diag+=std::max(std::abs(b.trace),std::abs(b.d[2]))/4;
        free+=std::max(std::abs(b.trace),size(b.d))/4;
        plane+=strength*std::hypot(b.d[0],b.d[2])/4;
        unsharp+=strength*size(b.d)/4;
    }
    require(free,carrier(family,theta,seed,length));
    auto d0=blocks[0].d,d1=blocks[1].d;
    auto both=sum(d0,d1);
    double cue_only=.5+strength*size(both)/4;
    double cue_only_plane=.5+strength*std::hypot(both[0],both[2])/4;
    common+=std::max({std::abs(blocks[0].trace)+std::abs(blocks[1].trace),
        std::abs(blocks[0].trace)+size(d1),size(d0)+std::abs(blocks[1].trace),
        size(both),size(sum(d0,scale(d1,-1)))})/4;
    auto cross=Axis{d0[1]*d1[2]-d0[2]*d1[1],d0[2]*d1[0]-d0[0]*d1[2],d0[0]*d1[1]-d0[1]*d1[0]};
    double sine=size(d0)*size(d1)>1e-14?size(cross)/(size(d0)*size(d1)):0;
    auto effect=[](int v,double phi,double gamma,const QubitMatrix& u) {
        auto k=kraus(v,phi,gamma,u);
        return multiply(dagger(k),k);
    };
    double original=exact_objective(Model(family,theta,seed,0,false),length).v;
    auto initial=native(theta,seed);
    auto tuned=optimize_native(blocks,initial,seed);
    if(family!=Classical) {
        auto check=[&](const Head& h) {
            return circuit_score(e,[&](int v,int q,int s) {
                return effect(v,angle(h,s,q),h.gamma,rotation_y(h.beta));
            });
        };
        require(original,score_native(blocks,initial));
        require(original,check(initial));
        require(tuned.score,check(tuned.head));
        if(tuned.score>.5+std::cos(low)/4+1e-10)
            throw std::runtime_error("native ceiling");
    }
    Axis base{std::cos(gamma_readout),0,-strength};
    auto check_unsharp=[&](bool real_only,bool context) {
        return circuit_score(e,[&](int v,int q,int s) {
            auto d=context?blocks[s].d:both;
            if(real_only) d[1]=0;
            auto n=scale(direction(d),q);
            auto u=real_only ? rotation_y(std::atan2(base[0],base[2])-std::atan2(n[0],n[2]))
                : multiply(frame(base),dagger(frame(n)));
            auto achieved=effect(v,PI/2,gamma_readout,u);
            auto predicted=density({1,scale(n,v?strength:-strength)});
            for(int i=0;i<2;++i) for(int j=0;j<2;++j)
                require(std::abs(achieved[i][j]-predicted[i][j]),0);
            return achieved;
        });
    };
    if(family==Coherent) {
        require(plane,check_unsharp(true,true));
        require(unsharp,check_unsharp(false,true));
        require(cue_only_plane,check_unsharp(true,false));
        require(cue_only,check_unsharp(false,false));
        require(public_score,circuit_score(e,[&](int v,int q,int s) {
            double phi=blocks[s].trace*q>=0?PI:0;
            return effect(v,phi,0,rotation_y(0));
        }));
        require(free,circuit_score(e,[&](int v,int q,int s) {
            auto b=blocks[s];
            if(std::abs(b.trace)>=size(b.d)) {
                double phi=b.trace*q>=0?PI:0;
                return effect(v,phi,0,rotation_y(0));
            }
            auto u=multiply(frame(scale(z_axis,-1)),dagger(frame(scale(direction(b.d),q))));
            return effect(v,0,PI/2,u);
        }));
    }
    std::cout<<"{\"native\":"<<original;
    if(family!=Classical) {
        auto h=tuned.head;
        std::cout<<",\"native_tuned\":"<<tuned.score<<",\"native_head\":["
                 <<h.b<<","<<h.g<<","<<h.w<<","<<h.beta<<","<<h.gamma<<"]";
    }
    std::cout<<",\"free\":"<<free<<",\"z\":"<<diag<<",\"public\":"<<public_score;
    if(family==Coherent) std::cout<<",\"plane\":"<<plane<<",\"unsharp\":"<<unsharp
        <<",\"cue_only_plane\":"<<cue_only_plane<<",\"cue_only\":"<<cue_only
        <<",\"common_projective\":"<<common<<",\"axis_sine\":"<<sine
        <<",\"fixed_native_basis_logic\":"<<fixed_native_basis_logic(blocks,seed);
    std::cout<<",\"blocks\":[";
    for(int s:{0,1}) {
        if(s) std::cout<<",";
        std::cout<<"{\"trace\":"<<blocks[s].trace<<",\"bloch\":";
        show_axis(blocks[s].d);
        std::cout<<"}";
    }
    std::cout<<"],\"theta\":";
    print_array(theta);
    std::cout<<"}\n";
}
int main() {
    std::cout<<std::setprecision(16);
    int family,seed,length,fresh;
    while(std::cin>>fresh>>family>>seed>>length) {
        Vec theta;
        auto f=static_cast<Family>(family);
        if(fresh) theta=exact_adam(f,seed,length,640).theta;
        else for(auto& x:theta) if(!(std::cin>>x)) throw std::runtime_error("missing theta");
        row(f,seed,length,theta);
    }
}
