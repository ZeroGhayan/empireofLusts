#ifndef EXO_FLIGHT_H
#define EXO_FLIGHT_H

#include "exo/types.h"
#include "exo/input.h"
#include "exo/tilemap.h"
#include "exo/aero.h"
#include "exo/maps.h"

#define EXO_FLIGHT_CELL          32.0f
#define EXO_FLIGHT_SLOPE_TAN     2.747f
#define EXO_FLIGHT_RENDER        15
#define EXO_FLIGHT_RENDER_MIN    4
#define EXO_FLIGHT_RENDER_MAX    20
#define EXO_FLIGHT_HYST_ENTER    100.0f
#define EXO_FLIGHT_HYST_LEAVE    52.0f
#define EXO_FLIGHT_NEAR          6.0f
#define EXO_FLIGHT_GRAV          90.0f
#define EXO_FLIGHT_FOCAL         210.0f
#define EXO_FLIGHT_REXXI_VMAX    200.0f
#define EXO_FLIGHT_Y_MAX         1000.0f
#define EXO_FLIGHT_HUD_SHI       1062.0f
#define EXO_FLIGHT_HUD_REX       2.5f
#define EXO_FLIGHT_CHARGE_SEC    1.60f
#define EXO_FLIGHT_CHARGE_DECAY  9.00f
#define EXO_FLIGHT_BANK_MAX      0.42f
#define EXO_FLIGHT_PITCH_MAX     0.28f
#define EXO_FLIGHT_PITCH_RATE    1.85f
#define EXO_FLIGHT_CAM_ROLL      0.55f
#define EXO_LOW_FACE_RATE        10.0f
#define EXO_FLIGHT_SPRING_VY     110.0f
#define EXO_FLIGHT_PIN_LOW       198.0f
#define EXO_FLIGHT_PIN_FLY       160.0f
#define EXO_FLIGHT_TREE_MAX      48
#define EXO_FLIGHT_FAKE_MAX      3
#define EXO_FLIGHT_WATER_DROWN   10.0f
#define EXO_FLIGHT_WALL_H        28.0f
#define EXO_FLIGHT_BUMPER_H      32.0f
#define EXO_FLIGHT_STEP_UP       10.0f
#define EXO_FLIGHT_BODY          14.0f
#define EXO_FLIGHT_BOOST         55.0f
#define EXO_FLIGHT_SS4_NEED      3
#define EXO_SNO_TRACK_H         150
#define EXO_SNO_RAMP_LO         130
#define EXO_SNO_RAMP_HI         224
#define EXO_SNO_CLOUD_Y         50.0f
#define EXO_SNO_RESET_Y         20.0f
#define EXO_SNO_FINISH_PEAK     8.0f
#define EXO_DP1_BRIDGE_H        ((int16_t)-5)

typedef enum ExoFlightMode {
	EXO_FLIGHT_LOW = 0,
	EXO_FLIGHT_HIGH
} ExoFlightMode;

/* maquina de estados da protagonista (substitui o "sempre planar") */
typedef enum ExoMoveState {
	EXO_MOVE_GROUND = 0, /* anda/corre no chao */
	EXO_MOVE_AIR,        /* pulo / balistica */
	EXO_MOVE_FLIGHT      /* voo livre (aviao); A liga/desliga */
} ExoMoveState;

#define EXO_MOVE_AIR_MIN     22.0f  /* altura minima acima do chao pra entrar em FLIGHT */
#define EXO_MOVE_LAND_VY     18.0f  /* vy maxima (pra baixo, -vy) pra pouso "pregado" */

typedef enum ExoPilot {
	EXO_PILOT_SHIRAMMY = 0,
	EXO_PILOT_REXXI
} ExoPilot;

typedef enum ExoCamRef {
	EXO_CAM_SURFACE = 0,
	EXO_CAM_PILOT
} ExoCamRef;

typedef enum ExoRunState {
	EXO_RUN_WAIT = 0,
	EXO_RUN_GO,
	EXO_RUN_DONE
} ExoRunState;

typedef enum ExoCourse {
	EXO_COURSE_DEMO = 0,
	EXO_COURSE_SS4,
	EXO_COURSE_DP1,
	EXO_COURSE_SNO,
	EXO_COURSE_TEST,
	EXO_COURSE_RACE,
	EXO_COURSE_RELIEF
} ExoCourse;

#define EXO_TEST_COLS           6
#define EXO_TEST_ROWS           5
#define EXO_TEST_DUAL_LO        10.0f
#define EXO_TEST_DUAL_HI        190.0f
#define EXO_TEST_ICE_COAST      0.08f
#define EXO_TEST_ICE_TURN       0.50f
#define EXO_TEST_EXP_K          2.2f
#define EXO_FLIGHT_SPRING_TEST  160.0f

