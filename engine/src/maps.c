#include "exo/maps.h"
#include <math.h>
#include <string.h>

#define CELL 32.0f

static float clampf(float v, float lo, float hi)
{
	return v < lo ? lo : (v > hi ? hi : v);
}

static void set_cell(ExoTilemap *m, int x, int z, uint16_t id, int16_t h)
{
	if (x < 0 || z < 0 || x >= (int)m->w || z >= (int)m->h)
		return;
	m->cells[z * (int)m->w + x] = id;
	m->height[z * (int)m->w + x] = h;
}

static void add_h(ExoTilemap *m, int x, int z, float dh)
{
	int16_t h;
	if (x < 0 || z < 0 || x >= (int)m->w || z >= (int)m->h)
		return;
	h = m->height[z * (int)m->w + x];
	if (h <= EXO_HEIGHT_VOID / 2)
		return;
	h = (int16_t)clampf((float)h + dh, -2000.0f, 4000.0f);
	m->height[z * (int)m->w + x] = h;
}

/* oval: pista entre r_in e r_out (em celulas), centro (cx,cz) */
void exo_map_build_race(ExoTilemap *m, ExoMapInfo *info)
{
	const int W = 96, H = 96;
	const float cx = 48.0f, cz = 48.0f;
	const float rx_in = 22.0f, rz_in = 16.0f;
	const float rx_out = 34.0f, rz_out = 26.0f;
	int x, z, i;

	exo_tilemap_clear(m);
	m->w = (uint16_t)W;
	m->h = (uint16_t)H;
	m->tile_count = 8;
	m->atlas_cols = 8;
	m->loaded = true;

	for (z = 0; z < H; ++z) {
		for (x = 0; x < W; ++x) {
			float dx = ((float)x + 0.5f - cx) / 1.0f;
			float dz = ((float)z + 0.5f - cz) / 1.0f;
			/* "raio" eliptico: 1 = borda da elipse unitaria */
			float ein = sqrtf((dx * dx) / (rx_in * rx_in) +
			                  (dz * dz) / (rz_in * rz_in));
			float eout = sqrtf((dx * dx) / (rx_out * rx_out) +
			                   (dz * dz) / (rz_out * rz_out));
			uint16_t id = 0; /* grama */
			int16_t h = 4;
			float ang, rise;

			if (x == 0 || z == 0 || x == W - 1 || z == H - 1) {
				id = EXO_TILE_WALL;
				h = 40;
			} else if (eout <= 1.0f && ein >= 1.0f) {
				id = 3; /* pista */
				/* rampa suave ao longo da volta (~0 a 36 u) +
				   uma lomba no quarto norte-leste */
				ang = atan2f(dz, dx);
				rise = 18.0f * (sinf(ang) * 0.5f + 0.5f);
				if (ang > 0.4f && ang < 1.4f)
					rise += 28.0f * sinf((ang - 0.4f) / 1.0f * 3.14159265f);
				h = (int16_t)(6.0f + rise);
			} else if (eout <= 1.08f || ein >= 0.92f) {
				id = 4; /* acostamento */
				h = 8;
			} else if (ein < 1.0f) {
				id = 7; /* interior */
				h = 0;
			}
			set_cell(m, x, z, id, h);
		}
	}

	/* linha de chegada no sul da pista (angulo -pi/2, x~48 z~48+rz) */
	for (x = 46; x <= 50; ++x)
		set_cell(m, x, 48 + 21, 5, m->height[(48 + 21) * W + x]);

	exo_tilemap_rebuild_vh(m);

	if (!info)
		return;
	memset(info, 0, sizeof(*info));
	/* spawn na linha sul, olhando -X (anti-horario no mapa: z cresce ao sul) */
	info->spawn_x = 48.0f * CELL;
	info->spawn_z = (48.0f + 21.0f) * CELL;
	info->spawn_yaw = -1.5707963f;
	info->laps_need = 3;
	info->chk_n = 8;
	for (i = 0; i < 8; ++i) {
		/* 0 = linha sul, depois oeste, norte, leste (anti-horario) */
		float ang = 1.5707963f + (float)i * (6.2831853f / 8.0f);
		float rr = 0.5f * (rx_in + rx_out);
		float rz = 0.5f * (rz_in + rz_out);
		info->chk_cx[i] = (int)(cx + cosf(ang) * rr);
		info->chk_cz[i] = (int)(cz + sinf(ang) * rz);
	}
}

