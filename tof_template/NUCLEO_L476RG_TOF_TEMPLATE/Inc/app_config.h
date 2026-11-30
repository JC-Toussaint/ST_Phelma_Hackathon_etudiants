/**
 * app_config.h - Configuration du gabarit ToF (VL53L5CX 8x8 + NanoEdge AI)
 *
 * Cible : NUCLEO-L476RG + X-NUCLEO-53L5A1 (capteur central)
 *
 * Les réglages marqués (*) existent aussi dans X-CUBE-TOF1/App/app_x-cube-tof1.c
 * (MIN_THRESHOLD, MAX_THRESHOLD, SUCCESSIVE_MATRIX, AXES) : les modifier des deux côtés,
 * sinon un #error dit lequel. NEAI_BUFFER_SIZE y vaut SIGNAL_LEN.
 */
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* ------------------------------------------------------------------------- */
/* Mode de fonctionnement                                                    */
/* ------------------------------------------------------------------------- */
#define APP_MODE_DATALOG   0   /* Collecte : un signal = une ligne CSV, pour NanoEdge AI Studio      */
#define APP_MODE_NANOEDGE  1   /* Reconnaissance par la librairie NanoEdge générée                    */

#ifndef APP_MODE
#define APP_MODE           APP_MODE_DATALOG
#endif
#if (APP_MODE != APP_MODE_DATALOG) && (APP_MODE != APP_MODE_NANOEDGE)
#error APP_MODE doit valoir 0 (collecte) ou 1 (NanoEdge)
#endif

/* ------------------------------------------------------------------------- */
/* Capteur                                                                   */
/* ------------------------------------------------------------------------- */
#define TOF_GRID           8                      /* 8x8 zones                                  */
#define TOF_ZONES          (TOF_GRID * TOF_GRID)  /* 64                                         */
#define TOF_FREQ_HZ        15                     /* (*) max en 8x8                             */
#define TOF_TARGET_CLOSEST 0                      /* 1 = la cible la plus proche (une main) ;
                                                     0 = la plus forte (défaut du capteur, comme ST) */
#define TOF_MIN_MM         40                     /* (*) MIN_THRESHOLD : en dessous, ignoré      */
#define TOF_MAX_MM         400                    /* (*) MAX_THRESHOLD : au-delà, c'est le fond  */

/* Liaison série : USART2 (port COM virtuel du ST-LINK), 115200 bauds, comme main.c (projet ST). */
#define APP_UART_BAUD      115200

/* ------------------------------------------------------------------------- */
/* Signal envoyé à NanoEdge (src/signal.c)                                   */
/* ------------------------------------------------------------------------- */
/* Par défaut, comme l'exemple ST : SIGNAL_FRAMES trames 8x8 consécutives de distances,
 * dès que SIGNAL_MIN_ZONES zones voient une cible entre TOF_MIN_MM et TOF_MAX_MM.
 * Une valeur = distance x 100 / TOF_MAX_MM (0..100) ; 100 = rien dans la fenêtre (fond).
 * Si votre signal n'est pas une pile de trames (par exemple 32 instants x 4 grandeurs),
 * donnez directement sa taille à SIGNAL_LEN et le nombre de grandeurs à SIGNAL_AXES.       */
#define SIGNAL_FRAMES      8                      /* (*) SUCCESSIVE_MATRIX                       */
#define SIGNAL_AXES        1                      /* (*) AXES : 1 = distances                    */
#define SIGNAL_LEN         (SIGNAL_FRAMES * TOF_ZONES * SIGNAL_AXES)   /* 512 valeurs               */
#define SIGNAL_MIN_ZONES   3                      /* zones dans la fenêtre pour déclencher       */

/* ------------------------------------------------------------------------- */
/* Décision (src/decision.c)                                                 */
/* ------------------------------------------------------------------------- */
#define DECISION_MIN_CONFIDENCE 0.60f             /* en dessous : « pas reconnu »                */

#endif /* APP_CONFIG_H */
