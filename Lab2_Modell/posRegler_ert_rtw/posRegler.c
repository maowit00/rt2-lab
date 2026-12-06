/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: posRegler.c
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

#include "posRegler.h"
#include "rtwtypes.h"
#include <string.h>
#include "posRegler_private.h"

/* External inputs (root inport signals with default storage) */
ExtU_posRegler_T posRegler_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_posRegler_T posRegler_Y;

/* Real-time model */
static RT_MODEL_posRegler_T posRegler_M_;
RT_MODEL_posRegler_T *const posRegler_M = &posRegler_M_;

/* Model step function */
void posRegler_step(void)
{
    real_T rtb_Saturation2;

    /* DiscreteTransferFcn: '<S1>/P' incorporates:
     *  Inport: '<Root>/Ist'
     *  Inport: '<Root>/Soll'
     *  Sum: '<S1>/Differenz'
     */
    rtb_Saturation2 = (posRegler_U.Soll - posRegler_U.Ist) *
        posRegler_P.P_NumCoef / posRegler_P.P_DenCoef;

    /* Outport: '<Root>/StellU' */
    posRegler_Y.StellU = rtb_Saturation2;

    /* Saturate: '<Root>/Saturation2' */
    if (rtb_Saturation2 > posRegler_P.n_max)
    {
        /* Outport: '<Root>/StellB' */
        posRegler_Y.StellB = posRegler_P.n_max;
    }
    else if (rtb_Saturation2 < -posRegler_P.n_max)
    {
        /* Outport: '<Root>/StellB' */
        posRegler_Y.StellB = -posRegler_P.n_max;
    }
    else
    {
        /* Outport: '<Root>/StellB' */
        posRegler_Y.StellB = rtb_Saturation2;
    }

    /* End of Saturate: '<Root>/Saturation2' */

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     */
    posRegler_M->Timing.t[0] =
        ((time_T)(++posRegler_M->Timing.clockTick0)) *
        posRegler_M->Timing.stepSize0;

    {
        /* Update absolute timer for sample time: [0.001s, 0.0s] */
        /* The "clockTick1" counts the number of times the code of this task has
         * been executed. The resolution of this integer timer is 0.001, which is the step size
         * of the task. Size of "clockTick1" ensures timer will not overflow during the
         * application lifespan selected.
         */
        posRegler_M->Timing.clockTick1++;
    }
}

/* Model initialize function */
void posRegler_initialize(void)
{
    /* Registration code */

    /* initialize real-time model */
    (void) memset((void *)posRegler_M, 0,
                  sizeof(RT_MODEL_posRegler_T));

    {
        /* Setup solver object */
        rtsiSetSimTimeStepPtr(&posRegler_M->solverInfo,
                              &posRegler_M->Timing.simTimeStep);
        rtsiSetTPtr(&posRegler_M->solverInfo, &rtmGetTPtr(posRegler_M));
        rtsiSetStepSizePtr(&posRegler_M->solverInfo,
                           &posRegler_M->Timing.stepSize0);
        rtsiSetErrorStatusPtr(&posRegler_M->solverInfo, (&rtmGetErrorStatus
                               (posRegler_M)));
        rtsiSetRTModelPtr(&posRegler_M->solverInfo, posRegler_M);
    }

    rtsiSetSimTimeStep(&posRegler_M->solverInfo, MAJOR_TIME_STEP);
    rtsiSetIsMinorTimeStepWithModeChange(&posRegler_M->solverInfo, false);
    rtsiSetIsContModeFrozen(&posRegler_M->solverInfo, false);
    rtsiSetSolverName(&posRegler_M->solverInfo,"FixedStepDiscrete");
    rtmSetTPtr(posRegler_M, &posRegler_M->Timing.tArray[0]);
    posRegler_M->Timing.stepSize0 = 0.001;

    /* external inputs */
    (void)memset(&posRegler_U, 0, sizeof(ExtU_posRegler_T));

    /* external outputs */
    (void)memset(&posRegler_Y, 0, sizeof(ExtY_posRegler_T));
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