typedef struct ExoPilotStats {
	float vmax;
	float walk;
	float run;
	float accel;
	float coast;
	float turn_low;
	float turn_high;
	float jump;
	float climb;
	float hud_max;
	const char *hud_unit;
	const char *name;
} ExoPilotStats;

typedef struct ExoTree {
	int   cx, cz;
	float ox, oz;
	float h;
} ExoTree;

typedef struct ExoFlight {
	ExoTilemap map;
	ExoPilot   pilot;
	ExoFlightMode mode;
	ExoCamRef  cam_ref;
	ExoCourse  course;
	float x, y, z;
	float yaw;
	float pitch;
	float body_pitch;
	float body_roll;
	float cam_yaw;
	float slope_roll;
	float speed;
	float cruise;
	float vy;
	float cam_x, cam_z, cam_h, cam_dist;
	float horizon;
	float focal;
	float bank;
	float charge;
	int   charge_armed;
	int   grounded;
	int   flying;
	int   cell_x, cell_z;
	int   tiles_drawn;
	int   tiles_culled;
	int   render_r;
	int   draw_cap;
	float spring_cd;
	float bounce_cd;
	float pad_x, pad_y;
	float move_x, move_z;
	float wish_x, wish_z;
	ExoTree trees[EXO_FLIGHT_TREE_MAX];
	int    tree_n;
	ExoRunState run;
	float run_t;
	float best_t;
	int    laps;
	int    lap_chk;
	int    score;
	int    goal_cx, goal_cz;
	int    fake_n;
	int    fake_cx[EXO_FLIGHT_FAKE_MAX];
	int    fake_cz[EXO_FLIGHT_FAKE_MAX];
	float water_t;
	int   submerged;
	float done_t;
	int   input_lock;
	float spd_prev;
	float spd_delta;
	/* voo livre tipo aviao (exo/aero.h). aero_on = escolha do jogador
	   (menu de pausa); aero_active = 1 enquanto o modelo esta no ar. */
	int   aero_on;
	int   aero_active;
	ExoAeroState aero;
	ExoMoveState move;
	int   sliding;
	ExoSurf surf;
	int   chk_n, chk_i, laps_need;
	int   chk_cx[EXO_CHK_MAX];
	int   chk_cz[EXO_CHK_MAX];
	float spawn_x, spawn_z, spawn_yaw;
	int   spawn_set;
	/* cache de trigonometria da camera: calculado 1x por quadro em
	   exo_flight_cam_update(), usado por cada vertice projetado. */
	float cam_cy, cam_sy;     /* cos/sin(cam_yaw) */
	float cam_cp, cam_sp;     /* cos/sin(-pitch) */
	float ref_c, ref_s;       /* cos/sin do roll da tela */
	int   ref_on;
} ExoFlight;

const ExoPilotStats *exo_pilot_stats(ExoPilot p);

void  exo_flight_init(ExoFlight *f, ExoPilot pilot);
void  exo_flight_set_pilot(ExoFlight *f, ExoPilot pilot);
void  exo_flight_reset_run(ExoFlight *f);
int   exo_flight_load_map(ExoFlight *f, ExoCourse course, const void *etm, uint32_t size);
void  exo_flight_tick(ExoFlight *f, const ExoInput *in, float dt);
float exo_flight_vmax(const ExoFlight *f);
float exo_flight_hud_speed(const ExoFlight *f);
float exo_flight_hud_max(const ExoFlight *f);
float exo_flight_speed_frac(const ExoFlight *f);
void  exo_flight_eye_offset(const ExoFlight *f, float slider, int eye_sign,
                            float *ox, float *oy);
int   exo_flight_is_goal(const ExoFlight *f, int cx, int cz);
float exo_flight_surf_h(const ExoFlight *f, float wx, float wz);
void  exo_flight_cell_hy(const ExoFlight *f, int cx, int cz, float hy[4]);
int   exo_flight_cell_exp(const ExoFlight *f, int cx, int cz);
int   exo_flight_cell_dual(const ExoFlight *f, int cx, int cz);

int   exo_flight_project(const ExoFlight *f, float wx, float wz,
                         float eye_x, float *sx, float *sy);
int   exo_flight_project3(const ExoFlight *f, float wx, float wy, float wz,
                          float eye_x, float *sx, float *sy);

int   exo_flight_clip_quad(const ExoFlight *f, float wx, float wz, float cell,
                           float eye_x, float sx[6], float sy[6], int *nv);

int   exo_flight_tile_visible(const ExoFlight *f, float wx, float wz,
                              float cell, float eye_x, float far_z, float *lz);

void  exo_flight_apply_ref(const ExoFlight *f, float *sx, float *sy);

/* recalcula o cache de seno/cosseno da camera; chamar depois de mexer em
   cam_yaw/pitch/bank/slope_roll e antes de projetar (o tick ja chama). */
void  exo_flight_cam_update(ExoFlight *f);

const char *exo_move_name(ExoMoveState s);

#endif
