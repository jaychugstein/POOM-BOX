/* ---------------------------------------------------------------- his faces and moves; b is the time in beats */
#define S2(v) sn((v) * 0.5f)               /* there and back over two beats, crossing the middle on each */
#define C2(v) cs((v) * 0.5f)               /* furthest over ON each beat */
static float frac(float v) { return v - floorf(v); }
static float fmd(float v, float m) { return v - (floorf(v / m) * m); }
static float hit(float b, float q) { return maxf(0, 1 - (frac(b) * q)); }
static float ease(float t) { t = clampf(t, 0, 1); return t * t * (3 - (2 * t)); }
static const pb_face_t BASE = { .open = 1, .pup = 1, .w = 17, .c = 3, .zoom = 1, .gl = 0.35f, .eq = {.5f, .5f, .5f, .5f, .5f, .5f} };
static void eqs(pb_face_t *p, float b)
{
    uint32_t r = ((uint32_t)(int32_t)(b * 4) * 2654435761U) ^ 0x9E37U;
    for (int i = 0; i < 6; ++i) { r = (r * 1664525U) + 1013904223U; p->eq[i] = clampf((hit(b, 2.6f) * (1 - (0.1f * (float)i))) + (0.25f * (float)(r >> 24) / 255) + 0.15f, 0.08f, 1); }
    p->lens = LENS_EQ;
}
static float blink(float b, float v) { return fmd(b, 6) < 0.25f ? 0.05f : v; }
enum { /* faces */
    F_BORED = 0, F_SIDEEYE, F_EYEROLL, F_YAWN, F_ASLEEP, F_LETDOWN, F_CURIOUS, F_WHOA, F_SMIRK, F_SMILE, F_COOLNOD, F_WHISTLE, F_LIPBITE, F_DUCK, F_BUBBLE, F_ROCKOUT, F_KISS, F_WINK, F_DIZZY, F_INLOVE, F_HOLD, F_SLOWDANCE, ACTS };
