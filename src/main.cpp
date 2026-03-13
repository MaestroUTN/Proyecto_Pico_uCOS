#include <stdio.h>
#include "pico/stdlib.h"
#include "cpu.h"
#include "lib_mem.h"
#include "os.h"

// --- Configuración de la Tarea de Inicio ---
OS_TCB   AppTaskStartTCB;
CPU_STK  AppTaskStartStk[128];

void AppTaskStart(void *p_arg) {
    OS_ERR err;
    (void)p_arg;

    // Inicializa el Tick del Sistema (necesario para retardos y tiempos)
    OS_CPU_SysTickInitFreq(SystemCoreClock); 

    printf("uC/OS-III iniciado correctamente en Raspberry Pi Pico\n");

    while (DEF_ON) {
        // Mensaje de prueba constante
        printf("Sistema operativo en ejecucion...\n");
        
        // Retardo de uC/OS-III (500ms)
        OSTimeDlyHMSM(0, 0, 0, 500, OS_OPT_TIME_HMSM_STRICT, &err);
    }
}

int main() {
    OS_ERR err;

    // Inicialización de hardware de la Pico
    stdio_init_all();

    // 1. Inicializar el Kernel
    OSInit(&err);

    if (err != OS_ERR_NONE) {
        while(1); // Error crítico en inicialización
    }

    // 2. Crear la tarea principal
    OSTaskCreate(&AppTaskStartTCB,
                 (CPU_CHAR *)"App Task Start",
                 AppTaskStart,
                 0,
                 5, // Prioridad
                 &AppTaskStartStk[0],
                 AppTaskStartStk[128 / 10],
                 128,
                 0, 0, 0,
                 (OS_OPT_TASK_STK_CHK | OS_OPT_TASK_STK_CLR),
                 &err);

    // 3. Iniciar el Multitasking
    OSStart(&err);

    return 0;
}
