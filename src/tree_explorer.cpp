#include <complex>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>

#include "ofMain.h"

#include "tree_explorer.h"
#include "Mobius.h"
#include "math_utils.h"
#include "klein_fractal_model.h"

using namespace std;

void KleinExplorer::set_next_state(int idx_gen){
	state[level + 1] = FSA[state[level]][idx_gen];
}

int KleinExplorer::get_next_state(int idx_gen){
	ofLog(OF_LOG_VERBOSE, "FSA[%d][%d] = %d", state[level], idx_gen, FSA[state[level]][idx_gen]);
	return FSA[state[level]][idx_gen];
}

int KleinExplorer::get_right_gen(){
	int idx_gen = 0;
	int i = 1;
	do{
		idx_gen = ((abs(tag[level] - 5) % 4) + i) % 4;
		i += 1;
	}while(get_next_state(idx_gen) == 0);

	return idx_gen;
}

int KleinExplorer::get_left_gen(){
	int idx_gen = 0;
	int i = 1;
	idx_gen = mod(tag[level + 1] + i, 4);

	return idx_gen;
}

int KleinExplorer::branch_terminated(){
	ofLog(OF_LOG_VERBOSE, "Branch termination @ level: %d", level) ;
	if (level >= max_depth){
		ofLog(OF_LOG_VERBOSE, "Hit max depth ") ;
		return 1;
	}

	int idx_gen = tag[level];

	vector<complex<double>> compare_arr;

	print_word();
	words[level].print();

	compare_arr.push_back(words[level].apply(fixedPoints[idx_gen][0]));
	ofLog(OF_LOG_VERBOSE, "FP[%d][0] = %f %f", idx_gen, real(fixedPoints[idx_gen][0]), imag(fixedPoints[idx_gen][0])); 
	for (int i = 1; i < fixedPoints[idx_gen].size(); i++){
		compare_arr.push_back(words[level].apply(fixedPoints[idx_gen][i]));


		ofLog(OF_LOG_VERBOSE, "FP[%d][%d] = %f %f", idx_gen, i, real(fixedPoints[idx_gen][i]), imag(fixedPoints[idx_gen][i])); 
		ofLog(OF_LOG_VERBOSE, "p0: %f %f, p1: %f %f, abs: %f (eps: %f) %d", real(compare_arr[i - 1]), imag(compare_arr[i - 1]), real(compare_arr[i]), imag(compare_arr[i]), abs(compare_arr[i] - compare_arr[i - 1]), epsilon); 

		if (abs(compare_arr[i] - compare_arr[i - 1]) > epsilon)
			return 0;
	}

	ofLog(OF_LOG_VERBOSE, "comp Size : %d", compare_arr.size()); 
	for (int i = 0; i < compare_arr.size() - 1; i++){
		float aspect_ratio = max(ofGetWidth(), ofGetHeight()) * 1.0/min(ofGetWidth(), ofGetHeight());
		float x0, y0, x1, y1;

		x0 = ofMap(real(compare_arr[i]), viewbox_xmin * aspect_ratio, viewbox_xmax * aspect_ratio, 0, ofGetWidth());
		y0 = ofMap(imag(compare_arr[i]), viewbox_ymin, viewbox_ymax, 0, ofGetHeight());
		x1 = ofMap(real(compare_arr[i + 1]), viewbox_xmin * aspect_ratio, viewbox_xmax * aspect_ratio, 0, ofGetWidth());
		y1 = ofMap(imag(compare_arr[i + 1]), viewbox_ymin, viewbox_ymax, 0, ofGetHeight());
		ofLog(OF_LOG_VERBOSE, "Line: [%.0f %.0f] -> [%.0f %.0f] (%d)", x0, y0, x1, y1, idx_gen);

		ofDrawLine(x0, y0, x1, y1);
	}

	return 1;
}

void KleinExplorer::backward_move(){
	ofLog(OF_LOG_VERBOSE, "Backward move @ level: %d", level) ;
	level -= 1;
	print_word();
}

int KleinExplorer::available_turn(){
	if (level == -1)
		return 1;

	int idx_gen = get_left_gen();

	ofLog(OF_LOG_VERBOSE, "Available Turn @ level: %d = %d ", level, FSA[state[level]][idx_gen]) ;
	if (FSA[state[level]][idx_gen] == 0)
		return 0;
	else
		return 1;
}

void KleinExplorer::turn_forward_move(){
	ofLog(OF_LOG_VERBOSE, "Turn Forward move @ level: %d", level) ;
	int idx_gen = get_left_gen();

	set_next_state(idx_gen);
	tag[level + 1] = idx_gen;

	if (level == -1)
		words[0] = generators[idx_gen];
	else
		words[level + 1] = words[level].compose(generators[idx_gen]);
	words[level + 1].print();

	level += 1;
	print_word();
}

void KleinExplorer::forward_move(){
	ofLog(OF_LOG_VERBOSE, "Forward move @ level: %d", level) ;
	int idx_gen = get_right_gen();

	set_next_state(idx_gen);

	tag[level + 1] = idx_gen;

	if (level == -1)
		words[0] = generators[idx_gen];
	else
		words[level + 1] = words[level].compose(generators[idx_gen]);

	words[level].print();
	level += 1;
	print_word();
}

void KleinExplorer::compute(){
	ofBackground(0);
	level = 0;
	tag[0] = 0;
	words[0] = generators[0];
	state[0] = 1;

	ofLog(OF_LOG_VERBOSE, "Compute @ level %d", level); 
	while (!(level == -1 && tag[0] == 3)){
		while (branch_terminated() == 0){
			forward_move();
		}

		do{	
			backward_move();
		}while(available_turn() == 0 && level != -1);

		if (level == -1 && tag[0] == 3){
			break;
		}

		turn_forward_move();
	}

}

void KleinExplorer::print_word(){
	string word = "";
	for (int i = 0; i <= level; i++){
		if (tag[i] == 0)
			word.append("a");
		else if (tag[i] == 1)
			word.append("A");
		else if (tag[i] == 2)
			word.append("b");
		else if (tag[i] == 3)
			word.append("B");
	}
	ofLog(OF_LOG_VERBOSE, "Current Word: %s\n", word.c_str());
}

KleinExplorer::KleinExplorer(int max_d, float eps, KleinFractalModel kfm){
	set_klein_model(kfm);
	set_compute_params(max_d, eps);
}

KleinExplorer::KleinExplorer(){}

void KleinExplorer::set_klein_model(KleinFractalModel kfm){
	memcpy(generators, kfm.generators, sizeof(MobiusT) * 4);
	fixedPoints = kfm.fixedPoints;
}

void KleinExplorer::set_compute_params(int max_d, float eps){
	max_depth = max_d;
	epsilon = eps; 
	tag.reserve(max_d + 1);
	state.reserve(max_d + 1);
	words.reserve(max_d + 1);
	fill(tag.begin(), tag.end(), 0);//Probably will screw things up
	fill(state.begin(), state.end(), 0);
	MobiusT defaultWord = MobiusT(0,0,0,0);
	fill(words.begin(), words.end(), defaultWord);
}

void KleinExplorer::set_coords(complex<float> center, float zoom){
	viewbox_xmin = real(center) - zoom;
	viewbox_xmax = real(center) + zoom;
	viewbox_ymin = imag(center) - zoom;
	viewbox_ymax = imag(center) + zoom;
}
