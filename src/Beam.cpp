//Locking
#include "Locking/inc/Beam.hpp"

//Math
#include "Math/inc/Linear/Vec3.hpp"
#include "Math/inc/Quadrature/Rules.hpp"
#include "Math/inc/Quadrature/Quadrature.hpp"

//FEA
#include "FEA/inc/Mesh/Nodes/DOF.hpp"
#include "FEA/inc/Mesh/Nodes/Node.hpp"

//constructor
Beam::Beam(void) : m_points{2}
{
	return;
}

//destructor
Beam::~Beam(void)
{
	return;
}

//data
uint32_t Beam::points(void) const
{
	return m_points;
}
uint32_t Beam::points(uint32_t points)
{
	return m_points = points;
}

uint32_t Beam::dof_set(uint32_t) const
{
	return 1 << uint32_t(fea::mesh::nodes::DOF::Translation_2) | 1 << uint32_t(fea::mesh::nodes::DOF::Rotation_3);
}

//tangents
void Beam::inertia(double*) const
{
	return;
}
void Beam::damping(double*) const
{
	return;
}
void Beam::stiffness(double* K) const
{
	//data
	math::Matrix B(2, 4);
	const double A = m_section->area();
	const double I = m_section->inertia(0);
	const double G = m_material->shear_modulus();
	const double E = m_material->elastic_modulus();
	const math::Vec3 x1 = node(0)->position_ref();
	const math::Vec3 x2 = node(1)->position_ref();
	const math::Matrix C = {{G * A, 0}, {0, E * I}};
	math::quadrature::Quadrature q(math::quadrature::Rule::Legendre, m_points);
	//stiffness
	math::Matrix(K, 4, 4).zeros();
	const double L = (x2 - x1).norm();
	for(uint32_t i = 0; i < m_points; i++)
	{
		const double s = q.point(i);
		const double w = q.weight(i);
		strains(B.data(), (s + 1) / 2, L);
		math::Matrix(K, 4, 4) += w * L / 2 * B.transpose() * C * B;
	}
}

//forces
void Beam::internal_force(double*) const
{
	return;
}

//analysis
void Beam::compute(void)
{
	return;
}