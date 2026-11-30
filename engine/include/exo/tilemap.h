#ifndef EXO_TILEMAP_H
#define EXO_TILEMAP_H

#include "exo/types.h"

#define EXO_ETM_MAGIC     0x314D5445u
#define EXO_TILEMAP_MAX   128
#define EXO_TILE_PX       32
#define EXO_TILE_MAX      1024
#define EXO_TILE_WALL     1
#define EXO_TILE_PAD      5
#define EXO_TILE_SPRING   6
#define EXO_HEIGHT_VOID   ((int16_t)-20000)
#define EXO_TILEMAP_VMAX  (EXO_TILEMAP_MAX + 1)

/* inclinacao (tan do angulo com o chao): acima de WALK a piloto escorrega;
   acima de WALL o trecho se comporta como parede. */
#define EXO_SURF_WALK_TAN  1.00f  /* 45 deg */
#define EXO_SURF_WALL_TAN  2.75f  /* ~70 deg, alinhado a EXO_FLIGHT_SLOPE_TAN */

typedef struct ExoSurf {
	float h;           /* altura da superficie no ponto */
	float nx, ny, nz;  /* normal unitaria, ny > 0 aponta pra cima */
	float tan_slope;   /* sqrt(nx^2+nz^2)/ny  (0 = plano) */
	int   valid;       /* 0 = vazio / fora do mapa */
	int   wall;        /* inclinacao demais pra ficar em pe */
	int   slide;       /* andavel, mas escorrega */
} ExoSurf;

typedef struct ExoTilemap {
	uint16_t w;
	uint16_t h;
	uint16_t tile_px;
	uint16_t tile_count;
	uint16_t atlas_cols;
	uint16_t cells[EXO_TILEMAP_MAX * EXO_TILEMAP_MAX];
	int16_t  height[EXO_TILEMAP_MAX * EXO_TILEMAP_MAX];
	/* altura nos vertices da malha ((w+1) x (h+1)). A superficie de
	   cada celula e o patch bilinear desses 4 cantos. */
	int16_t  vheight[EXO_TILEMAP_VMAX * EXO_TILEMAP_VMAX];
	int      has_vh;
	bool     loaded;
} ExoTilemap;

extern uint8_t exo_sno_cell[EXO_TILEMAP_MAX * EXO_TILEMAP_MAX];
void     exo_sno_ensure(void);

void     exo_tilemap_clear(ExoTilemap *m);
void     exo_tilemap_demo(ExoTilemap *m);
void     exo_tilemap_place_springs(ExoTilemap *m);
void     exo_tilemap_place_pad(ExoTilemap *m);
bool     exo_tilemap_load(ExoTilemap *m, const void *data, uint32_t size);
void     exo_tilemap_from_ids(ExoTilemap *m, const uint8_t *ids,
                             uint16_t w, uint16_t h, uint16_t count, uint16_t cols);
void     exo_tilemap_set_atlas(ExoTilemap *m, uint16_t cols, uint16_t count);
uint16_t exo_tilemap_at(const ExoTilemap *m, int x, int y);
int16_t  exo_tilemap_cell_h(const ExoTilemap *m, int x, int y);
void     exo_tilemap_set_h(ExoTilemap *m, int x, int y, int16_t h);
int      exo_tilemap_walkable(const ExoTilemap *m, int x, int y);
float    exo_tilemap_sample_h(const ExoTilemap *m, float wx, float wz);
void     exo_tilemap_rebuild_vh(ExoTilemap *m);
int16_t  exo_tilemap_vertex_h(const ExoTilemap *m, int vx, int vz);
void     exo_tilemap_set_vh(ExoTilemap *m, int vx, int vz, int16_t h);
/* 4 cantos da celula (cx,cz), ordem SW, SE, NE, NW em XZ
   ( (cx,cz), (cx+1,cz), (cx+1,cz+1), (cx,cz+1) ). */
void     exo_tilemap_cell_corners(const ExoTilemap *m, int cx, int cz, float hy[4]);
int      exo_tilemap_sample_surf(const ExoTilemap *m, float wx, float wz, ExoSurf *out);
bool     exo_tilemap_solid(const ExoTilemap *m, int x, int y);
bool     exo_tilemap_spring(const ExoTilemap *m, int x, int y);
bool     exo_tilemap_pad(const ExoTilemap *m, int x, int y);

void     exo_tile_index_rgb(uint16_t idx, uint8_t *r, uint8_t *g, uint8_t *b);
uint16_t exo_tile_rgb_index(uint8_t r, uint8_t g, uint8_t b);

#endif
