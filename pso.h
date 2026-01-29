#ifndef PSO_H
#define PSO_H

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



void init_swarm(swarm_t *swarm, int n, double map_w, double map_h);

void load_config(swarm_t *swarm, char *filename);

void update_pso(swarm_t *swarm, map_t *map);

void free_swarm(swarm_t *swarm);

#endif
