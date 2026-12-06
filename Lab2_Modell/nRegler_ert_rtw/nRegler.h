/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: nRegler.h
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

#ifndef nRegler_h_
#define nRegler_h_
#ifndef nRegler_COMMON_INCLUDES_
#define nRegler_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#endif                                 /* nRegler_COMMON_INCLUDES_ */

#include "nRegler_types.h"
#include <string.h>
#include <stddef.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   (rtmGetTPtr((rtm))[0])
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                ((rtm)->Timing.t)
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct
{
    real_T UnitDelay_DSTATE;           /* '<S1>/Unit Delay' */
    real_T I_states;                   /* '<S1>/I' */
    real_T I_tmp;                      /* '<S1>/I' */
}
DW_nRegler_T;

/* External inputs (root inport signals with default storage) */
typedef struct
{
    real_T Soll;                       /* '<Root>/Soll' */
    real_T Ist;                        /* '<Root>/Ist' */
}
ExtU_nRegler_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct
{
    real_T StellU;                     /* '<Root>/StellU' */
    real_T StellB;                     /* '<Root>/StellB' */
}
ExtY_nRegler_T;

/* Parameters (default storage) */
struct P_nRegler_T_
{
    real_T P_NumCoef;                  /* Expression: [kp]
                                        * Referenced by: '<S1>/P'
                                        */
    real_T P_DenCoef;                  /* Expression: [1]
                                        * Referenced by: '<S1>/P'
                                        */
    real_T P_InitialStates;            /* Expression: 0
                                        * Referenced by: '<S1>/P'
                                        */
    real_T UnitDelay_InitialCondition; /* Expression: 0
                                        * Referenced by: '<S1>/Unit Delay'
                                        */
    real_T u_Value;                    /* Expression: 0
                                        * Referenced by: '<S1>/0'
                                        */
    real_T Switch_Threshold;           /* Expression: 0
                                        * Referenced by: '<S1>/Switch'
                                        */
    real_T I_NumCoef[2];               /* Expression: [kp*T/Tn 0]
                                        * Referenced by: '<S1>/I'
                                        */
    real_T I_DenCoef[2];               /* Expression: [1 -1]
                                        * Referenced by: '<S1>/I'
                                        */
    real_T I_InitialStates;            /* Expression: 0
                                        * Referenced by: '<S1>/I'
                                        */
    real_T Saturation1_UpperSat;       /* Expression: 127.5
                                        * Referenced by: '<Root>/Saturation1'
                                        */
    real_T Saturation1_LowerSat;       /* Expression: -127.5
                                        * Referenced by: '<Root>/Saturation1'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_nRegler_T
{
    const char_T *errorStatus;
    RTWSolverInfo solverInfo;

    /*
     * Timing:
     * The following substructure contains information regarding
     * the timing information for the model.
     */
    struct
    {
        uint32_T clockTick0;
        time_T stepSize0;
        uint32_T clockTick1;
        SimTimeStep simTimeStep;
        time_T *t;
        time_T tArray[2];
    }
    Timing;
};

/* Block parameters (default storage) */
extern P_nRegler_T nRegler_P;

/* Block states (default storage) */
extern DW_nRegler_T nRegler_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_nRegler_T nRegler_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_nRegler_T nRegler_Y;

/* Model entry point functions */
extern void nRegler_initialize(void);
extern void nRegler_step(void);

/* Real-time Model object */
extern RT_MODEL_nRegler_T *const nRegler_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'nRegler'
 * '<S1>'   : 'nRegler/zPI_AWU1'
 */
#endif                                 /* nRegler_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
