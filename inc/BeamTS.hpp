#pragma once

//Locking
#include "Locking/inc/Beam.hpp"

class BeamTS : public Beam
{
public:
	//constructor
	BeamTS(void);

	//destructor
	~BeamTS(void);

private:
	//analysis
	void strains(double*, double, double) const override;
};