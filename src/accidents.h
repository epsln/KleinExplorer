#ifndef accidents_h
#define accidents_h

#include <complex>
#include <cmath>
#include <vector>

#include "klein_fractal_model.h"
#include "fraction.h"

complex<double> tracePoly(Fraction f, complex<double> ta, complex<double> tB, complex<double> taB);
complex<double> traceEqn(Fraction f, complex<double> mu);
void makeFareySeq(int denom, vector<Fraction> &fractionArr);
void makeFiboSeq(int lengthAnim, vector<Fraction> &fractionArr);
int makeContinuedFraction(int lengthAnim, double real, vector<Fraction> &fractionArr);

void getTraceFromFract(complex<double> *pz0, Fraction f);
void getSpecialWordFromFract(vector<int> &specialWord, Fraction f);
void getGeneratorsFromFraction(MobiusT* generators, Fraction f);

void newtonSolver(complex<double> *pZ0, Fraction f);
#endif
