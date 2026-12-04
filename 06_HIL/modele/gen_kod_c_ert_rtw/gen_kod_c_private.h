/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: gen_kod_c_private.h
 *
 * Code generated for Simulink model 'gen_kod_c'.
 *
 * Model version                  : 1.20
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Sat Oct 17 22:12:30 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef gen_kod_c_private_h_
#define gen_kod_c_private_h_
#include "rtwtypes.h"
#include "gen_kod_c.h"
#include "gen_kod_c_types.h"

extern void gen_kod_c_Chart_Init(real32_T *rty_lambda_d, real32_T *rty_C1,
  real32_T *rty_C3, real32_T *rty_C2);
extern void gen_kod_c_Chart(real32_T rtu_mu_f, real32_T *rty_lambda_d, real32_T *
  rty_C1, real32_T *rty_C3, real32_T *rty_C2, DW_Chart_gen_kod_c_T *localDW);
extern void gen_kod_c_MATLABFunction(real32_T rtu_S, real_T rtu_phi, real32_T
  *rty_y);
extern void gen_kod_c_MATLABFunction_m(real32_T rtu_mu_f, real32_T rtu_g,
  real32_T rtu_m3, real32_T rtu_car_acceleration, real32_T rtu_Jf, real32_T
  rtu_Kp_low, real32_T rtu_R, real32_T rtu_w_f, real32_T rtu_m1, real32_T
  *rty_TB_F_fallback);
extern void gen_kod_c_lambda_front(real32_T rtu_v, real32_T rtu_w, real_T rtu_r,
  real32_T *rty_lambda);
extern void gen_kod_c_MATLABFunction_a(real32_T rtu_mu_r, real32_T rtu_g,
  real32_T rtu_m3, real32_T rtu_car_acceleration, real32_T rtu_Jr, real32_T
  rtu_Kp_low, real32_T rtu_R, real32_T rtu_w_r, real32_T rtu_m2, real32_T
  *rty_TB_R_fallback);

#endif                                 /* gen_kod_c_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
