#ifndef KleinFractalModel_h
#define KleinFractalModel_h
#include <vector>

#include "fraction.h"
#include "Mobius.h"

using namespace std;

class KleinFractalModel{
  Fraction special_fract;
	bool bands_mode = false;

	public:
		MobiusT generators[4];
		vector<vector<complex<double>>> fixedPoints;
		KleinFractalModel(MobiusT gen[4], Fraction spe_fract);	
		KleinFractalModel();	
		
	private:
		void compute_fixed_points();
};

#endif
