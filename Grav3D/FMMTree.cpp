#include "FMMTree.h"
#include "FMMNode.h"
#include "HardSpheres.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include "conf.h"
using namespace std;


void FMMTree::build(const HardSpheres& ps,
    const std::vector<size_t>& indices)
{
    leaves.clear();
    levels.clear();

    MySolver Mysolver;

    int HalfSize = Mysolver.L_simu / 2; // Taille de la simulation (en unités arbitraires)

    root = new FMMNode(0, 0, 0, HalfSize);

    buildNode(root, ps, indices, 0);
}



void FMMTree::buildNode(FMMNode* node,
    const HardSpheres& ps,
    const std::vector<size_t>& indices,
    size_t level)
{
    if (levels.size() <= level)
        levels.resize(level + 1);

    levels[level].push_back(node);
    node->particleIndices = indices;

    node->isLeaf = false;
    // Feuille ?
    if (indices.size() <= maxParticlesPerLeaf) {
        node->isLeaf = true;
        leaves.push_back(node);
        return;
    }

    

    std::vector<size_t> childParticles[8];

    for (auto idx : indices) {
        int oct = 0;
        if (ps.positionX[idx] > node->centerX) oct |= 4;
        if (ps.positionY[idx] > node->centerY) oct |= 2;
        if (ps.positionZ[idx] > node->centerZ) oct |= 1;
        childParticles[oct].push_back(idx);
    }

    double childHalf = node->halfSize / 2.0;

    for (int i = 0; i < 8; ++i) {
        if (childParticles[i].empty()) continue;

        double ox = (i & 4 ? +childHalf : -childHalf);
        double oy = (i & 2 ? +childHalf : -childHalf);
        double oz = (i & 1 ? +childHalf : -childHalf);

        node->children[i] = new FMMNode(
            node->centerX + ox,
            node->centerY + oy,
            node->centerZ + oz,
            childHalf
        );

        node->children[i]->parent = node;
        node->effective_children.push_back(node->children[i]);
        buildNode(node->children[i], ps, childParticles[i], level + 1);
    }
}


void FMMTree::buildNode_mod(FMMNode* node,
    const HardSpheres& ps,
    const std::vector<size_t>& indices,
    size_t level)
{
    if (levels.size() <= level)
        levels.resize(level + 1);

    levels[level].push_back(node);
    node->particleIndices = indices;

    // Feuille ?
    if (indices.size() <= maxParticlesPerLeaf) {
        node->isLeaf = true;
        leaves.push_back(node);
        return;
    }

    node->isLeaf = false;

    std::vector<size_t> childParticles[8];
    std::vector<size_t> octants, liste_idx;   

    // Partition des particules + construction du mask
    for (size_t idx : indices) {
        int oct = 0;
        if (ps.positionX[idx] > node->centerX) oct |= 4;
        if (ps.positionY[idx] > node->centerY) oct |= 2;
        if (ps.positionZ[idx] > node->centerZ) oct |= 1;

        childParticles[oct].push_back(idx);
		octants.push_back(oct);
		liste_idx.push_back(idx);
    }

    double childHalf = node->halfSize / 2.0;

    // Itération uniquement sur les octants actifs
    for (int i = 0; i < liste_idx.size(); i++)
    {
		int oct = octants[i];

        double ox = (oct & 4) ? +childHalf : -childHalf;
        double oy = (oct & 2) ? +childHalf : -childHalf;
        double oz = (oct & 1) ? +childHalf : -childHalf;

        FMMNode* child = new FMMNode(
            node->centerX + ox,
            node->centerY + oy,
            node->centerZ + oz,
            childHalf
        );

        child->parent = node;
        node->children[oct] = child;
        node->effective_children.push_back(child);

        buildNode(child, ps, childParticles[oct], level + 1);
    }
}

