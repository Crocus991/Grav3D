#include "GPU_FMMTree.cuh"
#include <thrust/sequence.h>
#include <thrust/sort.h>
#include <cmath>
#include <algorithm>
#include "GPU_FMMNode.cuh"
/*
//---------------------------------------------------------
// Helper Morton code functions
//---------------------------------------------------------
__device__ __host__ inline uint32_t expandBits(uint32_t x) {
    x = (x | (x << 16)) & 0x030000FF;
    x = (x | (x << 8)) & 0x0300F00F;
    x = (x | (x << 4)) & 0x030C30C3;
    x = (x | (x << 2)) & 0x09249249;
    return x;
}

__device__ __host__ inline uint32_t morton3D(float x, float y, float z, float sceneSize) {
    x = fminf(fmaxf(x / sceneSize, 0.0f), 1.0f) * 1023.0f;
    y = fminf(fmaxf(y / sceneSize, 0.0f), 1.0f) * 1023.0f;
    z = fminf(fmaxf(z / sceneSize, 0.0f), 1.0f) * 1023.0f;

    uint32_t xx = expandBits((uint32_t)x);
    uint32_t yy = expandBits((uint32_t)y);
    uint32_t zz = expandBits((uint32_t)z);
    return (xx << 2) | (yy << 1) | zz;
}

//---------------------------------------------------------
// Constructor
//---------------------------------------------------------
GPU_FMMTree::GPU_FMMTree(int N)
    : posX(N), posY(N), posZ(N), mortonCodes(N), particleIndices(N), nodes(N) {
}

//---------------------------------------------------------
// Kernel : compute Morton codes
//---------------------------------------------------------
/*
__global__ void GPU_FMMTree::computeMortonCodesKernel(const float* posX, const float* posY, const float* posZ,
    uint32_t* mortonCodes, int N, float sceneSize) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx >= N) return;
    mortonCodes[idx] = morton3D(posX[idx], posY[idx], posZ[idx], sceneSize);
}

//---------------------------------------------------------
// Compute Morton codes
//---------------------------------------------------------
void GPU_FMMTree::computeMortonCodes() {
    int N = posX.size();
    int blockSize = 256;
    int numBlocks = (N + blockSize - 1) / blockSize;
    computeMortonCodesKernel << <numBlocks, blockSize >> > (
        thrust::raw_pointer_cast(posX.data()),
        thrust::raw_pointer_cast(posY.data()),
        thrust::raw_pointer_cast(posZ.data()),
        thrust::raw_pointer_cast(mortonCodes.data()),
        N, sceneSize
        );
    cudaDeviceSynchronize();
}

//---------------------------------------------------------
// Initialize particle indices
//---------------------------------------------------------
void GPU_FMMTree::initParticleIndices() {
    thrust::sequence(particleIndices.begin(), particleIndices.end());
}

//---------------------------------------------------------
// Sort particles by Morton code
//---------------------------------------------------------
void GPU_FMMTree::sortParticlesByMorton() {
    thrust::sort_by_key(mortonCodes.begin(), mortonCodes.end(), particleIndices.begin());
}

//---------------------------------------------------------
// Stub kernel : build octree (à compléter)
//---------------------------------------------------------

__global__ void GPU_FMMTree::buildOctreeKernel(const int* particleIndices,
    const uint32_t* mortonCodes,
    GPUFMMNode* nodes,
    int N,
    int maxParticlesPerLeaf) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx >= N) return;
    // Ici tu peux créer ton arbre implicite en parallèle
    // Chaque thread peut traiter une particule ou un noeud
}

//---------------------------------------------------------
// Wrapper : build octree
//---------------------------------------------------------
void GPU_FMMTree::buildOctree() {
    int N = particleIndices.size();
    int blockSize = 256;
    int numBlocks = (N + blockSize - 1) / blockSize;
    buildOctreeKernel << <numBlocks, blockSize >> > (
        thrust::raw_pointer_cast(particleIndices.data()),
        thrust::raw_pointer_cast(mortonCodes.data()),
        thrust::raw_pointer_cast(nodes.data()),
        N, maxParticlesPerLeaf
        );
    cudaDeviceSynchronize();
}
*/