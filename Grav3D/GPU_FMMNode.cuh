#pragma once
#include <thrust/device_vector.h>
#include <cstdint>
#include <cuda_runtime.h>

//---------------------------------------------------------
// Node structure GPU-friendly
//---------------------------------------------------------
class GPUFMMNode {
    float centerX, centerY, centerZ; // centre du noeud
    float halfSize;                  // demi-taille du cube
    int childStart;                  // indice du premier enfant (-1 si pas d’enfant)
    int numParticles;                // nombre de particules dans le noeud
};