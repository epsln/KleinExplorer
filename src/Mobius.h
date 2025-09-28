#ifndef Mobius_h
#define Mobius_h

#include <cmath>
#include <complex>
#include <vector>

using namespace std;

class MobiusT{
	complex<double> a;
	complex<double> b;
	complex<double> c;
	complex<double> d;
	public:
		complex<double> apply(complex<double> z);
		complex<double> compute_fixed_points();
		MobiusT compose(MobiusT a);
		MobiusT inverse();
		complex<double> trace();
		MobiusT(complex<double> a_n, complex<double> b_n, complex<double> c_n, complex<double> d_n);
		MobiusT();
		void print();
};	

#endif