void exo_map_build_relief(ExoTilemap *m, ExoMapInfo *info)
{
	const int W = 128, H = 128;
	int x, z;

	exo_tilemap_clear(m);
	m->w = (uint16_t)W;
	m->h = (uint16_t)H;
	m->tile_count = 8;
	m->atlas_cols = 8;
	m->loaded = true;

	for (z = 0; z < H; ++z) {
		for (x = 0; x < W; ++x) {
			float fx = (float)x, fz = (float)z;
			float h;
			uint16_t id;
			float d1, d2, d3;

			/* colinas suaves */
			h = 18.0f
			  + 14.0f * sinf(fx / 11.0f) * cosf(fz / 13.0f)
			  + 8.0f * sinf((fx + fz) / 9.0f);

			/* montanha alta (teste de subida/planeio) */
			d1 = sqrtf((fx - 40.0f) * (fx - 40.0f) + (fz - 42.0f) * (fz - 42.0f));
			if (d1 < 22.0f)
				h += 200.0f * (1.0f - d1 / 22.0f) * (1.0f - d1 / 22.0f);

			/* morro medio */
			d2 = sqrtf((fx - 92.0f) * (fx - 92.0f) + (fz - 36.0f) * (fz - 36.0f));
			if (d2 < 14.0f)
				h += 110.0f * (1.0f - d2 / 14.0f) * (1.0f - d2 / 14.0f);

			/* rampa andavel (tan ~0,4) em z=100, x=16..36, sobe 260 u */
			if (fz >= 95.0f && fz <= 105.0f && fx >= 16.0f && fx <= 38.0f) {
				float t = clampf((fx - 16.0f) / 20.0f, 0.0f, 1.0f);
				float ramp = 260.0f * t;
				float edge = 1.0f - fabsf(fz - 100.0f) / 5.5f;
				if (edge < 0.0f) edge = 0.0f;
				if (18.0f + ramp * edge > h)
					h = 18.0f + ramp * edge;
			}
			/* rampa de escorrega (tan ~1,3) em z=80, x=16..28, sobe 500 u */
			if (fz >= 75.0f && fz <= 85.0f && fx >= 16.0f && fx <= 30.0f) {
				float t = clampf((fx - 16.0f) / 12.0f, 0.0f, 1.0f);
				float ramp = 500.0f * t;
				float edge = 1.0f - fabsf(fz - 80.0f) / 5.5f;
				if (edge < 0.0f) edge = 0.0f;
				if (18.0f + ramp * edge > h)
					h = 18.0f + ramp * edge;
			}

			/* planalto de pouso em (100, 100) */
			d3 = sqrtf((fx - 100.0f) * (fx - 100.0f) + (fz - 100.0f) * (fz - 100.0f));
			if (d3 < 10.0f)
				h = 70.0f;
			else if (d3 < 14.0f)
				h = h > 70.0f ? h : (70.0f * (1.0f - (d3 - 10.0f) / 4.0f)
				                     + h * ((d3 - 10.0f) / 4.0f));

			/* penhasco: queda brusca em x=110, z=55..85 (parede) */
			if (fx >= 108.0f && fx <= 114.0f && fz >= 55.0f && fz <= 85.0f) {
				if (fx <= 110.0f)
					h = 150.0f;
				else
					h = 8.0f;
			}

			if (h < 0.0f) h = 0.0f;
			if (h > 800.0f) h = 800.0f;

			if (x == 0 || z == 0 || x == W - 1 || z == H - 1)
				id = EXO_TILE_WALL;
			else if (d3 < 10.0f)
				id = 8; /* planalto / destino (nao e EXO_TILE_PAD) */
			else if ((fz >= 95.0f && fz <= 105.0f && fx >= 16.0f && fx <= 38.0f) ||
			         (fz >= 75.0f && fz <= 85.0f && fx >= 16.0f && fx <= 30.0f))
				id = 3; /* rampa */
			else if (d1 < 22.0f || d2 < 14.0f)
				id = 2; /* pedra */
			else if (h > 40.0f)
				id = 4;
			else
				id = 0;
			set_cell(m, x, z, id, (int16_t)(h + 0.5f));
		}
	}

	/* mola no pe da rampa, pra testar AIR -> FLIGHT */
	set_cell(m, 18, 100, EXO_TILE_SPRING, m->height[100 * W + 18]);
	(void)add_h;

	exo_tilemap_rebuild_vh(m);
	/* penhasco afiado: a media das celulas suavizava a queda e ela
	   deixava de ser parede. Forca os vertices em x=110 | x=111. */
	for (z = 55; z <= 85; ++z) {
		int vz;
		for (vz = z; vz <= z + 1; ++vz)
			exo_tilemap_set_vh(m, 110, vz, 150);
		for (vz = z; vz <= z + 1; ++vz)
			exo_tilemap_set_vh(m, 111, vz, 8);
	}

	if (!info)
		return;
	memset(info, 0, sizeof(*info));
	info->spawn_x = 20.5f * CELL;
	info->spawn_z = 20.5f * CELL;
	info->spawn_yaw = 0.0f;
	info->laps_need = 0;
	info->chk_n = 1;
	info->chk_cx[0] = 100;
	info->chk_cz[0] = 100;
}
