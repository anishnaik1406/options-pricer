#include <iostream>
#include <iomanip> 
#include <cmath>
#include <cstdio>
#include <fstream>
#include "black_scholes.hpp"
#include "monte_carlo.hpp"
#include <chrono>

using namespace std;


int main() {
    cout << "Options pricer: hello world!" << std::endl;

    cout<<"1. Calculated vs Expected call value for bs_call(100,100,0.05,0.2,1)"<<endl;
    double S = 100, K = 100, r = 0.05, sigma = 0.2, T = 1;
    double call=bs_call(S,K,r,sigma,T);
    cout<<"calculated call: "<<call<<"\n";
    cout<<"expected: 10.4506\n";
    cout<<endl;

    cout<<"2. Calculated vs Expected put value for bs_put(100,100,0.05,0.2,1)"<<endl;
    double put=bs_put(S,K,r,sigma,T);
    cout<<"calculated put: "<<put<<"\n";
    cout<<"expected put: 5.5735\n";
    cout<<endl;

    double left=call-put;
    double right=S-K*exp(-r*T);
    cout<<"3.Put call parity check:"<<endl;
    cout<<"Left side: call-put="<<left<<endl;
    cout<<"Right side: S-K*exp(-r*T)="<<right<<endl;
    cout<<endl;

     cout<<"4. Calculated vs Expected deep in the money value for bs_call(150,100,0.05,0.2,1)"<<endl;
    double itm_call=bs_call(150,K,r,sigma,T);
    cout<<"calculated itm call: "<<itm_call<<"\n";
    cout<<"expected itm call: 54.970\n";
    cout<<endl;

    cout<<"5. Calculated vs Expected decmake --build buildep out of the money value for bs_call(50,100,0.05,0.2,1)"<<endl;
    double otm_call=bs_call(50,K,r,sigma,T);
    cout<<"calculated otm call: "<<otm_call<<"\n";
    cout<<"expected otm call: 0\n";
    cout<<endl;

    cout<<"Testing monte carlo"<<endl;
    cout << fixed << setprecision(4);
    
    MCResult mc1=mc_call(100, 100, 0.05, 0.2, 1, 1000, 42);
    MCResult mc2=mc_call(100, 100, 0.05, 0.2, 1, 10000, 42);
    MCResult mc3=mc_call(100, 100, 0.05, 0.2, 1, 100000, 42);
    MCResult mc4=mc_call(100, 100, 0.05, 0.2, 1, 1000000, 42);
    MCResult mc5=mc_call_antithetic(100, 100, 0.05, 0.2, 1, 1000000, 42);


    cout<<"n=1000:"<<endl<<"mc="<<mc1.price<<" bs="<<bs_call(100,100,0.05,0.2,1)<<" std_error "<<mc1.std_err<<endl;
    cout<<"CI:"<<"["<<mc1.price- 1.96*mc1.std_err<<","<<mc1.price+ 1.96*mc1.std_err<<"]"<<endl;
    cout<<"n=10000:"<<endl<<"mc="<<mc2.price<<" bs="<<bs_call(100,100,0.05,0.2,1)<<" std_error "<<mc2.std_err<<endl;
    cout<<"CI:"<<"["<<mc2.price- 1.96*mc2.std_err<<","<<mc2.price+ 1.96*mc2.std_err<<"]"<<endl;
    cout<<"n=100000:"<<endl<<"mc="<<mc3.price<<" bs="<<bs_call(100,100,0.05,0.2,1)<<" std_error "<<mc3.std_err<<endl;
    cout<<"CI:"<<"["<<mc3.price- 1.96*mc3.std_err<<","<<mc3.price+ 1.96*mc3.std_err<<"]"<<endl;
    cout<<"n=1000000:"<<endl<<"mc="<<mc4.price<<" bs="<<bs_call(100,100,0.05,0.2,1)<<" std_error "<<mc4.std_err<<endl;
    cout<<"CI:"<<"["<<mc4.price- 1.96*mc4.std_err<<","<<mc4.price+ 1.96*mc4.std_err<<"]"<<endl;
    cout << "antithetic: mc=" << mc5.price << " std_error " << mc5.std_err
     << " CI:[" << mc5.price - 1.96 * mc5.std_err << "," << mc5.price + 1.96 * mc5.std_err << "]\n";

    std::ofstream f("results/convergence.csv");
    if (!f) {
    std::cout << "Could not open results/convergence.csv\n";
    return 1;
}

    f << std::fixed << std::setprecision(6);
    f << "n,price,std_err,ci_low,ci_high,abs_error\n";

    const double bs = bs_call(S, K, r, sigma, T);

    for (int n : {1000, 10000, 100000, 1000000, 10000000}) {
        MCResult c = mc_call(S, K, r, sigma, T, n, 42);
        double lo  = c.price - 1.96 * c.std_err;
        double hi  = c.price + 1.96 * c.std_err;
        double err = std::fabs(c.price - bs);

        f << n << ',' << c.price << ',' << c.std_err << ','<< lo << ',' << hi << ',' << err << '\n';
    }

    auto t0 = std::chrono::steady_clock::now();
    MCResult c = mc_call(S, K, r, sigma, T, 1000000, 42);
    auto t1 = std::chrono::steady_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    cout << "plain:      " << ms << " ms, price " << c.price << ", SE " << c.std_err << "\n";

    auto t3 = std::chrono::steady_clock::now();
    MCResult d = mc_call_antithetic(S, K, r, sigma, T, 1000000, 42);
    auto t4 = std::chrono::steady_clock::now();
    double ms2 = std::chrono::duration<double, std::milli>(t4 - t3).count();

    cout << "antithetic:      " << ms2 << " ms, price " << d.price << ", SE " << d.std_err << "\n";

    

    cout<<"Testing Greeks at S=K=100, r=0.05, sigma=0.2, T=1"<<endl;
    cout<<"Delta Call:"<<bs_delta_call(100,100,0.05,0.2,1)<<endl;
    cout<<"Delta put:"<<bs_delta_put(100,100,0.05,0.2,1)<<endl;
    cout<<"Gamma:"<<bs_gamma(100,100,0.05,0.2,1)<<endl;
    cout<<"Vega:"<<bs_vega(100,100,0.05,0.2,1)<<endl;
    cout<<"Vega with changed T=0.5 :"<<bs_vega(100,100,0.05,0.2,0.5)<<endl;

    cout<<"Finite difference checks:"<<endl;
    double h = 0.01;
    double fd_delta = (bs_call(S+h,K,r,sigma,T) - bs_call(S-h,K,r,sigma,T)) / (2*h);
    double fd_gamma = (bs_call(S+h,K,r,sigma,T) - 2*bs_call(S,K,r,sigma,T) + bs_call(S-h,K,r,sigma,T)) / (h*h);
    double fd_vega  = (bs_call(S,K,r,sigma+h,T) - bs_call(S,K,r,sigma-h,T)) / (2*h);
    cout<<"For delta "<<fd_delta<<endl;
    cout<<"For gamma "<<fd_gamma<<endl;
    cout<<"For vega "<<fd_vega<<endl;

    cout<<"Testing Monte Carlo Greeks"<<endl;
    int n = 1000000;
    cout<<"MC delta: "<<mc_delta(S,K,r,sigma,T,n,42,1.0)<<"  (analytic " << bs_delta_call(S,K,r,sigma,T)<<")\n";
    cout<<"MC gamma: "<<mc_gamma(S,K,r,sigma,T,n,42,1.0)<<"  (analytic " << bs_gamma(S,K,r,sigma,T)<<")\n";
    cout<<"MC vega:  "<<mc_vega (S,K,r,sigma,T,n,42,0.01)<<"  (analytic " << bs_vega(S,K,r,sigma,T)<<")\n";
    
    cout<<"Testing Asian options"<<endl;
    MCResult as1=mc_asian_call(100, 100, 0.05, 0.2, 1, 1, 1000000, 42);
    MCResult as2=mc_asian_call(100, 100, 0.05, 0.2, 1, 252, 100000, 42);
    cout<<as1.price<<" "<<as2.price<<endl;


    return 0;
}