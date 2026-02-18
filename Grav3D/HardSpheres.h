#pragma once
#ifndef HARSPHERES_H
#define HARSPHERES_H
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <iostream>
using namespace std;

class HardSpheres {
public:
	HardSpheres() {
		std::cout << "HardSpheres constructor called." << std::endl;
	}
	HardSpheres(int N) {
		std::cout << "HardSpheres constructor called." << std::endl;
		resize(N);
	}
	~HardSpheres() {
		std::cout << "HardSpheres destructor called." << std::endl;
	}

	void resize(int N) {
		positionX.resize(N);
		positionY.resize(N);
		positionZ.resize(N);
		velocityX.resize(N);
		velocityY.resize(N);
		velocityZ.resize(N);
		radius.resize(N);
		mass.resize(N);
		temperature.resize(N);
		energy.resize(N);
		name.resize(N);
	}
	void addSphere(double x, double y, double z, double r, double m, double T, double E, const std::string& name);
	void deleteSphere(const std::string& name);

public:
	//Attributes
	std::vector<string> name;

	std::vector<double> positionX;
	std::vector<double> positionY;
	std::vector<double> positionZ;

	std::vector<double> velocityX;
	std::vector<double> velocityY;
	std::vector<double> velocityZ;

	std::vector<double> radius;
	std::vector<double> mass;
	std::vector<double> temperature;
	std::vector<double> energy;
	// Table de hachage : name -> index
	std::unordered_map<std::string, size_t> nameToIndex;

	std::vector<int> ids;
};
#endif