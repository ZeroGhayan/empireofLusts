# Malha de relevo e colisão em superfícies curvas

30/11/2026. Complementa `docs/voo.md`.

O mapa deixou de ser um degrau plano por célula. Cada célula é um
patch bilinear entre quatro alturas de vértice, então dá para fazer
rampas, lombas e montanhas que curvam de uma célula para a outra.
A colisão usa a mesma malha: altura, normal e inclinação no ponto
onde a piloto está.

## Representação

Em `ExoTilemap` (`engine/include/exo/tilemap.h`):

- `height[]` continua sendo a altura "da célula" (centro / carga de
  arquivo `.etm`).
- `vheight[]` tem `(w+1)×(h+1)` valores, um por canto de grade.
- `has_vh` diz se a malha de vértices está pronta.

`exo_tilemap_rebuild_vh()` monta `vheight` assim: cada vértice é a
média das células caminháveis que o tocam. Células no vazio
(`EXO_HEIGHT_VOID`) não entram na média, para a borda de um buraco
não "puxar" o chão para baixo.

Dá para forçar um vértice com `exo_tilemap_set_vh()`. Isso é
necessário no penhasco do RELIEF: a média das células 110 e 111
suavizava a queda e ela deixava de ser parede.

Depois de carregar um `.etm` ou de gerar um mapa em código, o motor
chama `rebuild_vh`. Os cursos TEST, SNO e DP1, que já tinham altura
por célula, passam a interpolar os cantos em vez de um platô plano
(o TEST já interpolava na faixa de rampa; agora o caminho é o mesmo
da malha).

## Amostragem

`exo_tilemap_sample_surf(m, wx, wz, &surf)` devolve um `ExoSurf`:

- `h` — altura interpolada no ponto (bilinear nos quatro cantos).
- `nx, ny, nz` — normal unitária do patch, apontando para cima.
- `tan_slope` — `sqrt(nx²+nz²) / ny`, a tangente do ângulo com o
  plano horizontal.
- `valid`, `wall` (`tan >= EXO_SURF_WALL_TAN`), `slide`
  (`tan >= EXO_SURF_WALK_TAN`).

`exo_tilemap_sample_h()` ficou como atalho que só devolve `h`.
`exo_flight_cell_hy()` lê os quatro cantos para o render do piso
(RACE, RELIEF e DEMO; TEST já usava o equivalente).

Limiares:

| Constante | tan | Ângulo aproximado | Efeito |
|---|---|---|---|
| `EXO_SURF_WALK_TAN` | 1,00 | 45° | abaixo: anda; acima: escorrega |
| `EXO_SURF_WALL_TAN` | 2,75 | ~70° | trata como parede, não gruda |

## Colisão no tick

A cada quadro, depois de integrar `y`:

1. Amostra a superfície em `(x,z)`.
2. Se a trajetória cruzou o plano (`prev_y >= h` e `y <= h`), ou se
   está numa bolha curta com `vy` baixa e fora do FLIGHT, **pousa**:
   `y = h`, `vy` descendente zera, estado GROUND.
3. Se `surf.wall`, a piloto é empurrada na direção da descida da
   face (não "sobe a parede" grudada).
4. Se `surf.slide` (e o piso não é gelo), aplica aceleração na
   direção `(-nx, -nz)` proporcional à inclinação, com teto em
   `vmax`. A HUD mostra SLIDE.
5. O pitch e o roll do corpo acompanham a normal, para a piloto
   "deitar" na rampa.

Pulo e voo usam a mesma altura: um pulo sai de `h`, e o FLIGHT só
pousa ao cruzar esse plano. Sair de uma crista sem pulo (andar para
o vazio ou para uma descida maior que o passo) vai para AIR.

As regras especiais do TEST (piso duplo, rampa exponencial, água
que não é piso) e as paredes/bumpers com altura fixa dos cursos
antigos continuam por cima desta malha.

## Mapas de teste

Gerados em `engine/src/maps.c`, sem tiles de terceiros. As cores do
piso vêm da paleta `TILE_COL` (id 0 grama, 2 pedra, 3 rampa/pista,
4 acostamento, 5 linha de chegada, 6 mola, 7 interior, 8 planalto).

**RACE (96×96):** oval com pista entre duas elipses, acostamento,
interior baixo e borda de parede. A pista sobe e desce ao longo da
volta (cerca de 0 a 36 u) e tem uma lomba no quarto nordeste. Oito
checkpoints em sentido anti-horário, três voltas, cronômetro no
HUD (`LAP a/3 CK i/8 T …`). Spawn na linha sul (z ≈ 69, x = 48),
olhando −X. A linha de chegada (id 5) é só visual; quem conta volta
é o anel de checkpoints. Dá para passar um checkpoint no ar.

**RELIEF (128×128):** colinas baixas, pico em (40,42), morro em
(92,36), rampa andável em z=100 / x=16–38 (subida ~260 u,
tan ≈ 0,38), rampa de escorrega em z=80 / x=16–28 (subida ~500 u,
tan ≈ 1,2), planalto de pouso em (100,100) a 70 u, penhasco
afiado em x=110 / z=55–85 (150 u → 8 u, tan ≈ 4,4, parede) e
uma mola em (18,100) para testar AIR → FLIGHT. O "clear" do mapa
é pousar no planalto.

Os dois entram pelo menu (cursor CIMA/BAIXO, A confirma). O
minimapa mostra o próximo checkpoint / destino em cruz roxa.

## O que ainda não está neste lote

- **Streaming por chunks** do mapa aéreo (especificação 7.x, item 3
  de `docs/voo.md`). Os mapas ainda cabem num `ExoTilemap` de no
  máximo 128×128, residente inteiro.
- Heightmap com mais de um LOD, ou malha com tesselação extra
  dentro da célula (hoje um patch bilinear por célula de 32 u).
- Pouso formal com limite de velocidade e ângulo.
- Colisão de teto genérica fora do piso duplo do TEST.
