#include <vector>
#include "FMMNode.h"
#include "HardSpheres.h"
#include <cmath>
#include <algorithm>
#include "conf.h"

void computeMultipolesFromLeaf(FMMNode* leaf, double mass, double x, double y, double z)
{
	// Dipole
	leaf->dipole[0] = mass * x;
	leaf->dipole[1] = mass * y;
	leaf->dipole[2] = mass * z;

	// Quadrupole (traceless par construction)
	leaf->quadrupoleData[0] = 2 * mass * (x * x - (y * y + z * z) / 2); // Qxx
	leaf->quadrupoleData[1] = 2 * mass * (y * y - (x * x + z * z) / 2); // Qyy
	leaf->quadrupoleData[2] = 2 * mass * (z * z - (x * x + y * y) / 2); // Qzz
	leaf->quadrupoleData[3] = mass * x * y; // Qxy
	leaf->quadrupoleData[4] = mass * x * z; // Qxz
	leaf->quadrupoleData[5] = mass * y * z; // Qyz


	// Octupole (traceless par construction)

	double r2 = x * x + y * y + z * z;

	// Oxxx
	leaf->octupoleData[0] = mass * x * (x * x - (3.0 / 5.0) * r2); //Oxxx
	leaf->octupoleData[1] = mass * y * (y * y - (3.0 / 5.0) * r2); //Oyyy
	leaf->octupoleData[2] = mass * z * (z * z - (3.0 / 5.0) * r2); //Ozzz
	leaf->octupoleData[3] = mass * y * (x * x - (1.0 / 5.0) * r2); //Oxxy
	leaf->octupoleData[4] = mass * z * (x * x - (1.0 / 5.0) * r2); //Oxxz
	leaf->octupoleData[5] = mass * x * (y * y - (1.0 / 5.0) * r2); //Oyyx
	leaf->octupoleData[6] = mass * z * (y * y - (1.0 / 5.0) * r2); //Oyyz
	leaf->octupoleData[7] = mass * x * (z * z - (1.0 / 5.0) * r2); //Ozzx
	leaf->octupoleData[8] = mass * y * (z * z - (1.0 / 5.0) * r2); //Ozzy
	leaf->octupoleData[9] = mass * x * y * z; //Oxyz
}



void propagateMultipolesToParent(FMMNode* child)
{
	FMMNode* parent = child->parent;

	parent->mass += child->mass;
	parent->comX += child->mass * child->comX;
	parent->comY += child->mass * child->comY;
	parent->comZ += child->mass * child->comZ;
	
}

void computeCenterofMass(FMMNode* parent)
{
	
	parent->comX /= parent->mass;
	parent->comY /= parent->mass;
	parent->comZ /= parent->mass;

}

