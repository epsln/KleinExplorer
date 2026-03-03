#ifndef KleinExplorer_h
#define KleinExplorer_h

#include <cmath>
#include <complex>
#include <vector>
#include <array>
#include <unordered_set>

#include "Mobius.h"
#include "klein_fractal_model.h"

#include "ThreadPool.h"
#include <mutex>

// One screen-space line segment
struct LineSegment {
	float x0, y0, x1, y1;
};

// Padded to avoid false sharing between threads
struct alignas(64) ThreadLocalBuffer {
	std::vector<LineSegment> lines;
};

class KleinExplorer{
	//Used for multiproc
	int start_tag = 0;
	int start_state = 1;
	MobiusT generators[4];
	MobiusT start_word = generators[0]; //TODO implement this for multiproc
	int level = 0;
	double epsilon;
	int max_depth;

	bool band_transform = false;

	vector<int> tag;
	vector<int> state;

	// Threading
	std::vector<LineSegment> lineBuffer;


	//Default FSA for now
	int FSA[5][4] = {{1, 2, 3, 4}, {1, 0, 3, 4}, {0, 2, 3, 4}, {1, 2, 3, 0}, {1, 2, 0, 4}};
	vector<MobiusT> words;
	vector<vector<complex<double>>> fixedPoints;

	double viewbox_xmin = -1.1;
	double viewbox_xmax =  1.1;
	double viewbox_ymin = -1.1;
	double viewbox_ymax =  1.1;

	public:
	KleinExplorer();
	KleinExplorer(int max_d, double epsilon, KleinFractalModel kfm);
	void set_next_state(int idx_gen);
	int get_next_state(int idx_gen);
	int get_right_gen();
	int get_left_gen();
	int branch_terminated();
	void backward_move();
	int available_turn();
	void turn_forward_move();
	void forward_move();
	void compute();
	void print_word();
	void explore_branch(int root_gen, int root_state, std::vector<LineSegment>& result);
	void draw();
	void set_klein_model(KleinFractalModel kfm);
	void set_band_transform(bool band_transform);
	void set_compute_params(int max_d, double epsilon);
	void set_coords(complex<double> center, double zoom);
};

#endif
