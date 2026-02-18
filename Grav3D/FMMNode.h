#pragma once
#include <vector>   // pour std::vector

class HardSpheres; // déclaration anticipée


class FMMNode {
public:
    // --------------------
    // Centre du cube et taille
    double centerX, centerY, centerZ;
    double halfSize;

    // Indices des particules contenues (pour les feuilles)
    std::vector<size_t> particleIndices;

    // Enfants (0..7) -> nullptr si pas d'enfant
    FMMNode* children[8] = { nullptr };
    FMMNode* parent = nullptr;
	std::vector<FMMNode*> effective_children; // pour stocker les enfants effectifs (non vides)
    // Masse totale et centre de masse
    double mass = 0.0;
    double comX = 0.0, comY = 0.0, comZ = 0.0;

    // Moments multipolaires
    double dipole[3] = { 0.0 };

    // Quadrupole traceless
    double quadrupoleData[6] = { 0.0 };      // stockage réel
	//Dans l'odre ça donne : Qxx, Qxy, Qxz, Qyy, Qyz, Qzz
    double* quadrupole[3][3] = { {nullptr} }; // pointeurs symétriques

    // Octupole traceless
    double octupoleData[10] = { 0.0 };          // stockage réel
    double* octupole[3][3][3] = { {{{nullptr}}} }; // pointeurs symétriques

    // Hexadecapole (non traceless)
    double hexadecapole[3][3][3][3] = { 0.0 };

    bool isLeaf = false;

    // --------------------
    // Constructeur
    FMMNode(double cx, double cy, double cz, double hSize)
        : centerX(cx), centerY(cy), centerZ(cz), halfSize(hSize)
    {
        initQuadrupolePointers();
        initOctupolePointers();
    }

    // --------------------
    ~FMMNode() {
        for (int i = 0; i < 8; ++i)
            if (children[i]) delete children[i];
    }

private:
    // --------------------
    // Initialisation des pointeurs pour le quadrupole traceless
    void initQuadrupolePointers() {
        // Composantes indépendantes
        quadrupole[0][0] = &quadrupoleData[0]; // Qxx
        quadrupole[1][1] = &quadrupoleData[1]; // Qyy
        quadrupole[2][2] = &quadrupoleData[2]; // Qzz

        quadrupole[0][1] = &quadrupoleData[3]; // Qxy
        quadrupole[1][0] = quadrupole[0][1];   // symétrique

        quadrupole[0][2] = &quadrupoleData[4]; // Qxz
        quadrupole[2][0] = quadrupole[0][2];

        quadrupole[1][2] = &quadrupoleData[5]; // Qyz
        quadrupole[2][1] = quadrupole[1][2];
    }

    // --------------------
    // Initialisation des pointeurs pour l’octupole traceless
    void initOctupolePointers() {
        // 10 composantes indépendantes
        octupole[0][0][0] = &octupoleData[0]; // Oxxx
        octupole[1][1][1] = &octupoleData[1]; // Oyyy
        octupole[2][2][2] = &octupoleData[2]; // Ozzz

        octupole[0][0][1] = &octupoleData[3]; // Oxxy
        octupole[0][1][0] = octupole[0][0][1];
        octupole[1][0][0] = octupole[0][0][1];

        octupole[0][0][2] = &octupoleData[4]; // Oxxz
        octupole[0][2][0] = octupole[0][0][2];
        octupole[2][0][0] = octupole[0][0][2];

        octupole[1][1][0] = &octupoleData[5]; // Oyyx
        octupole[1][0][1] = octupole[1][1][0];
        octupole[0][1][1] = octupole[1][1][0];

        octupole[1][1][2] = &octupoleData[6]; // Oyyz
        octupole[1][2][1] = octupole[1][1][2];
        octupole[2][1][1] = octupole[1][1][2];

        octupole[2][2][0] = &octupoleData[7]; // Ozzx
        octupole[2][0][2] = octupole[2][2][0];
        octupole[0][2][2] = octupole[2][2][0];

        octupole[2][2][1] = &octupoleData[8]; // Ozzy
        octupole[2][1][2] = octupole[2][2][1];
        octupole[1][2][2] = octupole[2][2][1];

        octupole[0][1][2] = &octupoleData[9]; // Oxyz
        octupole[0][2][1] = octupole[0][1][2];
        octupole[1][0][2] = octupole[0][1][2];
        octupole[1][2][0] = octupole[0][1][2];
        octupole[2][0][1] = octupole[0][1][2];
        octupole[2][1][0] = octupole[0][1][2];
    }
};