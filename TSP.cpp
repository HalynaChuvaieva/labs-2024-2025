#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>

struct Individual {
    int* path;
    double fitness;
};

void copyPath(int* dest, int* src, int N) {
    for (int i = 0; i < N; ++i)
        dest[i] = src[i];
}

double calculateDistance(int* path, double** dist, int N) {
    double total = 0;
    for (int i = 0; i < N - 1; ++i)
        total += dist[path[i]][path[i + 1]];
    total += dist[path[N - 1]][path[0]];
    return total;
}

void evaluateFitness(Individual& ind, double** dist, int N) {
    ind.fitness = 1.0 / calculateDistance(ind.path, dist, N);
}

void generateRandomPath(int* path, int N) {
    for (int i = 0; i < N; ++i) path[i] = i;
    for (int i = 0; i < N; ++i) {
        int j = rand() % N;
        int temp = path[i];
        path[i] = path[j];
        path[j] = temp;
    }
}

void initializePopulation(Individual* population, int POP_SIZE, int N, double** dist) {
    for (int i = 0; i < POP_SIZE; ++i) {
        population[i].path = new int[N];
        generateRandomPath(population[i].path, N);
        evaluateFitness(population[i], dist, N);
    }
}

void tournamentSelection(Individual* population, int POP_SIZE, int N, Individual& parent) {
    int i = rand() % POP_SIZE;
    int j = rand() % POP_SIZE;
    parent.path = new int[N];
    if (population[i].fitness > population[j].fitness)
        copyPath(parent.path, population[i].path, N);
    else
        copyPath(parent.path, population[j].path, N);
}

void pmxCrossover(int* p1, int* p2, int* child, int N) {
    int start = rand() % N;
    int end = rand() % N;
    if (start > end) { int tmp = start; start = end; end = tmp; }

    for (int i = 0; i < N; ++i) child[i] = -1;
    for (int i = start; i <= end; ++i) child[i] = p1[i];

    for (int i = start; i <= end; ++i) {
        int val = p2[i];
        bool found = false;
        for (int j = start; j <= end; ++j)
            if (child[j] == val) {
                found = true;
                break;
            }
        if (!found) {
            int pos = i;
            while (child[pos] != -1) {
                int val2 = p2[pos];
                for (int k = 0; k < N; ++k)
                    if (p1[k] == val2) {
                        pos = k;
                        break;
                    }
            }
            child[pos] = val;
        }
    }

    for (int i = 0; i < N; ++i)
        if (child[i] == -1) child[i] = p2[i];
}

void mutate(int* path, int N, double MUTATION_RATE) {
    if (((double)rand() / RAND_MAX) < MUTATION_RATE) {
        int i = rand() % N;
        int j = rand() % N;
        int temp = path[i];
        path[i] = path[j];
        path[j] = temp;
    }
}

void evolve(Individual* population, int POP_SIZE, int N, double** dist, double MUTATION_RATE) {
    Individual* newPopulation = new Individual[POP_SIZE];
    for (int i = 0; i < POP_SIZE; ++i) {
        Individual p1, p2;
        tournamentSelection(population, POP_SIZE, N, p1);
        tournamentSelection(population, POP_SIZE, N, p2);

        newPopulation[i].path = new int[N];
        pmxCrossover(p1.path, p2.path, newPopulation[i].path, N);
        mutate(newPopulation[i].path, N, MUTATION_RATE);
        evaluateFitness(newPopulation[i], dist, N);

        delete[] p1.path;
        delete[] p2.path;
    }

    for (int i = 0; i < POP_SIZE; ++i) {
        delete[] population[i].path;
        population[i].path = new int[N];
        copyPath(population[i].path, newPopulation[i].path, N);
        population[i].fitness = newPopulation[i].fitness;
        delete[] newPopulation[i].path;
    }

    delete[] newPopulation;
}

void printPath(int* path, int N) {
    for (int i = 0; i < N; ++i)
        std::cout << path[i] << " ";
    std::cout << path[0] << std::endl;
}

int main() {
    srand((unsigned int)time(0));

    const int N = 5;
    int POP_SIZE = 100;
    int GENERATIONS = 500;
    double MUTATION_RATE = 0.05;

    double** dist = new double* [N];
    for (int i = 0; i < N; ++i)
        dist[i] = new double[N];

    double raw[N][N] = {
        {0, 2, 9, 10, 7},
        {1, 0, 6, 4, 3},
        {15, 7, 0, 8, 3},
        {6, 3, 12, 0, 11},
        {9, 5, 6, 13, 0}
    };
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            dist[i][j] = raw[i][j];

    Individual* population = new Individual[POP_SIZE];
    initializePopulation(population, POP_SIZE, N, dist);

    for (int gen = 0; gen < GENERATIONS; ++gen)
        evolve(population, POP_SIZE, N, dist, MUTATION_RATE);

    int best = 0;
    for (int i = 1; i < POP_SIZE; ++i)
        if (population[i].fitness > population[best].fitness)
            best = i;

    std::cout << "Найкращий маршрут: ";
    printPath(population[best].path, N);
    std::cout << "Відстань: " << 1.0 / population[best].fitness << std::endl;

    for (int i = 0; i < N; ++i)
        delete[] dist[i];
    delete[] dist;

    for (int i = 0; i < POP_SIZE; ++i)
        delete[] population[i].path;
    delete[] population;

    return 0;
}
