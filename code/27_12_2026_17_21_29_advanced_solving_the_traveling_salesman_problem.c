#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define POPULATION_SIZE 100
#define GENERATIONS 1000
#define CITY_COUNT 10
#define INITIAL_TEMPERATURE 1.0
#define COOLING_RATE 0.99
#define ACCEPTANCE_PROBABILITY 0.5

// City structure to hold coordinates and distance from origin
typedef struct {
    double x;
    double y;
} city_t;

// Path structure to hold cities in order
typedef struct {
    int size;
    city_t *cities;
} path_t;

// Initialize a random city with given coordinates
city_t* init_city(double x, double y) {
    city_t* city = (city_t*)malloc(sizeof(city_t));
    city->x = x;
    city->y = y;
    return city;
}

// Calculate the Euclidean distance between two cities
double euclidean_distance(city_t* a, city_t* b) {
    return sqrt(pow(b->x - a->x, 2) + pow(b->y - a->y, 2));
}

// Initialize population with random paths
path_t** init_population() {
    path_t** population = (path_t**)malloc(POPULATION_SIZE * sizeof(path_t*));
    for(int i = 0; i < POPULATION_SIZE; i++) {
        int size = CITY_COUNT;
        city_t* cities = (city_t*)malloc(size * sizeof(city_t));
        for(int j = 0; j < size; j++) {
            cities[j] = *init_city(rand() % 100, rand() % 100);
        }
        path_t* path = (path_t*)malloc(sizeof(path_t));
        path->size = size;
        path->cities = cities;
        population[i] = path;
    }
    return population;
}

// Calculate the total distance of a path
double calculate_distance(path_t* path) {
    double distance = 0.0;
    for(int i = 0; i < path->size - 1; i++) {
        distance += euclidean_distance(&path->cities[i], &path->cities[i + 1]);
    }
    distance += euclidean_distance(&path->cities[path->size - 1], &path->cities[0]);
    return distance;
}

// Calculate the fitness of a path
double calculate_fitness(path_t* path) {
    return 1.0 / calculate_distance(path);
}

// Simulated annealing algorithm to find the shortest path
void simulated_annealing(path_t** population, double temperature, int generation) {
    for(int i = 0; i < POPULATION_SIZE; i++) {
        // Randomly select two cities in the path
        int city1_index = rand() % population[i]->size;
        int city2_index = rand() % population[i]->size;
        while(city1_index == city2_index) {
            city2_index = rand() % population[i]->size;
        }
        
        // Swap the two cities in the path
        city_t* temp_city = population[i]->cities[city1_index];
        population[i]->cities[city1_index] = population[i]->cities[city2_index];
        population[i]->cities[city2_index] = temp_city;

        // Calculate the new distance and fitness
        double new_distance = calculate_distance(population[i]);
        double new_fitness = calculate_fitness(population[i]);

        // Accept or reject the new path based on temperature and generation
        if(rand() % 100 < (int)(temperature * pow(COOLING_RATE, generation))) {
            if(new_fitness > population[i]->fitness) {
                population[i]->fitness = new_fitness;
            }
        } else {
            // Revert the swap to maintain the same path
            temp_city = population[i]->cities[city1_index];
            population[i]->cities[city1_index] = population[i]->cities[city2_index];
            population[i]->cities[city2_index] = temp_city;
        }
    }

    temperature *= COOLING_RATE;
}

int main() {
    srand(time(NULL));

    // Initialize the population with random paths
    path_t** population = init_population();

    // Initialize the best path and its fitness
    double best_fitness = 0.0;
    int best_path_index = -1;

    for(int i = 0; i < GENERATIONS; i++) {
        // Calculate the total distance of each path
        for(int j = 0; j < POPULATION_SIZE; j++) {
            population[j]->fitness = calculate_fitness(population[j]);
            if(population[j]->fitness > best_fitness) {
                best_fitness = population[j]->fitness;
                best_path_index = j;
            }
        }

        // Simulated annealing algorithm to find the shortest path
        simulated_annealing(population, INITIAL_TEMPERATURE, i);

        printf("Generation %d: Best fitness is %.2f\n", i + 1, best_fitness);
    }

    printf("Best path found: ");
    for(int j = 0; j < population[best_path_index]->size; j++) {
        printf("(%lf, %lf) ", population[best_path_index]->cities[j].x, population[best_path_index]->cities[j].y);
    }
    printf("\n");

    return 0;
}