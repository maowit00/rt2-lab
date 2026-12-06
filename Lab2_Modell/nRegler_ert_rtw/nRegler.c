/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: nRegler.c
 *
 * Code generated for Simulink model 'nRegler'.
 *
 * Model version                  : 16.1
 * Simulink Coder version         : 26.1 (R2026a) 20-Nov-2025
 * C/C++ source code generated on : Sun Dec  6 10:45:00 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-A (32-bit)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "nRegler.h"
#include "rtwtypes.h"
#include <string.h>
#include "nRegler_private.h"

/* Block states (default storage) */
DW_nRegler_T nRegler_DW;

/* External inputs (root inport signals with default storage) */
ExtU_nRegler_T nRegler_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_nRegler_T nRegler_Y;

/* Real-time model */
static RT_MODEL_nRegler_T nRegler_M_;
RT_MODEL_nRegler_T *const nRegler_M = &nRegler_M_;

/* Model step function */
void nRegler_step(void)
{
    /* local block i/o variables */
    real_T rtb_u;
    real_T Regeldifferenz;
    real_T rtb_P;
    real_T rtb_Saturation1;

    /* Sum: '<S1>/Regel- differenz' incorporates:
     *  Inport: '<Root>/Ist'
     *  Inport: '<Root>/Soll'
     */
    Regeldifferenz = nRegler_U.Soll - nRegler_U.Ist;

    /* DiscreteTransferFcn: '<S1>/P' */
    rtb_P = Regeldifferenz * nRegler_P.P_NumCoef / nRegler_P.P_DenCoef;

    /* UnitDelay: '<S1>/Unit Delay' */
    rtb_Saturation1 = nRegler_DW.UnitDelay_DSTATE;

    /* Switch: '<S1>/Switch' incorporates:
     *  Fcn: '<S1>/Fcn'
     */
    if ((real_T)((rtb_Saturation1 > 127.5) || (rtb_Saturation1 < -127.5)) * -2.0
        + 1.0 < nRegler_P.Switch_Threshold)
    {
        /* Switch: '<S1>/Switch' incorporates:
         *  Constant: '<S1>/0'
         */
        Regeldifferenz = nRegler_P.u_Value;
    }

    /* End of Switch: '<S1>/Switch' */

    /* DiscreteTransferFcn: '<S1>/I' */
    nRegler_DW.I_tmp = (Regeldifferenz - nRegler_P.I_DenCoef[1] *
                        nRegler_DW.I_states) / nRegler_P.I_DenCoef[0];

    /* Sum: '<S1>/.' incorporates:
     *  DiscreteTransferFcn: '<S1>/I'
     */
    rtb_u = (nRegler_P.I_NumCoef[0] * nRegler_DW.I_tmp + nRegler_P.I_NumCoef[1] *
             nRegler_DW.I_states) + rtb_P;

    /* Outport: '<Root>/StellU' */
    nRegler_Y.StellU = rtb_u;

    /* Saturate: '<Root>/Saturation1' */
    if (rtb_u > nRegler_P.Saturation1_UpperSat)
    {
        /* Outport: '<Root>/StellB' */
        nRegler_Y.StellB = nRegler_P.Saturation1_UpperSat;
    }
    else if (rtb_u < nRegler_P.Saturation1_LowerSat)
    {
        /* Outport: '<Root>/StellB' */
        nRegler_Y.StellB = nRegler_P.Saturation1_LowerSat;
    }
    else
    {
        /* Outport: '<Root>/StellB' */
        nRegler_Y.StellB = rtb_u;
    }

    /* End of Saturate: '<Root>/Saturation1' */

    /* Update for UnitDelay: '<S1>/Unit Delay' */
    nRegler_DW.UnitDelay_DSTATE = rtb_u;

    /* Update for DiscreteTransferFcn: '<S1>/I' */
    nRegler_DW.I_states = nRegler_DW.I_tmp;

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     */
    nRegler_M->Timing.t[0] =
        ((time_T)(++nRegler_M->Timing.clockTick0)) * nRegler_M->Timing.stepSize0;

    {
        /* Update absolute timer for sample time: [0.001s, 0.0s] */
        /* The "clockTick1" counts the number of times the code of this task has
         * been executed. The resolution of this integer timer is 0.001, which is the step size
         * of the task. Size of "clockTick1" ensures timer will not overflow during the
         * application lifespan selected.
         */
        nRegler_M->Timing.clockTick1++;
    }
}

/* Model initialize function */
void nRegler_initialize(void)
{
    /* Registration code */

    /* initialize real-time model */
    (void) memset((void *)nRegler_M, 0,
                  sizeof(RT_MODEL_nRegler_T));

    {
        /* Setup solver object */
        rtsiSetSimTimeStepPtr(&nRegler_M->solverInfo,
                              &nRegler_M->Timing.simTimeStep);
        rtsiSetTPtr(&nRegler_M->solverInfo, &rtmGetTPtr(nRegler_M));
        rtsiSetStepSizePtr(&nRegler_M->solverInfo, &nRegler_M->Timing.stepSize0);
        rtsiSetErrorStatusPtr(&nRegler_M->solverInfo, (&rtmGetErrorStatus
                               (nRegler_M)));
        rtsiSetRTModelPtr(&nRegler_M->solverInfo, nRegler_M);
    }

    rtsiSetSimTimeStep(&nRegler_M->solverInfo, MAJOR_TIME_STEP);
    rtsiSetIsMinorTimeStepWithModeChange(&nRegler_M->solverInfo, false);
    rtsiSetIsContModeFrozen(&nRegler_M->solverInfo, false);
    rtsiSetSolverName(&nRegler_M->solverInfo,"FixedStepDiscrete");
    rtmSetTPtr(nRegler_M, &nRegler_M->Timing.tArray[0]);
    nRegler_M->Timing.stepSize0 = 0.001;

    /* states (dwork) */
    (void) memset((void *)&nRegler_DW, 0,
                  sizeof(DW_nRegler_T));

    /* external inputs */
    (void)memset(&nRegler_U, 0, sizeof(ExtU_nRegler_T));

    /* external outputs */
    (void)memset(&nRegler_Y, 0, sizeof(ExtY_nRegler_T));

    /* InitializeConditions for UnitDelay: '<S1>/Unit Delay' */
    nRegler_DW.UnitDelay_DSTATE = nRegler_P.UnitDelay_InitialCondition;

    /* InitializeConditions for DiscreteTransferFcn: '<S1>/I' */
    nRegler_DW.I_states = nRegler_P.I_InitialStates;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
