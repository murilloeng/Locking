//Locking
#include "Locking/inc/BeamTS.hpp"

//Math
#include "Math/inc/Linear/Matrix.hpp"

//constructor
BeamTS::BeamTS(void)
{
	return;
}

//destructor
BeamTS::~BeamTS(void)
{
	return;
}

//analysis
void BeamTS::strains(double* B, double s, double L) const
{
	B[1 + 2 * 0] = 0;
	B[1 + 2 * 2] = 0;
	B[0 + 2 * 3] = -s;
	B[0 + 2 * 1] = s - 1;
	B[0 + 2 * 0] = -1 / L;
	B[0 + 2 * 2] = +1 / L;
	B[1 + 2 * 1] = -1 / L;
	B[1 + 2 * 3] = +1 / L;
}