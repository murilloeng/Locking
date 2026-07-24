#pragma once

//FEA
#include "FEA/inc/Mesh/Elements/Mechanic/Frame.hpp"

class Beam : public fea::mesh::elements::Frame
{
public:
	//constructor
	Beam(void);

	//destructor
	virtual ~Beam(void);

	//data
	uint32_t points(uint32_t);
	uint32_t points(void) const;

	uint32_t dof_set(uint32_t) const override;

	//tangents
	void inertia(double*) const override;
	void damping(double*) const override;
	void stiffness(double*) const override;

	//forces
	void internal_force(double*) const override;

private:
	//analysis
	void compute(void) override;
	virtual void strains(double*, double, double) const = 0;

	//data
	uint32_t m_points;
};