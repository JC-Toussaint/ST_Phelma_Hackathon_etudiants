/**
 * signal.c - Construction du signal NanoEdge (voir signal.h)           ** À ADAPTER **
 *
 * Comportement par défaut, comme l'exemple ST : dès que SIGNAL_MIN_ZONES zones voient une
 * cible entre TOF_MIN_MM et TOF_MAX_MM, on garde cette trame et les SIGNAL_FRAMES - 1
 * suivantes. Une zone vaut distance x 100 / TOF_MAX_MM ; une zone sans cible valide dans la
 * fenêtre vaut 100 (fond). Le signal est rangé trame après trame : 8 x 64 = 512 valeurs.
 */
#include "signal.h"
#include <string.h>

static float sig_buf[SIGNAL_LEN];     /* signal en cours de construction */
static float sig_ready[SIGNAL_LEN];   /* dernier signal complet          */
static int   frames;                  /* trames déjà rangées             */
static int   zones;                   /* zones dans la fenêtre (dernière trame) */

int signal_zone_ok(const tof_frame_t *f, int i)
{
    uint8_t s = f->status[i];
    int16_t d = f->distance_mm[i];
    return (s == 5U || s == 6U || s == 9U) && d >= TOF_MIN_MM && d <= TOF_MAX_MM;
}

void signal_init(void)
{
    memset(sig_buf, 0, sizeof(sig_buf));
    memset(sig_ready, 0, sizeof(sig_ready));
    frames = 0;
    zones = 0;
}

int signal_push(const tof_frame_t *f)
{
    zones = 0;
    for (int i = 0; i < TOF_ZONES; i++) {
        zones += signal_zone_ok(f, i);
    }
    /* Déclenchement : on attend une cible avant de commencer un signal. */
    if (frames == 0 && zones < SIGNAL_MIN_ZONES) {
        return 0;
    }
    /* Rangement de la trame : une valeur par zone, 0..100. */
    float *dst = &sig_buf[frames * TOF_ZONES];
    for (int i = 0; i < TOF_ZONES; i++) {
        dst[i] = signal_zone_ok(f, i) ? 100.0f * (float)f->distance_mm[i] / (float)TOF_MAX_MM : 100.0f;
    }
    if (++frames < SIGNAL_FRAMES) {
        return 0;
    }
    memcpy(sig_ready, sig_buf, sizeof(sig_ready));
    frames = 0;
    return 1;
}

void signal_get(float out[SIGNAL_LEN])
{
    memcpy(out, sig_ready, sizeof(sig_ready));
}

int signal_busy(void)
{
    return frames > 0;
}

int signal_zones(void)
{
    return zones;
}
