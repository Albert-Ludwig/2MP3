#include "utility.h"
#include <stdio.h>
#include <float.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

// add any head file if needed
double random_double(double min, double max) // given function, do not change
{
    return min + (max - min) * ((double)rand() / RAND_MAX);
}

double pso(ObjectiveFunction objective_function, int NUM_VARIABLES, Bound *bounds, int NUM_PARTICLES, int MAX_ITERATIONS, double *best_position)
{
    // Dynamic memory allocation
    double **position = (double **)malloc(NUM_PARTICLES * sizeof(double *));
    double **velocity = (double **)malloc(NUM_PARTICLES * sizeof(double *));
    double **personal_best_position = (double **)malloc(NUM_PARTICLES * sizeof(double *));
    for (int i = 0; i < NUM_PARTICLES; i++)
    {
        position[i] = (double *)malloc(NUM_VARIABLES * sizeof(double));
        velocity[i] = (double *)malloc(NUM_VARIABLES * sizeof(double));
        personal_best_position[i] = (double *)malloc(NUM_VARIABLES * sizeof(double));
    }

    double *personal_best_score = (double *)malloc(NUM_PARTICLES * sizeof(double));
    double *global_best_position = (double *)malloc(NUM_VARIABLES * sizeof(double));

    // Constants for the PSO algorithm
    double coefficient_of_inertia = 0.5;
    double coefficient_of_cognitive = 1.5;
    double coefficient_of_social = 1.5;
    double global_best_score = DBL_MAX;

    // Initialization
    for (int i = 0; i < NUM_PARTICLES; i++)
    {
        for (int j = 0; j < NUM_VARIABLES; j++)
        {
            position[i][j] = random_double(bounds[j].lowerBound, bounds[j].upperBound);
            velocity[i][j] = random_double(-1, 1);
            personal_best_position[i][j] = position[i][j];
        }
        personal_best_score[i] = objective_function(NUM_VARIABLES, position[i]);
        if (personal_best_score[i] < global_best_score)
        {
            global_best_score = personal_best_score[i];
            for (int k = 0; k < NUM_VARIABLES; k++)
            {
                global_best_position[k] = personal_best_position[i][k];
            }
        }
    }

    // Main loop
    for (int iter = 0; iter < MAX_ITERATIONS; iter++)
    {
        for (int i = 0; i < NUM_PARTICLES; i++)
        {
            for (int j = 0; j < NUM_VARIABLES; j++)
            {
                double random1 = random_double(0, 1);
                double random2 = random_double(0, 1);
                velocity[i][j] = coefficient_of_inertia * velocity[i][j] + coefficient_of_cognitive * random1 * (personal_best_position[i][j] - position[i][j]) + coefficient_of_social * random2 * (global_best_position[j] - position[i][j]);
                position[i][j] += velocity[i][j];

                // Clamping velocity
                double max_velocity = 0.1 * (bounds[j].upperBound - bounds[j].lowerBound);
                if (velocity[i][j] > max_velocity)
                {
                    velocity[i][j] = max_velocity;
                }
                if (velocity[i][j] < -max_velocity)
                {
                    velocity[i][j] = -max_velocity;
                }

                // Boundary conditions
                if (position[i][j] < bounds[j].lowerBound)
                {
                    position[i][j] = bounds[j].lowerBound;
                }
                if (position[i][j] > bounds[j].upperBound)
                {
                    position[i][j] = bounds[j].upperBound;
                }
            }

            // Evaluate the objective function
            double score = objective_function(NUM_VARIABLES, position[i]);
            if (score < personal_best_score[i])
            {
                personal_best_score[i] = score;
                for (int k = 0; k < NUM_VARIABLES; k++)
                {
                    personal_best_position[i][k] = position[i][k];
                }
            }

            if (score < global_best_score)
            {
                global_best_score = score;
                for (int k = 0; k < NUM_VARIABLES; k++)
                {
                    global_best_position[k] = position[i][k];
                }
            }
        }
    }

    // Copy global best position to the output
    for (int i = 0; i < NUM_VARIABLES; i++)
    {
        best_position[i] = global_best_position[i];
    }

    // Free dynamically allocated memory
    for (int i = 0; i < NUM_PARTICLES; i++)
    {
        free(position[i]);
        free(velocity[i]);
        free(personal_best_position[i]);
    }
    free(position);
    free(velocity);
    free(personal_best_position);
    free(personal_best_score);
    free(global_best_position);

    return global_best_score;
}
