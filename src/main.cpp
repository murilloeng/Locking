//std
#include <cstdlib>

//FEA
#include "FEA/inc/Model.hpp"

#include "FEA/inc/Mesh/Mesh.hpp"
#include "FEA/inc/Mesh/Nodes/DOF.hpp"
#include "FEA/inc/Mesh/Nodes/Node.hpp"

#include "FEA/inc/Boundary/Boundary.hpp"
#include "FEA/inc/Boundary/Loads/LoadCase.hpp"

#include "FEA/inc/Analysis/Analysis.hpp"
#include "FEA/inc/Analysis/Solvers/Type.hpp"
#include "FEA/inc/Analysis/Solvers/StaticLinear.hpp"

//Sections
#include "Sections/inc/Generic.hpp"

//Materials
#include "Materials/inc/Mechanic/Uniaxial.hpp"

//Locking
#include "Locking/inc/BeamEB.hpp"
#include "Locking/inc/BeamTS.hpp"

//data
static const uint32_t ne = 100;
static const double L = 1.00e+01;
static const double A = 1.00e-02;
static const double I = 1.00e-04;
static const double v = 3.00e-01;
static const double E = 2.10e+11;
static const double M = 1.00e+03;
static sections::Generic section;
static materials::Uniaxial material;

void setup(fea::Model& model)
{
	//section
	section.area(A);
	section.inertia(0, I);
	//material
	material.poisson_ratio(v);
	material.elastic_modulus(E);
	//solver
	model.analysis()->type(fea::analysis::Type::StaticLinear);
	model.analysis()->solver_static_linear()->load_combination(0);
	model.analysis()->solver_static_linear()->watch_dof().dof(fea::mesh::nodes::DOF::Translation_2);
}

