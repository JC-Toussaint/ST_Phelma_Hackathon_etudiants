/**
 * signal.h - Construction du signal NanoEdge à partir des trames du capteur   ** À ADAPTER **
 *
 * C'est ici que chaque projet décide CE QUE VOIT L'IA. Par défaut (comme l'exemple ST) :
 * SIGNAL_FRAMES trames de distances consécutives, dès qu'une cible est dans la fenêtre.
 * Exemples d'adaptation (voir ../README.md, « Adapter le gabarit ») :
 *   - Pierre-Feuille-Ciseaux : garder seulement la main (fenêtre de profondeur), la recentrer ;
 *   - Sentinelle : toute la scène, en continu, sans déclenchement ;
 *   - Gestes : 4 grandeurs par trame (centre, distance, surface), un signal par passage de la main.
 *
 * Code portable (aucune dépendance au matériel) : testé sur PC par ../tests/test_host.c.
 */
#ifndef SIGNAL_H
#define SIGNAL_H

#include "tof_frame.h"

void signal_init(void);

/* Ajoute une trame. Retourne 1 quand un signal complet est prêt (à lire avec signal_get), 0 sinon.
 * Valeurs négatives (facultatives) : un passage a été rejeté ; app.c l'annonce sur l'UART
 * (-1 : trop bref, -2 : trop long). Le gabarit par défaut n'en renvoie jamais.            */
int signal_push(const tof_frame_t *f);

/* Copie le dernier signal prêt : SIGNAL_LEN valeurs, de préférence entre 0 et 100. */
void signal_get(float out[SIGNAL_LEN]);

/* 1 si un signal est en cours de construction (allume la LED LD2). */
int signal_busy(void);

/* Nombre de zones dans la fenêtre à la dernière trame (pour les messages d'attente). */
int signal_zones(void);

/* Outils pour vos propres signaux : mesure valide (statuts 5, 6, 9) et dans la fenêtre ? */
int signal_zone_ok(const tof_frame_t *f, int i);

#endif /* SIGNAL_H */
