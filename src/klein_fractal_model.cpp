#include "klein_fractal_model.h"
#include "math_utils.h"
#include <vector>
#include <cstring>
#include <string>
#include <algorithm>
#include "ofMain.h"

using namespace std;

KleinFractalModel::KleinFractalModel(){}

KleinFractalModel::KleinFractalModel(MobiusT gen[4], Fraction spe_fract): special_fract(spe_fract){
	memcpy(generators, gen, sizeof(MobiusT) * 4);
	compute_fixed_points();
	
}

void KleinFractalModel::compute_fixed_points(){
	// See pp. 276
	int num = 1;
	int c = special_fract.q;
	vector<int> special_word, special_word_inv;
	int gen;
	do{
		if (num + special_fract.q > special_fract.p + special_fract.q){
			c = -special_fract.p;
			gen = 0;
		}

		else if (num - special_fract.p < 1){
			c = special_fract.q;
			gen = 3;
		}

		num += c;
		special_word.push_back(gen);
	}while(num != 1);

	reverse(special_word.begin(), special_word.end());

	for (int i = 0; i < special_word.size(); i++){
		if (special_word[i] == 0)
			special_word_inv.push_back(1);
		if (special_word[i] == 3)
			special_word_inv.push_back(2);

	}
	
	string wo = "";
	vector<vector<int>> special_words;

	vector<complex<double>> fp;
	//Couldn't find a better way to init 
	fixedPoints.push_back(vector<complex<double>> {0.});
	fixedPoints.push_back(vector<complex<double>> {0.});
	fixedPoints.push_back(vector<complex<double>> {0.});
	fixedPoints.push_back(vector<complex<double>> {0.});
	
	special_words.push_back({0, 2, 1, 3});
	//special_words.push_back({0});
	special_words.push_back({2});
	//special_words.push_back({2});
special_words.push_back(special_word);
	special_words.push_back({3});
special_words.push_back(special_word_inv);
	special_words.push_back({3, 1, 2, 0});

	int idx_gen;
	generators[0].print();
	generators[1].print();
	generators[2].print();
	generators[3].print();
	ofLog(OF_LOG_VERBOSE, "\n"); 

	for (auto word: special_words){
		for (int i = 0; i < word.size(); i++){
			wo = "";
			vector<int> perm;
			cyclic_permutation(word, perm, -i);
			MobiusT m = generators[perm[0]];

			if (perm[0] == 0)
				wo.append("a");
			else if (perm[0] == 1)
				wo.append("A");
			else if (perm[0] == 2)
				wo.append("b");
			else if (perm[0] == 3)
				wo.append("B");

			for (int j = 1; j < perm.size(); j++){
				m = m.compose(generators[perm[j]]);
				if (perm[j] == 0)
					wo.append("a");
				else if (perm[j] == 1)
					wo.append("A");
				else if (perm[j] == 2)
					wo.append("b");
				else if (perm[j] == 3)
					wo.append("B");
			}
			m.print();
			ofLog(OF_LOG_VERBOSE, "%s %f %f %f %f\n", wo.c_str(), real(m.compute_fixed_points()), imag(m.compute_fixed_points()), real(m.trace()), imag(m.trace()));

			idx_gen = perm.back();
			fixedPoints[idx_gen].push_back(m.compute_fixed_points());
		}
	}
	for (int i = 0; i < 4; i++){
		fixedPoints[i].erase(fixedPoints[i].begin());
	}
	for (int i = 0; i < 4; i++){
		for (int j = 0; j < fixedPoints[i].size(); j++){
		ofLog(OF_LOG_VERBOSE, "FP[%d][%d] = %f %f", i, j, real(fixedPoints[i][j]), imag(fixedPoints[i][j])); 
		}
	}
}