void pure_bending_pinned(void)
{
	//data
	fea::Model model;
	const double ta1 = -M * L / 2 / E / I;
	const double ta2 = +M * L / 2 / E / I;
	FILE* file = fopen("pure-bending-pinned.txt", "w");
	//mesh
	setup(model);
	for(uint32_t mesh = 1; mesh <= ne; mesh++)
	{
		//model
		model.clear();
		//nodes
		for(uint32_t i = 0; i < 3; i++)
		{
			for(uint32_t j = 0; j <= mesh; j++)
			{
				model.mesh()->create_node(L * j / mesh, 0, 0);
			}
		}
		//elements
		for(uint32_t i = 0; i < mesh; i++)
		{
			Beam* b1 = new BeamEB;
			Beam* b2 = new BeamTS;
			Beam* b3 = new BeamTS;
			b3->points(1);
			b1->section(&section);
			b2->section(&section);
			b3->section(&section);
			b1->material(&material);
			b2->material(&material);
			b3->material(&material);
			b1->append_node(i + 0 + 0 * (mesh + 1));
			b1->append_node(i + 1 + 0 * (mesh + 1));
			b2->append_node(i + 0 + 1 * (mesh + 1));
			b2->append_node(i + 1 + 1 * (mesh + 1));
			b3->append_node(i + 0 + 2 * (mesh + 1));
			b3->append_node(i + 1 + 2 * (mesh + 1));
			model.mesh()->append_element(b1);
			model.mesh()->append_element(b2);
			model.mesh()->append_element(b3);
		}
		//loads
		model.boundary()->create_load_case();
		model.boundary()->create_load_combination(0, false, 1);
		model.boundary()->load_case(0)->create_load_node(0 * mesh + 0, fea::mesh::nodes::DOF::Rotation_3, -M);
		model.boundary()->load_case(0)->create_load_node(1 * mesh + 0, fea::mesh::nodes::DOF::Rotation_3, +M);
		model.boundary()->load_case(0)->create_load_node(1 * mesh + 1, fea::mesh::nodes::DOF::Rotation_3, -M);
		model.boundary()->load_case(0)->create_load_node(2 * mesh + 1, fea::mesh::nodes::DOF::Rotation_3, +M);
		model.boundary()->load_case(0)->create_load_node(2 * mesh + 2, fea::mesh::nodes::DOF::Rotation_3, -M);
		model.boundary()->load_case(0)->create_load_node(3 * mesh + 2, fea::mesh::nodes::DOF::Rotation_3, +M);
		//supports
		model.boundary()->create_support(0 * mesh + 0, fea::mesh::nodes::DOF::Translation_2);
		model.boundary()->create_support(1 * mesh + 0, fea::mesh::nodes::DOF::Translation_2);
		model.boundary()->create_support(1 * mesh + 1, fea::mesh::nodes::DOF::Translation_2);
		model.boundary()->create_support(2 * mesh + 1, fea::mesh::nodes::DOF::Translation_2);
		model.boundary()->create_support(2 * mesh + 2, fea::mesh::nodes::DOF::Translation_2);
		model.boundary()->create_support(3 * mesh + 2, fea::mesh::nodes::DOF::Translation_2);
		//solver
		model.analysis()->solver_static_linear()->watch_dof().node(mesh);
		model.analysis()->solver_static_linear()->watch_dof().dof(fea::mesh::nodes::DOF::Rotation_3);
		//solve
		model.solve();
		//write
		const double t11 = model.mesh()->node(0 * mesh + 0)->state(fea::mesh::nodes::DOF::Rotation_3);
		const double t12 = model.mesh()->node(1 * mesh + 0)->state(fea::mesh::nodes::DOF::Rotation_3);
		const double t21 = model.mesh()->node(1 * mesh + 1)->state(fea::mesh::nodes::DOF::Rotation_3);
		const double t22 = model.mesh()->node(2 * mesh + 1)->state(fea::mesh::nodes::DOF::Rotation_3);
		const double t31 = model.mesh()->node(2 * mesh + 2)->state(fea::mesh::nodes::DOF::Rotation_3);
		const double t32 = model.mesh()->node(3 * mesh + 2)->state(fea::mesh::nodes::DOF::Rotation_3);
		fprintf(file, "%3d %.6e %.6e %.6e %.6e %.6e %.6e %.6e %.6e\n", mesh, ta1, ta2, t11, t12, t21, t22, t31, t32);
	}
	fclose(file);
}
void pure_bending_cantilever(void)
{
	//data
	fea::Model model;
	const uint32_t ne = 100;
	const double ta = M * L / E / I;
	const double va = M * L * L / 2 / E / I;
	FILE* file = fopen("pure-bending-cantilever.txt", "w");
	//mesh
	setup(model);
	for(uint32_t mesh = 1; mesh <= ne; mesh++)
	{
		//model
		model.clear();
		//nodes
		for(uint32_t i = 0; i < 3; i++)
		{
			for(uint32_t j = 0; j <= mesh; j++)
			{
				model.mesh()->create_node(L * j / mesh, 0, 0);
			}
		}
		//elements
		for(uint32_t i = 0; i < mesh; i++)
		{
			Beam* b1 = new BeamEB;
			Beam* b2 = new BeamTS;
			Beam* b3 = new BeamTS;
			b3->points(1);
			b1->section(&section);
			b2->section(&section);
			b3->section(&section);
			b1->material(&material);
			b2->material(&material);
			b3->material(&material);
			b1->append_node(i + 0 + 0 * (mesh + 1));
			b1->append_node(i + 1 + 0 * (mesh + 1));
			b2->append_node(i + 0 + 1 * (mesh + 1));
			b2->append_node(i + 1 + 1 * (mesh + 1));
			b3->append_node(i + 0 + 2 * (mesh + 1));
			b3->append_node(i + 1 + 2 * (mesh + 1));
			model.mesh()->append_element(b1);
			model.mesh()->append_element(b2);
			model.mesh()->append_element(b3);
		}
		//loads
		model.boundary()->create_load_case();
		model.boundary()->create_load_combination(0, false, 1);
		model.boundary()->load_case(0)->create_load_node(1 * mesh + 0, fea::mesh::nodes::DOF::Rotation_3, M);
		model.boundary()->load_case(0)->create_load_node(2 * mesh + 1, fea::mesh::nodes::DOF::Rotation_3, M);
		model.boundary()->load_case(0)->create_load_node(3 * mesh + 2, fea::mesh::nodes::DOF::Rotation_3, M);
		//supports
		model.boundary()->create_support(0 * mesh + 0, fea::mesh::nodes::DOF::Rotation_3);
		model.boundary()->create_support(1 * mesh + 1, fea::mesh::nodes::DOF::Rotation_3);
		model.boundary()->create_support(2 * mesh + 2, fea::mesh::nodes::DOF::Rotation_3);
		model.boundary()->create_support(0 * mesh + 0, fea::mesh::nodes::DOF::Translation_2);
		model.boundary()->create_support(1 * mesh + 1, fea::mesh::nodes::DOF::Translation_2);
		model.boundary()->create_support(2 * mesh + 2, fea::mesh::nodes::DOF::Translation_2);
		//solver
		model.analysis()->solver_static_linear()->watch_dof().node(mesh);
		//solve
		model.solve();
		//write
		const double t1 = model.mesh()->node(1 * mesh + 0)->state(fea::mesh::nodes::DOF::Rotation_3);
		const double t2 = model.mesh()->node(2 * mesh + 1)->state(fea::mesh::nodes::DOF::Rotation_3);
		const double t3 = model.mesh()->node(3 * mesh + 2)->state(fea::mesh::nodes::DOF::Rotation_3);
		const double v1 = model.mesh()->node(1 * mesh + 0)->state(fea::mesh::nodes::DOF::Translation_2);
		const double v2 = model.mesh()->node(2 * mesh + 1)->state(fea::mesh::nodes::DOF::Translation_2);
		const double v3 = model.mesh()->node(3 * mesh + 2)->state(fea::mesh::nodes::DOF::Translation_2);
		fprintf(file, "%3d %.6e %.6e %.6e %.6e %.6e %.6e %.6e %.6e\n", mesh, va, ta, v1, t1, v2, t2, v3, t3);
	}
	fclose(file);
}

int main(void)
{
	//test
	pure_bending_pinned();
	//return
	return EXIT_SUCCESS;
}