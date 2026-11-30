/**
 * decision.c - Ce que fait la carte d'un résultat NanoEdge (voir decision.h)   ** À ADAPTER **
 *
 * Par défaut :
 *   RESULTAT pierre 87%   (pierre 87% feuille 10% ciseaux 3%)
 *   RESULTAT ? pas reconnu (feuille 45%)   (…)           sous DECISION_MIN_CONFIDENCE
 * Le format « RESULTAT nom N% » est lu par l'outil générique ST_Phelma_Hackathon_tools.
 */
#include "decision.h"
#include "app_config.h"
#include "main.h"
#include "tof_ai.h"
#include "uart_io.h"

static uint32_t led_until;       /* fin de l'éclair de la LED */
static uint32_t now_ms;

void decision_init(void)
{
    uart_puts("# Classes de la librairie :");
    for (int k = 0; k < tof_ai_class_count(); k++) {
        uart_puts(" ");
        uart_puts(tof_ai_class_name(k));
    }
    uart_puts("\r\n");
}

void decision_on_result(int best, const float *probs, int n)
{
    if (best < 0) {
        uart_puts("# Erreur de classification NanoEdge\r\n");
        return;
    }
    uart_puts("RESULTAT ");
    if (probs[best] < DECISION_MIN_CONFIDENCE) {
        uart_puts("? pas reconnu (");
        uart_puts(tof_ai_class_name(best));
        uart_puts(" ");
        uart_put_pct(probs[best]);
        uart_puts(")");
    } else {
        uart_puts(tof_ai_class_name(best));
        uart_puts(" ");
        uart_put_pct(probs[best]);
        led_until = now_ms + 300u;
        HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);
    }
    uart_puts("   (");
    for (int k = 0; k < n; k++) {
        uart_puts(k ? " " : "");
        uart_puts(tof_ai_class_name(k));
        uart_puts(" ");
        uart_put_pct(probs[k]);
    }
    uart_puts(")\r\n");
}

void decision_on_frame(const tof_frame_t *f)
{
    (void)f;                     /* rien par défaut */
}

void decision_loop(uint32_t now)
{
    now_ms = now;
    if (led_until && (int32_t)(now - led_until) >= 0) {
        led_until = 0u;
        HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
    }
}

void decision_on_key(int c)
{
    if (c == 'h' || c == 'B') {
        uart_puts("# Gabarit ToF : un geste devant le capteur -> une ligne RESULTAT\r\n");
    }
}
