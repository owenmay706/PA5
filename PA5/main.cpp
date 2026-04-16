#include "Simulation.hpp"

int main(void) {
	srand(time(NULL));
	Simulation s;

	s.runSimulation(1440);

	return 0;
}