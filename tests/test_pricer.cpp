#include <cmath>
#include <iostream>
#include <string>
#include "black_scholes.hpp"
#include "monte_carlo.hpp"
using namespace std;

int failures=0;
void check(const std::string& name, bool ok){
    cout<< (ok ? "PASS ":"FAIL ")<<name<<"\n";
    if(!ok){
        ++failures;
    }
} 

bool near(double a,double b,double tol){
    return std::fabs(a - b) < tol;
}

const double S = 100, K = 100, r = 0.05, sigma = 0.2, T = 1;

void test_black_scholes(){
    cout << "\n[Black-Scholes]\n";
    double c=bs_call(S,K,r,sigma,T);
    check("call=10.4506",near(c,10.4506,1e-4));
    double p=bs_put(S,K,r,sigma,T);
    check("put=5.5735",near(p,5.5735,1e-4));
    for(double i=80;i<=120;i=i+20){
        double c1=bs_call(i,K,r,sigma,T);
        double p1=bs_put(i,K,r,sigma,T); 
        double left=c1-p1;
        double right=i-K*exp(-r*T);
        check("Put-Call parity at S= "+std::to_string(int(i)),near(left,right,1e-8));
    }
    double itm_call=bs_call(150,K,r,sigma,T);
    double lower = 150 - K*exp(-r*T);
    check("Deep ITM call (S=150) above lower bound", itm_call > lower);
    double otm_call=bs_call(50,K,r,sigma,T);
    check("Deep out of the money call at S=50",otm_call<0.01);

}

void test_greeks(){
    std::cout<<"\n[Greeks]\n";
    check("delta call = 0.6368", near(bs_delta_call(S, K, r, sigma, T), 0.6368, 1e-4));
    check("delta put = -0.3632", near(bs_delta_put(S, K, r, sigma, T), -0.3632, 1e-4));
    check("gamma = 0.01876", near(bs_gamma(S, K, r, sigma, T), 0.01876, 1e-5));
    check("vega (at T=1) = 37.524", near(bs_vega(S, K, r, sigma, T), 37.524, 1e-3));
    check("vega (at T=0.5)", near(bs_vega(S, K, r, sigma, T/2), 27.359, 1e-3));
}

void test_monte_carlo(){
    std::cout<<"\n[Monte Carlo]\n";
    MCResult c=mc_call(S, K, r, sigma, T, 1000000, 42);
    double bs  = bs_call(S, K, r, sigma, T);
    check("MC call within 3 Standard Errors of BS", near(c.price, bs, 3 * c.std_err));
    MCResult d = mc_call_antithetic(S, K, r, sigma, T, 1000000, 42);
    check("Antithetic Call's SE < Plain call's SE", c.std_err>d.std_err);

}

void test_asian(){
    std::cout<<"\n[Asian]\n";
    MCResult c=mc_call(S, K, r, sigma, T, 1000000, 42);
    MCResult as1=mc_asian_call(S, K, r, sigma, T, 1, 1000000, 42);
    MCResult as2=mc_asian_call(S, K, r, sigma, T, 252, 100000, 42);
    check("Asian call at m=1 is equal to normal call(same seed,same paths)", near(c.price,as1.price,1e-12));
    check("m=252: price< 10.4506", as2.price< 10.4506);
    check("m=252: price> 5.55", as2.price> 5.55);
}

int main() {

    test_black_scholes();
    test_greeks();
    test_monte_carlo();
    test_asian();

    std::cout << "\n" << (failures==0 ? "ALL TESTS PASSED " : "SOME TESTS FAILED ") << "(" << failures << " failures)\n";

    return failures==0 ? 0 : 1;
}