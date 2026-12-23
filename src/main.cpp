#include <iostream>
#include <iomanip> 
#include <cmath>
#include <cstdio>
#include "black_scholes.hpp"
#include "monte_carlo.hpp"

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
    
    cout<<"n=1000 mc="<<mc_call(100, 100, 0.05, 0.2, 1, 1000, 42)<<" bs="<<bs_call(100,100,0.05,0.2,1)<<" error "<<mc_call(100, 100, 0.05, 0.2, 1, 1000, 42)-10.4506<<endl;
    cout<<"n=10000 mc="<<mc_call(100, 100, 0.05, 0.2, 1, 10000, 42)<<" bs="<<bs_call(100,100,0.05,0.2,1)<<" error "<<mc_call(100, 100, 0.05, 0.2, 1, 10000, 42)-10.4506<<endl;
    cout<<"n=100000 mc="<<mc_call(100, 100, 0.05, 0.2, 1, 100000, 42)<<" bs="<<bs_call(100,100,0.05,0.2,1)<<" error "<<mc_call(100, 100, 0.05, 0.2, 1, 100000, 42)-10.4506<<endl;
    cout<<"n=1000000 mc="<<mc_call(100, 100, 0.05, 0.2, 1, 1000000, 42)<<" bs= "<<bs_call(100,100,0.05,0.2,1)<<" error "<<mc_call(100, 100, 0.05, 0.2, 1, 1000000, 42)-10.4506<<endl;
    return 0;
}