#define PEEK p->s = 11
#define NOGL p->pair = PAIR_NONE
#define MTH(W, C, O) p->w = (W), p->c = (C), p->o = (O)
static void act(pb_face_t *p, int a, float b)
{
    const uint8_t pair = p->pair; *p = BASE; p->pair = pair;
    const float h = hit(b, 2.6f), b4 = fmd(b, 4), b8 = fmd(b, 8);
    switch (a) {
    case F_BORED: PEEK; p->open = blink(b, .5f); p->lx = b8 < 3 ? -1.1f : (b8 < 6 ? 1.1f : .2f); p->ly = .4f; MTH(13, -2.5f, 0); p->sk = 1.2f; break;
    case F_SIDEEYE: PEEK; p->open = .62f; p->lx = 1.5f; p->ly = .1f; p->brow = .4f; p->br = -1.4f; MTH(11, -1, 0); p->mx = 3; break;
    case F_EYEROLL: PEEK; p->open = .95f; p->lx = 1.2f * cs(b * .255f); p->ly = -1.2f * absf(sn(b * .255f)); MTH(12, -2, 0); p->sk = 1.4f; break;
    case F_YAWN: PEEK; { const bool y = b8 < 5; p->open = y ? .05f : .5f; p->brow = y ? -1 : .6f; MTH(10, 0, y ? 11 * sn(b8 / 10) : 0); p->my = -1; p->rot = -3; } break;
    case F_ASLEEP: PEEK; p->eye = EYE_SHUT; p->brow = .8f; p->ba = -.6f; MTH(7 + (1.5f * S2(b / 4)), 0, 4 + (2.5f * S2(b / 4))); p->rot = -6; p->dy = 1 + S2(b / 4); p->mx = -2; break;
    case F_LETDOWN: MTH(13, -3, 0); p->brow = .6f; p->ba = -1; p->rot = -2; break;
    case F_CURIOUS: PEEK; p->open = blink(b, .95f); p->lx = .9f * S2(b / 2); p->bl = 1.5f; p->br = -1.6f; MTH(10, 2, 0); p->sk = -1.5f; p->rot = 6; break;
    case F_WHOA: p->pup = .55f; p->brow = -3; MTH(9, 0, 9); p->dy = -2 * hit(b / 2, 2.6f); break;
    case F_SMIRK: MTH(18, 5.5f, 0); p->sk = -3; p->br = -1.2f; p->rot = 2 * C2(b); p->dy = 2.5f * h; break;
    case F_SMILE: MTH(19, 6.5f, 0); p->brow = -.6f; p->rot = 2 * C2(b); p->dy = 2 * h; break;
    case F_COOLNOD: MTH(14, 1, 0); p->sk = -1; p->ba = 1; p->dy = 4 * hit(b, 1.8f); break;
    case F_WHISTLE: MTH(5, 0, 3.6f + h); p->rot = 5 * S2(b / 2); p->mx = 3; p->brow = -1.2f; break;
    case F_LIPBITE: p->mouth = MO_BITE; MTH(13, 2.5f, 0); p->ba = 1.4f; p->rot = 3 * C2(b); p->dy = 3 * h; break;
    case F_DUCK: p->mouth = MO_DUCK; p->brow = -1.4f; p->mx = 3 * C2(b); p->rot = 4 * S2(b / 2); break;
    case F_BUBBLE: p->mouth = (b8 >= 6 && b8 < 6.6f) ? MO_POP : MO_BUBBLE; p->bub = b8 < 6 ? minf(13, b8 * 2.2f) : 0; p->brow = b8 > 3 ? -1.2f : 0; p->dy = h; break;
    case F_ROCKOUT: eqs(p, b); MTH(21, 8, 8 + (2 * h)); p->teeth = 5; p->rot = 8 * C2(b); p->dy = 3 * h; break;
    case F_KISS: if (b4 < 1.6f) { MTH(3, 0, 3.4f); p->rot = -5; } else { MTH(16, 5, 0); p->rot = 2; } break;
    case F_WINK: PEEK; p->wink = (b4 > 1 && b4 < 3) ? 1 : 0; p->open = .85f; MTH(16, 5, 0); p->sk = -3; p->rot = p->wink ? 4 : 0; break;
    case F_DIZZY: NOGL; p->eye = EYE_SPIRAL; p->t = b / 3; p->mouth = MO_WAVY; p->w = 16; p->rot = 8 * S2(b / 3); p->brow = -1.5f; p->ba = -2; break;
    case F_INLOVE: p->lens = LENS_HEART; p->pup = 2 * h; MTH(17, 6, 0); p->blush = 1; p->rot = 5 * C2(b); p->dy = 1.5f * h; break;
    case F_HOLD: p->brow = -1.4f; MTH(10, 1, 0); p->dy = -2; break;                   /* waiting for it, perfectly still */
    case F_SLOWDANCE: PEEK; p->eye = EYE_SHUT; MTH(14, 5, 0); p->blush = 1; p->brow = -.6f; break;
    default: break;
    }
}
static void blend(pb_face_t *o, const pb_face_t *a, const pb_face_t *b, float t)
{
    const float *A = (const float *)a, *B = (const float *)b; float *O = (float *)o;
    const int n = (int)(offsetof(pb_face_t, eye) / sizeof(float)); const pb_face_t pick_ = t > 0.5f ? *b : *a;
    for (int i = 0; i < n; ++i) O[i] = A[i] + ((B[i] - A[i]) * t);
    (void)memcpy((uint8_t *)o + offsetof(pb_face_t, eye), (const uint8_t *)&pick_ + offsetof(pb_face_t, eye), sizeof(pb_face_t) - offsetof(pb_face_t, eye));
}
/* ---------------------------------------------------------------- dancing. This goes on top of any face, so he never
   stops moving. b counts beats from the start of the move, k is how big he's dancing, and kick is the last thump fading */
