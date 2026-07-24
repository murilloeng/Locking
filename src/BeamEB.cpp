//Locking
#include "Locking/inc/BeamEB.hpp"

//Math
#include "Math/inc/Linear/Matrix.hpp"

//constructor
BeamEB::BeamEB(void)
{
	return;
}

//destructor
BeamEB::~BeamEB(void)
{
	return;
}

//analysis
void BeamEB::strains(double* B, double s, double L) const
{
	math::Matrix(B, 2, 4).zeros();
	B[1 + 2 * 1] = (6 * s - 4) / L;
	B[1 + 2 * 3] = (6 * s - 2) / L;
	B[1 + 2 * 0] = (12 * s - 6) / L / L;
	B[1 + 2 * 2] = (6 - 12 * s) / L / L;
}