/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: ert_main.c
 *
 * Code generated for Simulink model 'posRegler'.
 *
 * Model version                  : 16.1
 * Simulink Coder version         : 26.1 (R2026a) 20-Nov-2025
 * C/C++ source code generated on : Sun Dec  6 10:45:29 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-A (32-bit)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include <stdio.h>
#include <stdlib.h>
#include "posRegler.h"
#include "posRegler_private.h"
#include "rtwtypes.h"
#include "limits.h"
#include "MW_raspi_init.h"
#include "linuxTimeLogger.h"
#include "MW_Pyserver_control.h"
#include "linuxinitialize.h"
#define UNUSED(x)                      x = x
#define NAMELEN                        16

/* Function prototype declaration*/
void exitFcn(int sig);
void *terminateTask(void *arg);
void *baseRateTask(void *arg);
void *subrateTask(void *arg);
volatile boolean_T stopRequested = false;
volatile boolean_T runModel = true;
sem_t stopSem;
sem_t baserateTaskSem;
pthread_t schedulerThread;
pthread_t baseRateThread;
void *threadJoinStatus;
int terminatingmodel = 0;
void *baseRateTask(void *arg)
{
    runModel = (rtmGetErrorStatus(posRegler_M) == (NULL));
    while (runModel)
    {
        sem_wait(&baserateTaskSem);
        posRegler_step();

        /* Get model outputs here */
        stopRequested = !((rtmGetErrorStatus(posRegler_M) == (NULL)));
    }

    runModel = 0;
    terminateTask(arg);
    pthread_exit((void *)0);
    return NULL;
}

void exitFcn(int sig)
{
    UNUSED(sig);
    rtmSetErrorStatus(posRegler_M, "stopping the model");
    runModel = 0;
}

void *terminateTask(void *arg)
{
    UNUSED(arg);
    terminatingmodel = 1;

    {
        runModel = 0;
    }

    MW_killPyserver();
    mwRaspiTerminate();
    sem_post(&stopSem);
    return NULL;
}

int main(int argc, char **argv)
{
    UNUSED(argc);
    UNUSED(argv);
    mwRaspiInit();
    MW_launchPyserver();
    rtmSetErrorStatus(posRegler_M, 0);

    /* Unused arguments */
    (void)(argc);
    (void)(argv);

    /* Initialize model */
    posRegler_initialize();

    /* Call RTOS Initialization function */
    myRTOSInit(0.001, 0);

    /* Wait for stop semaphore */
    sem_wait(&stopSem);

#if (MW_NUMBER_TIMER_DRIVEN_TASKS > 0)

    {
        int i;
        for (i=0; i < MW_NUMBER_TIMER_DRIVEN_TASKS; i++)
        {
            CHECK_STATUS(sem_destroy(&timerTaskSem[i]), 0, "sem_destroy");
        }
    }

#endif

    return 0;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
