    #include "black_scholes.hpp"
    #include <cmath>
    const double PI = 3.14159265358979323846;


    double d1(double S,double K,double r,double sigma, double T){
        
        double d=(log(S/K)+(r+(sigma*sigma)/2)*T)/(sigma*(sqrt(T)));
        return d;
    }
    double norm_cdf(double x){
        return 0.5*erfc(-x/(sqrt(2.0)));
    }
    double bs_call(double S,double K,double r,double sigma, double T){
        double D1 = d1(S, K, r, sigma, T);
        double D2 = D1 - sigma * std::sqrt(T);
        return (S*(norm_cdf(D1)))-(K*(exp(-r*T))*(norm_cdf(D2)));
    }
    double bs_put(double S,double K,double r,double sigma, double T){
        double D1 = d1(S, K, r, sigma, T);
        double D2 = D1 - sigma * std::sqrt(T);
        return (-S*(norm_cdf(-D1)))+(K*(exp(-r*T))*(norm_cdf(-D2)));
    }
    double norm_pdf(double x){
        return exp(-(x*x/2)) / sqrt(2*PI);
    }
    double bs_delta_call(double S, double K, double r, double sigma, double T){
        return norm_cdf(d1(S,K,r,sigma,T));
    }
    double bs_delta_put(double S, double K, double r, double sigma, double T){
        return norm_cdf(d1(S,K,r,sigma,T))-1;
    }
    double bs_gamma(double S, double K, double r, double sigma, double T){
        double gamma=norm_pdf(d1(S,K,r,sigma,T))/(S*sigma*sqrt(T));
        return gamma;
    }
    double bs_vega(double S, double K, double r, double sigma, double T){
        double vega=S*norm_pdf(d1(S,K,r,sigma,T))*sqrt(T);
        return vega;
    }