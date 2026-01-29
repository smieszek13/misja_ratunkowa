/*
typedef struct {
	double x, y;
	double vx, vy;
	double pBestX, pBestY;
	double pBestValue;
} particle_t;


typedef struct {
	particle_t *particles;
	int num_particles;
	double gBestX, gBestY;
	double gBestValue;
	double w, c1, c2, r1, r2;
} swarm_t;

*/
#include "pso.h"
#include "map.h"
#include <stdlib.h>
#include <stdio.h>
#include <float.h>


void init_swarm(swarm_t *swarm, int num_p, double map_w, double map_h){
	swarm->particles = malloc( sizeof(particle_t) * num_p );
	swarm->num_particles = num_p;
	swarm->gBestValue = -DBL_MAX;
	for(int i = 0; i < swarm->num_particles; i++){
		swarm->particles[i].x = ((double)rand() / (double)RAND_MAX) * map_w;
		swarm->particles[i].y = ((double)rand() / (double)RAND_MAX) * map_h;		
		swarm->particles[i].vx = 0;
		swarm->particles[i].vy = 0;
		swarm->particles[i].pBestX = swarm->particles[i].vx;
		swarm->particles[i].pBestY = swarm->particles[i].vy;
		swarm->particles[i].pBestValue = -DBL_MAX;
	}
}

void load_config(swarm_t *swarm, char *filename){
	swarm->w = 0,5;
	swarm->c1 = 1;
	swarm->r1 = 0.5;
	swarm->c2 = 1;
	swarm->r2 = 0.5;
	
	FILE *file = fopen(filename, "r");
	if(filename == NULL){
		printf("Nie mozna otworzyc pliku %s\n, uzywam wartosci domyslnych.", filename);
		return;
	}
	if(fscanf(file, "%lf %lf %lf %lf %lf", &swarm->w, &swarm->c1, &swarm->r1, &swarm->c2, &swarm->r2) != 5)
		printf("Bledny format pliku konfiguracyjnego\n");

	fclose(file);
}

void update_pso(swarm_t *swarm, map_t *map){
	for(int i = 0; i < swarm->num_particles; i++){
		particle_t *p = &swarm->particles[i];
		
		p->vx = swarm->w * p->vx + 
			swarm->c1 * swarm->r1 * ( p->pBestX - p->x ) + 
			swarm->c2 * swarm->r2 * ( swarm->gBestX - p->x );

		p->vy = swarm->w * p->vy + 
			swarm->c1 * swarm->r1 * ( p->pBestY - p->y ) +
                        swarm->c2 * swarm->r2 * ( swarm->gBestY - p->y );

		p->x += p->vx;
		p->y += p->vy;
		
		double current_fitness = get_fitness(map, p->x, p->y);

		if(current_fitness > p->pBestValue){
			p->pBestValue = current_fitness;
			p->pBestX = p->x;
			p->pBestY = p->y;
		}	
		if(current_fitness > swarm->pBestValue){
			swarm->gBestValue = current_fitness;
			swarm->gBestX = p->x;
			swarm->gBestY = p->y;
		}
	}
}

void free_swarm(swarm_t *swarm){
	if(swarm->particles != NULL){
		free(swarm->particles);
		swarm->particles = NULL;
	}
}
