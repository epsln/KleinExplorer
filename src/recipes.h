#ifndef Recipes_h
#define Recipes_h
#include <complex>
#include "Mobius.h"


//TODO: Couple this with FractalModelFactory with a Recipe as it is more logical
void maskitRecipe(complex<double> ta, MobiusT* gens);

void grandmaRecipe(complex<double> ta, complex<double> tb, MobiusT* gens);

void grandmaSpecialRecipe(complex<double> ta, complex<double> tb, complex<double> tab, MobiusT* gens);

void jorgensen(complex<double> ta, complex<double> tb, MobiusT* gens);

#endif
