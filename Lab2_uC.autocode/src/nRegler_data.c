/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: nRegler_data.c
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

/* Block parameters (default storage) */
P_nRegler_T nRegler_P =
{
    /* Expression: [kp]
     * Referenced by: '<S1>/P'
     */
    0.075,

    /* Expression: [1]
     * Referenced by: '<S1>/P'
     */
    1.0,

    /* Expression: 0
     * Referenced by: '<S1>/P'
     */
    0.0,

    /* Expression: 0
     * Referenced by: '<S1>/Unit Delay'
     */
    0.0,

    /* Expression: 0
     * Referenced by: '<S1>/0'
     */
    0.0,

    /* Expression: 0
     * Referenced by: '<S1>/Switch'
     */
    0.0,

    /* Expression: [kp*T/Tn 0]
     * Referenced by: '<S1>/I'
     */
    {
        0.0014677103718199608, 0.0
    },

    /* Expression: [1 -1]
     * Referenced by: '<S1>/I'
     */
    {
        1.0, -1.0
    },

    /* Expression: 0
     * Referenced by: '<S1>/I'
     */
    0.0,

    /* Expression: 127.5
     * Referenced by: '<Root>/Saturation1'
     */
    127.5,

    /* Expression: -127.5
     * Referenced by: '<Root>/Saturation1'
     */
    -127.5
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
