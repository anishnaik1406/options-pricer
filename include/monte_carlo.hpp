#pragma once
double mc_call(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed);
double mc_put(double S, double K, double r, double sigma, double T, int n_paths, unsigned seed);