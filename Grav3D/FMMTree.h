#pragma once
#include <vector>
#include <iostream>


class FMMNode; // déclaration anticipée

class HardSpheres; // déclaration anticipée

class FMMTree {
public:
    FMMNode* root = nullptr;

    std::vector<FMMNode*> leaves;
    std::vector<std::vector<FMMNode*>> levels;

    size_t maxParticlesPerLeaf = 1;

    void build(const HardSpheres& ps,
        const std::vector<size_t>& indices);

private:
    void buildNode(FMMNode* node,
        const HardSpheres& ps,
        const std::vector<size_t>& indices,
        size_t level);

    void buildNode_mod(FMMNode* node,
        const HardSpheres& ps,
        const std::vector<size_t>& indices,
        size_t level);
};