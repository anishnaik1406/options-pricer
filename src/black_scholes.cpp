#include "black_scholes.hpp"
#include <cmath>

double norm_cdf(double x){
    return 0.5*erfc(-x/(sqrt(2.0)));
}
double bs_call(double S,double K,double r,double sigma, double T){
    double d1=(log(S/K)+(r+(sigma*sigma)/2)*T)/(sigma*(sqrt(T)));
    double d2=d1-sqrt(T)*sigma;
    return (S*(norm_cdf(d1)))-(K*(exp(-r*T))*(norm_cdf(d2)));
}
double bs_put(double S,double K,double r,double sigma, double T){
    double d1=(log(S/K)+(r+(sigma*sigma)/2)*T)/(sigma*(sqrt(T)));
    double d2=d1-sqrt(T)*sigma;
    return (-S*(norm_cdf(-d1)))+(K*(exp(-r*T))*(norm_cdf(-d2)));
}