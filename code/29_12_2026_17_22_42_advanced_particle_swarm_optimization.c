#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of dimensions for the function
#define DIMENSIONS 2

// Define the maximum number of particles in the swarm
#define PARTICLE_COUNT 50

// Define the maximum velocity of a particle
#define MAX_VELOCITY 1.0

// Define the cognitive parameter
#define COGNITIVE_PARAM 2.0

// Define the social parameter
#define SOCIAL_PARAM 3.0

// Structure to represent a particle in the swarm
typedef struct {
    double *position;
    double *velocity;
} Particle;

// Function to calculate the fitness of a particle
double fitness(Particle p, double *minima) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(p.position[i] - minima[i], 2);
    }
    return exp(-sum);
}

// Function to update the velocity and position of a particle
void update(Particle *p, double *best_position) {
    for (int i = 0; i < DIMENSIONS; i++) {
        p->velocity[i] += COGNITIVE_PARAM * (p->position[i] - best_position[i]);
        p->velocity[i] += SOCIAL_PARAM * (rand() / (double) RAND_MAX * (best_position[i] - p->position[i]));
        if (abs(p->velocity[i]) > MAX_VELOCITY) {
            p->velocity[i] = p->velocity[i] > 0 ? MAX_VELOCITY : -MAX_VELOCITY;
        }
        p->position[i] += p->velocity[i];
    }
}

// Function to find the global best position
void find_best(Particle *particles, Particle *best_particle) {
    double max_fitness = 0.0;
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        if (fitness(particles[i], particles[i].position) > max_fitness) {
            max_fitness = fitness(particles[i], particles[i].position);
            *best_particle = particles[i];
        }
    }
}

// Main function to run the particle swarm optimization
int main() {
    // Initialize the particles and their velocities
    Particle particles[PARTICLE_COUNT];
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        particles[i].position = (double *)malloc(DIMENSIONS * sizeof(double));
        particles[i].velocity = (double *)malloc(DIMENSIONS * sizeof(double));
        for (int j = 0; j < DIMENSIONS; j++) {
            particles[i].position[j] = rand() / (double) RAND_MAX;
            particles[i].velocity[j] = 0.0;
        }
    }

    // Initialize the best particle
    Particle best_particle;

    // Run the optimization for a specified number of generations
    int generations = 100;
    for (int i = 0; i < generations; i++) {
        // Find the global best position
        find_best(particles, &best_particle);

        // Update the velocity and position of each particle
        for (int j = 0; j < PARTICLE_COUNT; j++) {
            update(&particles[j], best_particle.position);
        }
    }

    // Print the final best position
    printf("Best position: ");
    for (int i = 0; i < DIMENSIONS; i++) {
        printf("%f ", best_particle.position[i]);
    }
    printf("\n");

    return 0;
}