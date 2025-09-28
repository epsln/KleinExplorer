#include <complex>
#include <cmath>
#include "ofMain.h"

#include "recipes.h"
#include "Mobius.h"

using namespace std;

void maskitRecipe(complex<double> ta, MobiusT gens[4]){
	//See pp. 259
	//
	const complex<double> i(0.0, 1.0);

	MobiusT a = MobiusT(-i * ta, -i, -i, 0);
	MobiusT b = MobiusT(1, 2, 0, 1);
	MobiusT A = a.inverse();
	MobiusT B = b.inverse();

	gens[0] = a;
	gens[1] = A;
	gens[2] = b;
	gens[3] = B;
}

void grandmaRecipe(complex<double> ta, complex<double> tb, MobiusT* gens){
	if (ta == (double)0 && tb == (double)0){
		printf("Error ! ta and tb cannot be both == 0 !\n Exiting...\n");
		exit(-3);
	}
	const complex<double> i(0.0, 1.0);
	//Couldnt figure out a better way to multiply complex doubles with anything
	//WTF C++ ???
	const double two = (double) 2;
	const double four = (double) 4;

	complex<double> a = 1;
	complex<double> b = (-ta * tb);
	complex<double> c = ta * ta + tb * tb;
	complex<double> delta = b*b - four * a * c; 
	complex<double> tab = (-b - sqrt(delta))/(two * a); 
	complex<double> z0 = ((tab - two) * tb)/(tb * tab - two * ta + two * i * tab);

	MobiusT ma = MobiusT(ta/two, (ta*tab - two * tb + four * i)/(z0*(two * tab + four)),
										  ((ta * tab - two * tb - four * i)*z0)/(two * tab - four), ta/two);

	MobiusT mb = MobiusT((tb - two * i)/two, tb/two, tb/two, (tb + two * i)/two);
	MobiusT mA = ma.inverse();
	MobiusT mB = mb.inverse();

	gens[0] = ma;
	gens[1] = mA;
	gens[2] = mb;
	gens[3] = mB;
}

void grandmaSpecialRecipe(complex<double> ta, complex<double> tb, complex<double> tab, MobiusT* gens){
	//Grandma's Special four-alarm two generator group recipe 
	//See pp. 261
	//	printf("ta:  %lf + %lf\n", creal(ta), cimag(ta));
	//	printf("tb:  %lf + %lf\n", creal(tb), cimag(tb));
	//	printf("tab: %lf + %lf\n", creal(tab), cimag(tab));
	const complex<double> i(0.0, 1.0);
	const double two = (double) 2;
	const double four = (double) 4;

	complex<double> tc = ta * ta + tb * tb + tab * tab - ta * tb * tab - two;
	complex<double> Q  = sqrt(two - tc);	
	complex<double> R = 0;

	if (abs(tab) == two){ 
		printf("Error ! taB cannot be == +/- 2 !\n Exiting...\n");
		exit(-3);
	}
	if (abs(tc + i * Q * sqrt(tc + two)) >= two)
		R = sqrt(tc + two);
	else
		R = -sqrt(tc + two);

	complex<double> z0 = ((tab - two) * (tb + R))/(tb * tab - two * ta + i * Q * tab);

	MobiusT a = MobiusT(ta/two,  (ta * tab - two * tb + two * i * Q)/(z0 * (two * tab + four)), 
											((ta * tab - two * tb - two * i * Q) * z0)/(two * tab - four), ta/two);

	MobiusT b = MobiusT((tb - i * Q)/two, (tb * tab - two * ta - i * Q * tab)/(z0 * (two * tab + four)), 
											((tb * tab - two * ta + i * Q * tab) * z0)/(two * tab - four), (tb + i * Q)/two);  

	MobiusT A = a.inverse();
	MobiusT B = b.inverse();

	gens[0] = a;
	gens[1] = A;
	gens[2] = b;
	gens[3] = B;
}

void jorgensen(complex<double> ta, complex<double> tb, MobiusT* gens){
	const complex<double> i(0.0, 1.0);
	const double two = (double) 2;
	const double four = (double) 4;

	ofLog(OF_LOG_VERBOSE, "ta: %f %f, tb: %f %f", real(ta), imag(ta), real(tb), imag(tb)) ;
	complex<double> z   = 1/two * (ta * tb - sqrt(ta * ta * tb * tb - four * ta * ta - four * tb * tb));
	complex<double> tab = z;

	MobiusT a = MobiusT(ta - tb / tab, ta / (tab * tab), ta, tb/tab);
	MobiusT b = MobiusT(tb - ta / tab, -tb / (tab * tab), -tb, ta / tab);

	MobiusT A = a.inverse();
	MobiusT B = b.inverse();

	gens[0] = a;
	gens[1] = A;
	gens[2] = b;
	gens[3] = B;
}
