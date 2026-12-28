#pragma once
double norm_cdf(double x);
double bs_call(double S,double K,double r,double sigma, double T);
double bs_put(double S,double K,double r,double sigma, double T);
double norm_pdf(double x);
double bs_delta_call(double S, double K, double r, double sigma, double T);
double bs_delta_put(double S, double K, double r, double sigma, double T);
double bs_gamma(double S, double K, double r, double sigma, double T);
double bs_vega(double S, double K, double r, double sigma, double T);