/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: regulator_ecu_private.h
 *
 * Code generated for Simulink model 'regulator_ecu'.
 *
 * Model version                  : 1.7
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Sat Oct 17 22:11:14 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef regulator_ecu_private_h_
#define regulator_ecu_private_h_
#include "rtwtypes.h"
#include "regulator_ecu_types.h"
#include "regulator_ecu.h"

extern void regulator_ecu_MATLABFunction(real32_T rtu_S, real_T rtu_phi,
  real32_T *rty_y);
extern void regulator_ecu_lambda_front(real32_T rtu_v, real32_T rtu_w, real_T
  rtu_r, real32_T *rty_lambda);

#endif                                 /* regulator_ecu_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
