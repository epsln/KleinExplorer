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

static constexpr int PARALLEL_DEPTH_CUTOFF = 3;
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
		double aspect_ratio = max(ofGetWidth(), ofGetHeight()) * 1.0/min(ofGetWidth(), ofGetHeight());
		double x0, y0, x1, y1;
		complex<double> z0, z1;
		const complex<double> I(0.0, 1.0);
		const complex<double> one(1.0, 0.0);

		z0 = compare_arr[i];
		z1 = compare_arr[i + 1];
		if (band_transform){
			z0 = (-I * z0 - I)/(z0 - one);
			z1 = (-I * z1 - I)/(z1 - one);
		}

		x0 = ofMap(real(z0), viewbox_xmin * aspect_ratio, viewbox_xmax * aspect_ratio, 0, ofGetWidth());
		y0 = ofMap(imag(z0), viewbox_ymin, viewbox_ymax, 0, ofGetHeight());
		x1 = ofMap(real(z1), viewbox_xmin * aspect_ratio, viewbox_xmax * aspect_ratio, 0, ofGetWidth());
		y1 = ofMap(imag(z1), viewbox_ymin, viewbox_ymax, 0, ofGetHeight());

		//x0 = ofMap(real(compare_arr[i]), viewbox_xmin * aspect_ratio, viewbox_xmax * aspect_ratio, 0, ofGetWidth());
		//y0 = ofMap(imag(compare_arr[i]), viewbox_ymin, viewbox_ymax, 0, ofGetHeight());
		//x1 = ofMap(real(compare_arr[i + 1]), viewbox_xmin * aspect_ratio, viewbox_xmax * aspect_ratio, 0, ofGetWidth());
		//y1 = ofMap(imag(compare_arr[i + 1]), viewbox_ymin, viewbox_ymax, 0, ofGetHeight());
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

void KleinExplorer::explore_branch(int root_gen, int root_state, std::vector<LineSegment>& result) {
    int level = 0;
    std::vector<int>     tag(max_depth + 2, 0);
    std::vector<int>     state(max_depth + 2, 0);
    std::vector<MobiusT> words(max_depth + 2, MobiusT(1,0,0,1));

    tag[0]   = root_gen;
    state[0] = root_state;
    words[0] = generators[root_gen];

    while (level >= 0) {
        int idx_gen = tag[level];
        std::vector<complex<double>> pts;
        pts.push_back(words[level].apply(fixedPoints[idx_gen][0]));

        bool converged = true;
        for (int i = 1; i < (int)fixedPoints[idx_gen].size(); i++) {
            pts.push_back(words[level].apply(fixedPoints[idx_gen][i]));
            if (abs(pts[i] - pts[i-1]) > epsilon) {
                converged = false;
                break;
            }
        }

        if (converged || level >= max_depth) {
            if (converged) {
                double aspect_ratio = max(ofGetWidth(), ofGetHeight()) * 1.0
                                    / min(ofGetWidth(), ofGetHeight());
                const complex<double> I(0.0, 1.0);
                const complex<double> one(1.0, 0.0);

                for (int i = 0; i < (int)pts.size() - 1; i++) {
                    complex<double> z0 = pts[i];
                    complex<double> z1 = pts[i + 1];
                    if (band_transform) {
                        z0 = (-I * z0 - I) / (z0 - one);
                        z1 = (-I * z1 - I) / (z1 - one);
                    }
                    LineSegment seg;
                    seg.x0 = ofMap(real(z0), viewbox_xmin * aspect_ratio, viewbox_xmax * aspect_ratio, 0, ofGetWidth());
                    seg.y0 = ofMap(imag(z0), viewbox_ymin, viewbox_ymax, 0, ofGetHeight());
                    seg.x1 = ofMap(real(z1), viewbox_xmin * aspect_ratio, viewbox_xmax * aspect_ratio, 0, ofGetWidth());
                    seg.y1 = ofMap(imag(z1), viewbox_ymin, viewbox_ymax, 0, ofGetHeight());
                    result.push_back(seg);
                }
            }

            // Backtrack: find next sibling
            while (level >= 0) {
                int parent_state = (level > 0) ? state[level-1] : root_state;
                int next_gen = -1;
                for (int g = tag[level] + 1; g < 4; g++) {
                    if (FSA[parent_state][g] != 0) {
                        next_gen = g;
                        break;
                    }
                }
                if (next_gen != -1) {
                    tag[level]   = next_gen;
                    state[level] = FSA[parent_state][next_gen];
                    words[level] = (level > 0)
                                 ? words[level-1].compose(generators[next_gen])
                                 : generators[next_gen];
                    break;
                }
                level--;
            }

        } else {
            // Go deeper: first valid child
            int next_gen = -1;
            for (int g = 0; g < 4; g++) {
                if (FSA[state[level]][g] != 0) {
                    next_gen = g;
                    break;
                }
            }
            if (next_gen == -1) { level--; continue; }

            level++;
            tag[level]   = next_gen;
            state[level] = FSA[state[level-1]][next_gen];
            words[level] = words[level-1].compose(generators[next_gen]);
        }
    }
}

void KleinExplorer::compute() {
    std::vector<std::vector<LineSegment>> threadResults(4);
    std::vector<std::thread> threads;

    for (int g = 0; g < 4; g++) {
        threads.emplace_back([this, g, &threadResults]() {
            explore_branch(g, g + 1, threadResults[g]);
        });
    }

    for (auto& t : threads) t.join();

    lineBuffer.clear();
    for (auto& r : threadResults)
        lineBuffer.insert(lineBuffer.end(), r.begin(), r.end());
}

// ---- Call this from ofApp::draw() instead of compute() ----
void KleinExplorer::draw() {
	 ofBackground(0);
	compute();
	for (const auto& seg : lineBuffer){
		ofDrawLine(seg.x0, seg.y0, seg.x1, seg.y1);
		ofLog(OF_LOG_VERBOSE, "Writing line: %f %f %f %f", seg.x0, seg.y0, seg.x1, seg.y1) ;
}
}

/*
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
	 */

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

KleinExplorer::KleinExplorer(int max_d, double eps, KleinFractalModel kfm){
	set_klein_model(kfm);
	set_compute_params(max_d, eps);
}

KleinExplorer::KleinExplorer(){}

void KleinExplorer::set_band_transform(bool band){

	band_transform = band;
}

void KleinExplorer::set_klein_model(KleinFractalModel kfm){
	memcpy(generators, kfm.generators, sizeof(MobiusT) * 4);
	fixedPoints = kfm.fixedPoints;
}

void KleinExplorer::set_compute_params(int max_d, double eps){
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

void KleinExplorer::set_coords(complex<double> center, double zoom){
	viewbox_xmin = real(center) - zoom;
	viewbox_xmax = real(center) + zoom;
	viewbox_ymin = imag(center) - zoom;
	viewbox_ymax = imag(center) + zoom;
}
