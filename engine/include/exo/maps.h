#ifndef EXO_MAPS_H
#define EXO_MAPS_H

#include "exo/tilemap.h"

#define EXO_CHK_MAX 12

/* Construtores dos mapas de teste gerados em codigo (sem tiles de
   terceiros). Alem da malha, devolvem spawn e checkpoints. */
typedef struct ExoMapInfo {
	float spawn_x, spawn_z, spawn_yaw;
	int   chk_n;
	int   chk_cx[EXO_CHK_MAX];
	int   chk_cz[EXO_CHK_MAX];
	int   laps_need;          /* 0 = sem corrida */
} ExoMapInfo;

void exo_map_build_race(ExoTilemap *m, ExoMapInfo *info);
void exo_map_build_relief(ExoTilemap *m, ExoMapInfo *info);

#endif
