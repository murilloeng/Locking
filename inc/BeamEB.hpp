#pragma once

//Locking
#include "Locking/inc/Beam.hpp"

class BeamEB : public Beam
{
public:
	//constructor
	BeamEB(void);

	//destructor
	~BeamEB(void);

private:
	//analysis
	void strains(double*, double, double) const override;
};