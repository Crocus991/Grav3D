#include <iostream>
#include <vector>
#include <unordered_map>
#include "HardSpheres.h"
#include <string>

using namespace std;



void HardSpheres::addSphere(double x, double y, double z, double r, double m, double T, double E, const std::string& name) {
	positionX.push_back(x);
	positionY.push_back(y); // Default Y position
	positionZ.push_back(z); // Default Z position
	velocityX.push_back(0); // Default X velocity
	velocityY.push_back(0); // Default Y velocity
	velocityZ.push_back(0); // Default Z velocity
	ids.push_back(nameToIndex.size()); // Assign a new ID based on current size
	radius.push_back(r);
	mass.push_back(m);
	temperature.push_back(T);
	energy.push_back(E);
}

void HardSpheres::deleteSphere(const std::string& name)
{
	// Logic to delete a sphere by name would go here
	std::cout << "Deleting sphere with name: " << name << std::endl;
	for (int i = 0; i < this->name.size(); ++i) {
		if (this->name[i] == name)
		{

			string lastName = this->name.back();
			swap(this->ids[i], this->ids.back());
			swap(this->name[i], this->name.back());
			swap(this->positionX[i], this->positionX.back());
			swap(this->positionY[i], this->positionY.back());
			swap(this->positionZ[i], this->positionZ.back());
			swap(this->velocityX[i], this->velocityX.back());
			swap(this->velocityY[i], this->velocityY.back());
			swap(this->velocityZ[i], this->velocityZ.back());
			swap(this->radius[i], this->radius.back());
			swap(this->mass[i], this->mass.back());
			swap(this->temperature[i], this->temperature.back());
			swap(this->energy[i], this->energy.back());

			this->name.pop_back();
			this->positionX.pop_back();
			this->positionY.pop_back();
			this->positionZ.pop_back();
			this->velocityX.pop_back();
			this->velocityY.pop_back();
			this->velocityZ.pop_back();
			this->radius.pop_back();
			this->mass.pop_back();
			this->temperature.pop_back();
			this->energy.pop_back();
			this->ids.pop_back();

			// Update the index of the last sphere in the hash table
			this->nameToIndex[lastName] = i;

			this->nameToIndex.erase(name);
			return;
		}
	}
}



