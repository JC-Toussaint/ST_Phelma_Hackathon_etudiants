/**
 * imu_sensor.c - LSM6DSL de la X-NUCLEO-IKS01A2, par le BSP de ST (X-CUBE-MEMS1 9.6.0) (voir imu_sensor.h)
 *
 * INTERROGATION (code de la baguette) : on interroge le bit « donnée prête » (DRDY) du gyroscope ; à chaque
 * nouvel échantillon, on lit le gyroscope et l'accéléromètre, qui tournent à la même cadence. Rien n'est
 * mis en mémoire par le capteur : un échantillon pas lu à temps est perdu.
 * La lecture par FIFO (IMU_READ_FIFO 1) n'existe que dans le projet IKS01A3 : la FIFO du LSM6DSL ne
 * fonctionne pas comme celle du LSM6DSO.
 */
#include "imu_sensor.h"
#include "iks01a2_motion_sensors.h"
#include "iks01a2_motion_sensors_ex.h"

#if IMU_READ_FIFO
#error "La lecture par FIFO (IMU_READ_FIFO 1) n'existe que pour la carte IKS01A3 (projet NUCLEO_L476RG_IKS01A3_TEMPLATE)"
#endif

#define IMU  IKS01A2_LSM6DSL_0

const char *const imu_name = "LSM6DSL";
const char *const imu_board = "X-NUCLEO-IKS01A2";

int imu_init(void)
{
    if (IKS01A2_MOTION_SENSOR_Init(IMU, MOTION_ACCELERO | MOTION_GYRO) != BSP_ERROR_NONE) return -1;
    /* Init laisse le capteur éteint : régler cadence et pleine échelle, puis l'activer. */
    if (IKS01A2_MOTION_SENSOR_SetOutputDataRate(IMU, MOTION_ACCELERO, (float)IMU_ODR_HZ) != BSP_ERROR_NONE) return -2;
    if (IKS01A2_MOTION_SENSOR_SetOutputDataRate(IMU, MOTION_GYRO, (float)IMU_ODR_HZ) != BSP_ERROR_NONE) return -3;
    if (IKS01A2_MOTION_SENSOR_SetFullScale(IMU, MOTION_ACCELERO, IMU_ACC_FS_G) != BSP_ERROR_NONE) return -4;
    if (IKS01A2_MOTION_SENSOR_SetFullScale(IMU, MOTION_GYRO, IMU_GYRO_FS_DPS) != BSP_ERROR_NONE) return -5;
    if (IKS01A2_MOTION_SENSOR_Enable(IMU, MOTION_ACCELERO) != BSP_ERROR_NONE) return -6;
    if (IKS01A2_MOTION_SENSOR_Enable(IMU, MOTION_GYRO) != BSP_ERROR_NONE) return -7;
    return 0;
}

int imu_read(imu_sample_t *buf, int max)
{
    uint8_t ready = 0;
    IKS01A2_MOTION_SENSOR_Axes_t a, g;

    if (max < 1) return 0;
    if (IKS01A2_MOTION_SENSOR_Get_DRDY_Status(IMU, MOTION_GYRO, &ready) != BSP_ERROR_NONE) return -1;
    if (!ready) return 0;
    if (IKS01A2_MOTION_SENSOR_GetAxes(IMU, MOTION_GYRO, &g) != BSP_ERROR_NONE) return -1;       /* mdps */
    if (IKS01A2_MOTION_SENSOR_GetAxes(IMU, MOTION_ACCELERO, &a) != BSP_ERROR_NONE) return -1;   /* mg   */
    buf->ax = a.x; buf->ay = a.y; buf->az = a.z;
    buf->gx = g.x; buf->gy = g.y; buf->gz = g.z;
    return 1;
}

int imu_flush(void)
{
    return 0;                            /* rien n'est gardé en mémoire */
}

int imu_overrun(void)
{
    return 0;
}