void finalizeMultipolesAtNode(FMMNode* node)
{
	double Mp = node->mass;
	double Xp = node->comX;
	double Yp = node->comY;
	double Zp = node->comZ;

	double* dipole_p = node->dipole;
	double* quadrupole_p = node->quadrupoleData;
	double* octupole_p = node->octupoleData;

	for (auto child: node->effective_children)
	{
		double Mc = child->mass;
		double Xc = child->comX;
		double Yc = child->comY;
		double Zc = child->comZ;

		double dx = Xc - Xp;
		double dy = Yc - Yp;
		double dz = Zc - Zp;

		double* dipole_c = child->dipole;
		double* quadrupole_c = child->quadrupoleData;
		double* octupole_c = child->octupoleData;

		// Translation des moments du fils vers le père
		dipole_p[0] += dipole_c[0] + Mc * dx;
		dipole_p[1] += dipole_c[1] + Mc * dy;
		dipole_p[2] += dipole_c[2] + Mc * dz;

		quadrupole_p[0] += quadrupole_c[0] + 2 * (dx * dipole_c[0] + dy * dipole_c[1] + dz * dipole_c[2]) + Mc * (3 * dx * dx - (dy * dy + dz * dz));
		quadrupole_p[1] += quadrupole_c[1] + 2 * (dx * dipole_c[0] + dy * dipole_c[1] + dz * dipole_c[2]) + Mc * (3 * dy * dy - (dx * dx + dz * dz));
		quadrupole_p[2] += quadrupole_c[2] + 2 * (dx * dipole_c[0] + dy * dipole_c[1] + dz * dipole_c[2]) + Mc * (3 * dz * dz - (dx * dx + dy * dy));
		quadrupole_p[3] += quadrupole_c[3] + (dx * dipole_c[1] + dy * dipole_c[0]) + Mc * (3 * dx * dy);
		quadrupole_p[4] += quadrupole_c[4] + (dx * dipole_c[2] + dz * dipole_c[0]) + Mc * (3 * dx * dz);
		quadrupole_p[5] += quadrupole_c[5] + (dy * dipole_c[2] + dz * dipole_c[1]) + Mc * (3 * dy * dz);

		// octupoleData order: xxx, yyy, zzz, xxy, xxz, yyx, yyz, zzx, zzy, xyz
		octupole_p[0] += octupole_c[0]             // Oxxx
			+ dx * quadrupole_c[0]                  // Qxx
			+ dx * dx * dipole_c[0]                    // p_x
			+ Mc * dx * dx * dx;

		octupole_p[1] += octupole_c[1]             // Oyyy
			+ dy * quadrupole_c[1]                  // Qyy
			+ dy * dy * dipole_c[1]                    // p_y
			+ Mc * dy * dy * dy;

		octupole_p[2] += octupole_c[2]             // Ozzz
			+ dz * quadrupole_c[2]                  // Qzz
			+ dz * dz * dipole_c[2]                    // p_z
			+ Mc * dz * dz * dz;

		octupole_p[3] += octupole_c[3]             // Oxxy
			+ dx * quadrupole_c[3] + dx * quadrupole_c[0] // r_i Q_jk
			+ dx * dx * dipole_c[1] + dx * dy * dipole_c[0]   // r_i r_j p_k
			+ Mc * dx * dx * dy;

		octupole_p[4] += octupole_c[4]             // Oxxz
			+ dx * quadrupole_c[4] + dx * quadrupole_c[0]
			+ dx * dx * dipole_c[2] + dx * dz * dipole_c[0]
			+ Mc * dx * dx * dz;

		octupole_p[5] += octupole_c[5]             // Oyyx
			+ dy * quadrupole_c[3] + dy * quadrupole_c[1]
			+ dy * dy * dipole_c[0] + dy * dx * dipole_c[1]
			+ Mc * dy * dy * dx;

		octupole_p[6] += octupole_c[6]             // Oyyz
			+ dy * quadrupole_c[5] + dy * quadrupole_c[1]
			+ dy * dy * dipole_c[2] + dy * dz * dipole_c[1]
			+ Mc * dy * dy * dz;

		octupole_p[7] += octupole_c[7]             // Ozzx
			+ dz * quadrupole_c[4] + dz * quadrupole_c[2]
			+ dz * dz * dipole_c[0] + dz * dx * dipole_c[2]
			+ Mc * dz * dz * dx;

		octupole_p[8] += octupole_c[8]             // Ozzy
			+ dz * quadrupole_c[5] + dz * quadrupole_c[2]
			+ dz * dz * dipole_c[1] + dz * dy * dipole_c[2]
			+ Mc * dz * dz * dy;

		octupole_p[9] += octupole_c[9]             // Oxyz
			+ dx * quadrupole_c[5] + dy * quadrupole_c[4] + dz * quadrupole_c[3]
			+ dx * dy * dipole_c[2] + dx * dz * dipole_c[1] + dy * dz * dipole_c[0]
			+ Mc * dx * dy * dz;

	}
}

// Fonction globale pour calculer et remonter les moments multipolaires
void computeMultipolesFromLeaves(std::vector<std::vector<FMMNode*>>& levels, const std::vector<FMMNode*>& leaves, const HardSpheres& ps)
{	
	MySolver Mysolver;

    for (auto& leaf : leaves)
    {
		int idx = leaf->particleIndices[0];
		double mass = ps.mass[idx];
		double x = ps.positionX[idx] - leaf->centerX;
		double y = ps.positionY[idx] - leaf->centerY;
		double z = ps.positionZ[idx] - leaf->centerZ;

		leaf->mass = mass;

		leaf->comX = ps.positionX[idx];
		leaf->comY = ps.positionY[idx];
		leaf->comZ = ps.positionZ[idx];

		computeMultipolesFromLeaf(leaf, mass, x, y, z);
		propagateMultipolesToParent(leaf);
    }
	
	int n_levels = levels.size();

	for (int i = n_levels - 2; i >= 1; --i) // On part du bas vers le haut et les feuilles sont déjà faites
	{
		for (auto& node : levels[i])
		{
			computeCenterofMass(node);
			finalizeMultipolesAtNode(node);
			propagateMultipolesToParent(node);
		}
	}
	//Enfin on traite la racine
	FMMNode* root = levels[0][0];
	computeCenterofMass(root);
	finalizeMultipolesAtNode(root);
}
