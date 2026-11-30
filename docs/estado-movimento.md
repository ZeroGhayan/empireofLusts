# Máquina de estados do personagem

30/11/2026. Complementa `docs/voo.md`.

Até a revisão de voo, a piloto vivia entre LOW e HIGH: acima de ~100 u/s
entrava em HIGH (e no ar virava "avião"), abaixo de 52 u/s caía de volta.
A era o flap. Não havia um estado de chão de verdade — o planeio era o
padrão, e um pulo curto já misturava com o voo.

Agora o movimento tem três estados explícitos, em `ExoMoveState`
(`engine/include/exo/flight.h`):

```
GROUND  --[B, mola, sai da borda]-->  AIR
AIR     --[A, se altura >= 22 u ou vazio]-->  FLIGHT
AIR     --[pousa no plano do chão]-->  GROUND
FLIGHT  --[A]-->  AIR
FLIGHT  --[cruza o plano do chão]-->  GROUND
```

A tela de cima e o HUD mostram `GROUND`, `AIR` ou `FLIGHT` no lugar de
HIGH/LOW. O `ExoFlightMode` LOW/HIGH ainda existe no struct, mas a
histerese automática de velocidade foi desligada: quem manda é `move`.

## GROUND

Pés no chão (ou escorregando nele). O stick anda e corre nas superfícies
caminháveis. A câmera fica no enquadramento baixo (perto, um pouco acima).

- **B** pula (`s->jump`) e passa para AIR. Só vale com os pés no chão e
  fora da água.
- Uma mola (`EXO_TER_SPRING` ou `exo_tilemap_spring`) também manda para
  AIR, com o `vy` da mola.
- Em rampa com `tan_slope >= 1,00` (`EXO_SURF_WALK_TAN`) a piloto
  escorrega na direção da descida (`sliding = 1`). A HUD mostra SLIDE.
- Em "parede" de inclinação (`tan_slope >= 2,75`, `EXO_SURF_WALL_TAN`)
  não gruda: é empurrada para baixo da face. Ver `docs/terreno.md`.
- Sair da borda ou perder o chão (sem pulo) também vai para AIR.

## AIR

Pulo ou queda balística. Gravidade normal (`EXO_FLIGHT_GRAV`), sem o
modelo de avião (`aero_active` fica 0). O stick ainda aponta o rumo no
ar, mas não sustenta.

- **A** (borda de descida, não segurar) tenta entrar em FLIGHT. Só
  aceita se `y - ground_h >= EXO_MOVE_AIR_MIN` (22 u) ou se não houver
  chão válido (vazio). Isso evita que um pulinho já abra as asas.
- Ao entrar, a velocidade é elevada no mínimo a `v_min` do piloto, para
  o planeio pegar de imediato, e `aero_active` liga se o modelo de avião
  estiver habilitado no menu de pausa.
- Pousa quando a trajetória cruza o plano da superfície (ou a "bolha"
  curta de colagem, só com `vy` baixa e sem estar em FLIGHT). `vy`
  descendente zera, `y` gruda no chão, estado volta para GROUND.

A água trata a piloto como AIR: o voo desliga, a velocidade cai, e
sair para um tile seco pousa em GROUND.

## FLIGHT

Voo de avião, o mesmo modelo de `aero.c` da revisão anterior (planeio
padrão, estol, curvas coordenadas, flaps).

- **Y** bate as asas (no lugar do A antigo). Segurar repete.
- **B** é o freio aéreo (não é mais o pulo).
- Stick: para trás sobe, para frente mergulha, lados inclinando.
  L/R são o leme.
- **A** sai do voo e cai em AIR (sem flap). Dá para religar o voo
  depois, se ainda houver altura.
- Ao cruzar o plano do chão, pousa em GROUND e desliga o aero. Ainda
  não há "toque e arremete" por velocidade ou ângulo (fica para depois).

A câmera de voo (mais longe, um pouco mais baixa relativamente) vale
para AIR e FLIGHT. O 3D estéreo no voo continua só no New 3DS; o Old
3DS força o efeito desligado.

## Constantes

| Símbolo | Valor | Função |
|---|---|---|
| `EXO_MOVE_AIR_MIN` | 22 u | altura mínima sobre o chão para A ligar o voo |
| `EXO_MOVE_LAND_VY` | 18 u/s | reservado para o critério futuro de pouso "duro" |
| `EXO_SURF_WALK_TAN` | 1,00 | acima disso, escorrega (~45°) |
| `EXO_SURF_WALL_TAN` | 2,75 | acima disso, trata como parede (~70°) |

## Água, armadilha e reset

Água, buraco (`y < -48`) e o reset do SNO não mudaram na regra de
morte/reinício. Armadilha no chão zera a velocidade e força GROUND.
SELECT reinicia a corrida e devolve a piloto ao spawn, sempre em
GROUND.

## O que falta afinar

- Sensação do pulo e da janela de 22 u no New 3DS (pode ser alta ou
  baixa demais nos mapas reais).
- Perfis Shirammy / Rexxi (empuxo, estol, `v_min`) jogando de verdade.
- Pouso "oficial" com velocidade e ângulo, e transições para o modo
  exploração / 2D, que ainda vão ser explicadas.
