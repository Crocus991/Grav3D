
#include "cuda_runtime.h"
#include "device_launch_parameters.h"
#include <stdio.h>
#include <iostream>
#include <glfw3.h>
#include "C:\Users\mobab\OneDrive\Bureau\Projects\Libraries\glfw-3.4.bin.WIN64\include\GLFW/glfw3.h"

#include <cstdio>
/*
__global__
void kernel() {
    printf("Hello World\n");
}

int main() {
    kernel << <1, 1 >> > ();
    cudaDeviceSynchronize();

    return 0;
}
*/

int main()
{
    // Initialisation de GLFW
    if (!glfwInit())
    {
        std::cerr << "Impossible d'initialiser GLFW\n";
        return -1;
    }

    // Création de la fenêtre 800x600
    GLFWwindow* window = glfwCreateWindow(800, 600, "Fenêtre OpenGL Simple", NULL, NULL);
    if (!window)
    {
        std::cerr << "Impossible de créer la fenêtre\n";
        glfwTerminate();
        return -1;
    }

    // Rendre le contexte OpenGL courant
    glfwMakeContextCurrent(window);

    // Boucle principale
    while (!glfwWindowShouldClose(window))
    {
        // Effacer l'écran avec une couleur
        glClearColor(0.2f, 0.3f, 0.8f, 1.0f); // bleu
        glClear(GL_COLOR_BUFFER_BIT);

        // Afficher le rendu
        glfwSwapBuffers(window);

        // Traiter les événements (clavier, souris, fermeture...)
        glfwPollEvents();
    }

    // Nettoyage
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}



