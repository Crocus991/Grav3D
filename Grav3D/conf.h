#pragma once
struct MySolver
{

	//Display parameters
	int Lx = 800;
	int Ly = 600;

	// Numerical parameters
	bool pause = false;
	int L_simu = 1000; // Taille de la simulation (en unités arbitraires)

	//Physics
	bool Collision = false;
	bool Gravity = true;
	bool Rays = false;




	// Multipole moments to compute
	bool FMM = true; // true pour utiliser FMM, false pour N^2

	bool dipole = true;
	bool quadrupole = true;
	bool octupole = false;
	bool hexadecapole = false;

};