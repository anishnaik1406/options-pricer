#pragma once

struct MCResult { 
    double price;
    double std_err;
};
MCResult mc_call(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed);
MCResult mc_put(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed);
MCResult mc_call_antithetic(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed);
double mc_delta(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed,double h);
double mc_gamma(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed,double h);
double mc_vega(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed,double h);
MCResult mc_asian_call(double S, double K, double r, double sigma, double T, int m, int n_paths, unsigned seed);