enum { D_NOD = 0, D_TWOSTEP, D_CORNERS, D_ROLL, D_LEAN, D_WAVE, D_KICKS, D_BOP, DANCES };
/* a nod: drops fast, hits bottom (1) exactly on the beat, and floats back up past level */
static float dip(float b) { const float u = frac(b); if (u < .5f) return 1 - (1.35f * ease(u * 2)); const float v = (u * 2) - 1; return -.35f + (1.35f * v * v); }
/* a row of poses, one a beat. He holds each, then moves in the last part q of the beat to land on the next */
static float pose(const int8_t *v, int n, float b, float q)
{
    const float u = frac(b), t = u < 1 - q ? 0 : ease((u - 1 + q) / q); const int i = (int)fmd(floorf(b), (float)n);
    return (float)v[i] + ((float)(v[(i + 1) % n] - v[i]) * t);
}
static void dance(pb_face_t *p, int d, float b, float k, float kick)
{
    static const int8_t LR[2] = {-1, 1}, CORN[4] = {-1, -1, 1, 1}, LEAN[8] = {0, 3, 6, 9, -2, 0, 0, 0}, LPIT[8] = {0, 0, 0, 0, -10, 0, 0, 0},
        BY[8] = {-16, 16, 0, 0, 16, -16, 0, 0}, BR[8] = {-9, 9, 0, 0, 9, -9, 0, 0}, BP[8] = {0, 0, 0, 0, 0, 0, -12, 15};
    const float n = dip(b), u = frac(b), up = sn(u * .5f), b4 = fmd(b, 4), b8 = fmd(b, 8); float yaw = 0, pit = 0, rot = 0, dx = 0, dy = 0, z = 0, sq = .07f * maxf(0, n);
    switch (d) {
    case D_NOD: pit = (b4 >= 3 ? 10 * dip(b * 2) : 13 * n); yaw = b8 >= 4 ? 7 * pose(LR, 2, b * .5f, .2f) : 0; dy = 2 * n; break;
    case D_TWOSTEP: { const float q = pose(LR, 2, b, .55f); dx = 14 * q; rot = 7 * q; yaw = 9 * q; dy = -6 * up; pit = 7 * n; sq = .13f * maxf(0, n); } break;
    case D_CORNERS: yaw = 15 * pose(CORN, 4, b, .4f); dx = yaw * .45f; rot = yaw * .25f; pit = 12 * n; break;
    case D_ROLL: yaw = 16 * cs(b / 4); rot = 7 * cs(b / 4); dx = 7 * cs(b / 4); pit = (9 * sn(b / 4)) + (6 * n); break;
    case D_LEAN: z = .04f * pose(LEAN, 8, b, .35f); pit = (8 * n) + pose(LPIT, 8, b, .25f); dy = z * 12; rot = b8 >= 4 ? 4 * pose(LR, 2, b, .5f) : 0; break;
    case D_WAVE: dx = 14 * S2(b / 2); rot = 10 * S2((b - .4f) / 2); yaw = 12 * S2((b - .8f) / 2); pit = 8 * n; break;
    case D_KICKS: pit = (18 * kick) - 4; sq = .13f * kick; dy = 3 * kick; z = .06f * kick; yaw = 9 * pose(CORN, 4, b * .5f, .2f); rot = yaw * .4f; break;
    default: yaw = pose(BY, 8, b, .35f); dx = yaw; rot = pose(BR, 8, b, .35f); pit = pose(BP, 8, b, .3f) + ((b8 >= 2 && b8 < 4) ? 13 * dip(b * 2) : (b8 < 6 ? 5 * n : 0)); dy = b8 < 2 || (b8 >= 4 && b8 < 6) ? -5 * up : 0; z = b8 >= 7 ? .12f * (1 - u) : 0; break;
    }
    /* it's all in the nod. The rest stays easy */
    const float e = .6f * k; p->yaw = yaw * e; p->pit = pit * k; p->rot = rot * e; p->dx = dx * e; p->dy = dy * e; p->zoom = 1 + (z * e); p->sq = sq * e;
    /* big, but never off the edge of the screen */
    const float X = p->dx + p->yaw + (p->rot * .7f), Y = p->dy + p->pit;
    p->dx += clampf(X, -14, 14) - X; p->dy += clampf(Y, -4, 12) - Y;
    /* the loose bits follow a moment later: his brows, his glasses and his mouth */
    p->brow -= .7f * k * dip(b - .13f); p->gy -= 1.1f * k * dip(b - .16f); p->my += .6f * k * dip(b - .08f);
}
/* changing glasses. x goes from 0 to 1. He leans in, and leans back with the new pair on: they never leave his face */
static void swap_glasses(pb_face_t *p, uint8_t a, uint8_t b, float x)
{
    const float f = absf((x * 2) - 1); p->pair = x < .5f ? a : b; p->zoom = 1 + (.5f * (1 - f) * (1 - f));
}
