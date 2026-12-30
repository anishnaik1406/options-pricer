#include "monte_carlo.hpp"
#include <algorithm>
#include <cmath>
#include <random>

MCResult mc_call(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed)
{

    std::mt19937_64 rng(seed);
    std::normal_distribution<double> Z(0.0, 1.0);

    const double drift = (r - 0.5 * sigma * sigma) * T;
    const double vol = sigma * sqrt(T);

    double sum = 0,sum_sq=0;
    MCResult res;
    const double disc = std::exp(-r * T);
    for (int i = 0; i < n_paths; ++i)
    {
        const double z = Z(rng);
        const double ST = S * std::exp(drift + vol * z);
        const double p  = disc * std::max(ST - K, 0.0);
        sum+=p;
        sum_sq+=p*p;
    }
    double mean = sum/n_paths;
    double s2 = (sum_sq - n_paths*mean*mean)/(n_paths - 1);
    double std_err = std::sqrt(s2/n_paths);
    res.price=mean;
    res.std_err=std_err;
    return res;
}

MCResult mc_put(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed)
{

    std::mt19937_64 rng(seed);
    std::normal_distribution<double> Z(0.0, 1.0);

    const double drift = (r - 0.5 * sigma * sigma) * T;
    const double vol = sigma * sqrt(T);
    MCResult res;

    double sum = 0,sum_sq=0;
    const double disc = std::exp(-r * T);
    for (int i = 0; i < n_paths; ++i)
    {
        const double z = Z(rng);
        const double ST = S * std::exp(drift + vol * z);
        const double p  = disc * std::max(K - ST, 0.0);
        sum+=p;
        sum_sq+=p*p;
    }
    double mean = sum/n_paths;
    double s2 = (sum_sq - n_paths*mean*mean)/(n_paths - 1);
    double std_err = std::sqrt(s2/n_paths);
    res.price=mean;
    res.std_err=std_err;
    return res;
}

MCResult mc_call_antithetic(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed){
    std::mt19937_64 rng(seed);
    std::normal_distribution<double> Z(0.0, 1.0);

    const double drift = (r - 0.5 * sigma * sigma) * T;
    const double vol = sigma * sqrt(T);

    double sum = 0,sum_sq=0;
    MCResult res;
    const double disc = std::exp(-r * T);
    for (int i = 0; i < n_paths/2; ++i)
    {
        const double z = Z(rng);
        const double ST1 = S * std::exp(drift + vol * z);
        const double ST2 = S * std::exp(drift - vol * z);
        const double p  = disc * ((std::max(ST1 - K, 0.0)+std::max(ST2 - K, 0.0))/2);
        sum+=p;
        sum_sq+=p*p;
    }
    double mean = sum/(n_paths/2);
    double s2 = (sum_sq - (n_paths/2)*mean*mean)/(n_paths/2 - 1);
    double std_err = std::sqrt(s2/(n_paths/2));
    res.price=mean;
    res.std_err=std_err;
    return res;
}

double mc_delta(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed,double h){

    double up=mc_call(S+h,K,r,sigma,T,n_paths,seed).price;
    double down=mc_call(S-h,K,r,sigma,T,n_paths,seed).price;
    return(up-down)/(2*h);
}

double mc_gamma(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed,double h){

    double up=mc_call(S+h,K,r,sigma,T,n_paths,seed).price;
    double down=mc_call(S-h,K,r,sigma,T,n_paths,seed).price;
    double mid=mc_call(S,K,r,sigma,T,n_paths,seed).price;
    return(up-2*mid+down)/(h*h);
}

double mc_vega(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed,double h){

    double up=mc_call(S,K,r,sigma+h,T,n_paths,seed).price;
    double down=mc_call(S,K,r,sigma-h,T,n_paths,seed).price;
    return(up-down)/(2*h);
}

MCResult mc_asian_call(double S, double K, double r, double sigma, double T, int m, int n_paths, unsigned seed){

    std::mt19937_64 rng(seed);
    std::normal_distribution<double> Z(0.0, 1.0);

    const double dt=T/m;
    const double drift = (r - 0.5 * sigma * sigma) * dt;
    const double vol = sigma * sqrt(dt);
    const double disc = std::exp(-r * T);

    double sum = 0,sum_sq=0;
    MCResult res;
    
    for (int i = 0; i < n_paths; ++i)
    {
        
        double St = S;
        double path_sum=0;
        for(int j=1;j<=m;j++){
            const double z = Z(rng);
            St*=std::exp(drift + vol * z);
            path_sum+=St;
        }
        const double A=path_sum/m;
        const double p  = disc * std::max(A - K, 0.0);
        sum+=p;
        sum_sq+=p*p;
    }
    double mean = sum/n_paths;
    double s2 = (sum_sq - n_paths*mean*mean)/(n_paths - 1);
    double std_err = std::sqrt(s2/n_paths);
    res.price=mean;
    res.std_err=std_err;
    return res;
}