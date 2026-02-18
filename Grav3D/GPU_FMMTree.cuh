#pragma once
#include <thrust/device_vector.h>
#include <cstdint>
#include <cuda_runtime.h>

class GPUFMMNode;
/*
//---------------------------------------------------------
// GPU_FMMTree class
//---------------------------------------------------------
class GPU_FMMTree {
public:
    // Paramètres
    int maxParticlesPerLeaf = 1;
    float sceneSize = 100.0f;

    // Données sur GPU
    thrust::device_vector<float> posX, posY, posZ;      // positions particules
    thrust::device_vector<uint32_t> mortonCodes;        // Morton codes
    thrust::device_vector<int> particleIndices;         // indices des particules
    thrust::device_vector<GPUFMMNode> nodes;            // tableau linéaire de noeuds

    //-----------------------------------------------------
    // Constructeur
    //-----------------------------------------------------
    GPU_FMMTree(int N);

    //-----------------------------------------------------
    // Méthodes
    //-----------------------------------------------------
    void computeMortonCodes();
    void sortParticlesByMorton();
    void initParticleIndices();
    void buildOctree();

private:
    // Kernels GPU
    static __global__ void computeMortonCodesKernel(const float* posX, const float* posY, const float* posZ,
        uint32_t* mortonCodes, int N, float sceneSize);

    static __global__ void buildOctreeKernel(const int* particleIndices,
        const uint32_t* mortonCodes,
        GPUFMMNode* nodes,
        int N,
        int maxParticlesPerLeaf);
};
*/