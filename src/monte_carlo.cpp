#include "monte_carlo.hpp"
#include <algorithm>  
#include <cmath>     
#include <random>

double mc_call(double S, double K, double r, double sigma, double T,int n_paths, unsigned seed){

    std::mt19937_64 rng(seed);
    std::normal_distribution<double> Z(0.0, 1.0);

    const double drift = (r-0.5*sigma*sigma)*T;
    const double vol=sigma*sqrt(T);
    
    double sum=0;
        for (int i = 0; i < n_paths; ++i) {
        const double z  = Z(rng);
        const double ST = S * std::exp(drift + vol * z);
        sum += std::max(ST - K, 0.0);
    }
    return std::exp(-r * T) * sum / n_paths;
}

double mc_put(double S, double K, double r, double sigma, double T,int n_paths, unsigned seed){

    std::mt19937_64 rng(seed);
    std::normal_distribution<double> Z(0.0, 1.0);

    const double drift = (r-0.5*sigma*sigma)*T;
    const double vol=sigma*sqrt(T);
    
    double sum=0;
        for (int i = 0; i < n_paths; ++i) {
        const double z  = Z(rng);
        const double ST = S * std::exp(drift + vol * z);
        sum += std::max(K - ST, 0.0);
    }
    return std::exp(-r * T) * sum / n_paths;



}