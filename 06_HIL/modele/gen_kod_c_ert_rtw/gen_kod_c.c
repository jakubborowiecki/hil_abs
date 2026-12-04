/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: gen_kod_c.c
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

#include "gen_kod_c.h"
#include "rtwtypes.h"
#include "gen_kod_c_private.h"
#include <math.h>
#include "mw_cmsis.h"
#include "rt_nonfinite.h"

/* Named constants for Chart: '<S1>/Chart' */
#define gen_kod_c_IN_Control           ((uint8_T)1U)
#define gen_kod_c_IN_L1_measure        ((uint8_T)2U)
#define gen_kod_c_IN_L2_measure        ((uint8_T)3U)
#define gen_kod_c_IN_L3_measure        ((uint8_T)4U)
#define gen_kod_c_lambda1              (0.6F)
#define gen_kod_c_lambda2              (0.5F)
#define gen_kod_c_lambda3              (0.1F)

/* Block signals (default storage) */
B_gen_kod_c_T gen_kod_c_B;

/* Block states (default storage) */
DW_gen_kod_c_T gen_kod_c_DW;

/* External inputs (root inport signals with default storage) */
ExtU_gen_kod_c_T gen_kod_c_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_gen_kod_c_T gen_kod_c_Y;

/* Real-time model */
static RT_MODEL_gen_kod_c_T gen_kod_c_M_;
RT_MODEL_gen_kod_c_T *const gen_kod_c_M = &gen_kod_c_M_;

/*
 * System initialize for atomic system:
 *    '<S1>/Chart'
 *    '<S2>/Chart'
 */
void gen_kod_c_Chart_Init(real32_T *rty_lambda_d, real32_T *rty_C1, real32_T
  *rty_C3, real32_T *rty_C2)
{
  *rty_lambda_d = 0.0F;
  *rty_C1 = 0.0F;
  *rty_C3 = 0.0F;
  *rty_C2 = 0.0F;
}

/*
 * Output and update for atomic system:
 *    '<S1>/Chart'
 *    '<S2>/Chart'
 */
void gen_kod_c_Chart(real32_T rtu_mu_f, real32_T *rty_lambda_d, real32_T *rty_C1,
                     real32_T *rty_C3, real32_T *rty_C2, DW_Chart_gen_kod_c_T
                     *localDW)
{
  real32_T tmp;
  real32_T tmp_0;
  if (localDW->temporalCounter_i1 < 63) {
    localDW->temporalCounter_i1++;
  }

  /* Chart: '<S1>/Chart' */
  if (localDW->is_active_c7_gen_kod_c == 0) {
    localDW->is_active_c7_gen_kod_c = 1U;
    localDW->temporalCounter_i1 = 0U;
    localDW->is_c7_gen_kod_c = gen_kod_c_IN_L1_measure;
    *rty_lambda_d = gen_kod_c_lambda1;
  } else {
    switch (localDW->is_c7_gen_kod_c) {
     case gen_kod_c_IN_Control:
      break;

     case gen_kod_c_IN_L1_measure:
      if (localDW->temporalCounter_i1 >= 40) {
        localDW->temporalCounter_i1 = 0U;
        localDW->is_c7_gen_kod_c = gen_kod_c_IN_L2_measure;
        localDW->mu_1 = rtu_mu_f;
        *rty_lambda_d = gen_kod_c_lambda2;
      }
      break;

     case gen_kod_c_IN_L2_measure:
      if (localDW->temporalCounter_i1 >= 40) {
        localDW->temporalCounter_i1 = 0U;
        localDW->is_c7_gen_kod_c = gen_kod_c_IN_L3_measure;
        localDW->mu_2 = rtu_mu_f;
        *rty_lambda_d = gen_kod_c_lambda3;
      }
      break;

     default:
      /* case IN_L3_measure: */
      if (localDW->temporalCounter_i1 >= 40) {
        localDW->is_c7_gen_kod_c = gen_kod_c_IN_Control;
        *rty_C1 = (localDW->mu_1 * gen_kod_c_lambda2 - localDW->mu_2 *
                   gen_kod_c_lambda1) / -0.100000024F;
        *rty_C3 = (localDW->mu_1 - localDW->mu_2) / -0.100000024F;
        tmp = fmaxf(*rty_C1 / ((*rty_C1 - rtu_mu_f) - *rty_C3 *
          gen_kod_c_lambda3), 0.0001F);
        mw_arm_vlog_f32(&tmp, &tmp_0, 1U);
        *rty_C2 = tmp_0 / gen_kod_c_lambda3;
        tmp = fmaxf(*rty_C1 * *rty_C2 / *rty_C3, 0.0001F);
        mw_arm_vlog_f32(&tmp, &tmp_0, 1U);
        *rty_lambda_d = tmp_0 / *rty_C2;
      }
      break;
    }
  }

  /* End of Chart: '<S1>/Chart' */
}

/*
 * Output and update for atomic system:
 *    '<S1>/MATLAB Function'
 *    '<S1>/MATLAB Function1'
 *    '<S2>/MATLAB Function'
 *    '<S2>/MATLAB Function1'
 */
void gen_kod_c_MATLABFunction(real32_T rtu_S, real_T rtu_phi, real32_T *rty_y)
{
  if (fabsf(rtu_S) > rtu_phi) {
    *rty_y = rtu_S;
    if (rtIsNaNF(*rty_y)) {
      *rty_y = (rtNaNF);
    } else if (*rty_y < 0.0F) {
      *rty_y = -1.0F;
    } else {
      *rty_y = (real32_T)(*rty_y > 0.0F);
    }
  } else {
    *rty_y = rtu_S / (real32_T)rtu_phi;
  }
}

/*
 * Output and update for atomic system:
 *    '<S6>/MATLAB Function'
 *    '<S15>/MATLAB Function'
 */
void gen_kod_c_MATLABFunction_m(real32_T rtu_mu_f, real32_T rtu_g, real32_T
  rtu_m3, real32_T rtu_car_acceleration, real32_T rtu_Jf, real32_T rtu_Kp_low,
  real32_T rtu_R, real32_T rtu_w_f, real32_T rtu_m1, real32_T *rty_TB_F_fallback)
{
  *rty_TB_F_fallback = (rtu_mu_f * rtu_m1 * rtu_R * rtu_g - rtu_mu_f * rtu_m3 *
                        rtu_R * rtu_car_acceleration) + 2.0F * rtu_Jf *
    rtu_Kp_low * rtu_w_f;
}

/*
 * Output and update for atomic system:
 *    '<S1>/lambda_front'
 *    '<S1>/lambda_rear'
 *    '<S2>/lambda_front'
 *    '<S2>/lambda_rear'
 */
void gen_kod_c_lambda_front(real32_T rtu_v, real32_T rtu_w, real_T rtu_r,
  real32_T *rty_lambda)
{
  *rty_lambda = 1.0F - rtu_w * (real32_T)rtu_r / rtu_v;
}

/*
 * Output and update for atomic system:
 *    '<S9>/MATLAB Function'
 *    '<S18>/MATLAB Function'
 */
void gen_kod_c_MATLABFunction_a(real32_T rtu_mu_r, real32_T rtu_g, real32_T
  rtu_m3, real32_T rtu_car_acceleration, real32_T rtu_Jr, real32_T rtu_Kp_low,
  real32_T rtu_R, real32_T rtu_w_r, real32_T rtu_m2, real32_T *rty_TB_R_fallback)
{
  *rty_TB_R_fallback = (rtu_mu_r * rtu_m2 * rtu_R * rtu_g + rtu_mu_r * rtu_m3 *
                        rtu_R * rtu_car_acceleration) + 2.0F * rtu_Jr *
    rtu_Kp_low * rtu_w_r;
}

/* Model step function */
void gen_kod_c_step(void)
{
  real32_T C1_k;
  real32_T C2_c;
  real32_T C3_j;
  real32_T rtb_y;

  /* MATLAB Function: '<S1>/lambda_front' incorporates:
   *  Constant: '<Root>/Constant1'
   *  Constant: '<S1>/Constant'
   */
  gen_kod_c_lambda_front(gen_kod_c_ConstB.v_safe, 50.0F, 0.326, &rtb_y);

  /* Chart: '<S1>/Chart' incorporates:
   *  DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn'
   */
  gen_kod_c_Chart(0.01653F * gen_kod_c_DW.DiscreteTransferFcn_states,
                  &gen_kod_c_B.lambda_d_c, &C1_k, &C3_j, &C2_c,
                  &gen_kod_c_DW.sf_Chart);

  /* MATLAB Function: '<S1>/MATLAB Function' incorporates:
   *  Constant: '<S1>/Constant1'
   *  Sum: '<S1>/Add7'
   */
  gen_kod_c_MATLABFunction(rtb_y - gen_kod_c_B.lambda_d_c, 0.1, &rtb_y);

  /* Sum: '<S6>/Add9' incorporates:
   *  Constant: '<Root>/Constant'
   *  Constant: '<S6>/Constant14'
   *  Constant: '<S6>/Constant15'
   *  Constant: '<S6>/Constant16'
   *  Constant: '<S6>/Constant17'
   *  Product: '<S6>/Divide2'
   */
  gen_kod_c_Y.tb_f = (gen_kod_c_ConstB.Product12 - gen_kod_c_ConstB.Product13) -
    2040.0F * rtb_y / 0.326F;

  /* MATLAB Function: '<S6>/MATLAB Function' incorporates:
   *  Constant: '<Root>/Constant1'
   *  Constant: '<Root>/Constant2'
   *  Constant: '<Root>/Constant4'
   *  Constant: '<S6>/Constant'
   *  Constant: '<S6>/Constant1'
   *  Constant: '<S6>/Constant2'
   *  Constant: '<S6>/Constant3'
   *  Constant: '<S6>/Constant4'
   *  Constant: '<S6>/Constant5'
   */
  gen_kod_c_MATLABFunction_m(0.8F, 9.8F, 341.857605F, -8.0F, 1.7F, 700.0F,
    0.326F, 50.0F, 772.09491F, &rtb_y);

  /* Saturate: '<S6>/Saturation3' incorporates:
   *  Switch: '<S6>/Switch'
   */
  if (gen_kod_c_Y.tb_f > 8000.0F) {
    /* Sum: '<S6>/Add9' incorporates:
     *  Outport: '<Root>/tb_f'
     */
    gen_kod_c_Y.tb_f = 8000.0F;
  } else if (gen_kod_c_Y.tb_f < 0.0F) {
    /* Sum: '<S6>/Add9' incorporates:
     *  Outport: '<Root>/tb_f'
     */
    gen_kod_c_Y.tb_f = 0.0F;
  }

  /* End of Saturate: '<S6>/Saturation3' */

  /* MATLAB Function: '<S9>/MATLAB Function' incorporates:
   *  Constant: '<Root>/Constant1'
   *  Constant: '<Root>/Constant2'
   *  Constant: '<Root>/Constant4'
   *  Constant: '<S9>/Constant'
   *  Constant: '<S9>/Constant1'
   *  Constant: '<S9>/Constant2'
   *  Constant: '<S9>/Constant3'
   *  Constant: '<S9>/Constant4'
   *  Constant: '<S9>/Constant5'
   */
  gen_kod_c_MATLABFunction_a(0.8F, 9.8F, 341.857605F, -8.0F, 1.7F, 700.0F,
    0.326F, 50.0F, 727.90509F, &rtb_y);

  /* MATLAB Function: '<S1>/lambda_rear' incorporates:
   *  Constant: '<Root>/Constant1'
   *  Constant: '<S1>/Constant3'
   */
  gen_kod_c_lambda_front(gen_kod_c_ConstB.v_safe, 50.0F, 0.326, &rtb_y);

  /* MATLAB Function: '<S1>/MATLAB Function1' incorporates:
   *  Constant: '<S1>/Constant2'
   *  Sum: '<S1>/Add1'
   */
  gen_kod_c_MATLABFunction(rtb_y - gen_kod_c_B.lambda_d_c, 0.1, &rtb_y);

  /* Sum: '<S9>/Add12' incorporates:
   *  Constant: '<Root>/Constant'
   *  Constant: '<S9>/Constant22'
   *  Constant: '<S9>/Constant23'
   *  Constant: '<S9>/Constant24'
   *  Constant: '<S9>/Constant25'
   *  Product: '<S9>/Divide4'
   */
  gen_kod_c_Y.tb_r = (gen_kod_c_ConstB.Product16 - gen_kod_c_ConstB.Product17) -
    2040.0F * rtb_y / 0.326F;

  /* Saturate: '<S9>/Saturation2' */
  if (gen_kod_c_Y.tb_r > 8000.0F) {
    /* Sum: '<S9>/Add12' incorporates:
     *  Outport: '<Root>/tb_r'
     */
    gen_kod_c_Y.tb_r = 8000.0F;
  } else if (gen_kod_c_Y.tb_r < 0.0F) {
    /* Sum: '<S9>/Add12' incorporates:
     *  Outport: '<Root>/tb_r'
     */
    gen_kod_c_Y.tb_r = 0.0F;
  }

  /* End of Saturate: '<S9>/Saturation2' */

  /* Chart: '<S2>/Chart' incorporates:
   *  DiscreteTransferFcn: '<S2>/Discrete Transfer Fcn'
   */
  gen_kod_c_Chart(0.01653F * gen_kod_c_DW.DiscreteTransferFcn_states_p,
                  &gen_kod_c_B.lambda_d, &rtb_y, &C1_k, &C3_j,
                  &gen_kod_c_DW.sf_Chart_p);

  /* MATLAB Function: '<S2>/lambda_front' incorporates:
   *  Constant: '<Root>/Constant5'
   *  Constant: '<S2>/Constant'
   */
  gen_kod_c_lambda_front(gen_kod_c_ConstB.v_safe_k, 50.0F, 0.326, &rtb_y);

  /* MATLAB Function: '<S2>/MATLAB Function' incorporates:
   *  Constant: '<S2>/Constant1'
   *  Sum: '<S2>/Add7'
   */
  gen_kod_c_MATLABFunction(rtb_y - gen_kod_c_B.lambda_d, 0.1, &rtb_y);

  /* Sum: '<S15>/Add9' incorporates:
   *  Constant: '<Root>/Constant3'
   *  Constant: '<S15>/Constant14'
   *  Constant: '<S15>/Constant15'
   *  Constant: '<S15>/Constant16'
   *  Constant: '<S15>/Constant17'
   *  Product: '<S15>/Divide2'
   */
  gen_kod_c_Y.tb_f1 = (gen_kod_c_ConstB.Product12_g -
                       gen_kod_c_ConstB.Product13_a) - 2040.0F * rtb_y / 0.326F;

  /* MATLAB Function: '<S15>/MATLAB Function' incorporates:
   *  Constant: '<Root>/Constant5'
   *  Constant: '<Root>/Constant6'
   *  Constant: '<Root>/Constant7'
   *  Constant: '<S15>/Constant'
   *  Constant: '<S15>/Constant1'
   *  Constant: '<S15>/Constant2'
   *  Constant: '<S15>/Constant3'
   *  Constant: '<S15>/Constant4'
   *  Constant: '<S15>/Constant5'
   */
  gen_kod_c_MATLABFunction_m(0.8F, 9.8F, 341.857605F, -8.0F, 1.7F, 700.0F,
    0.326F, 50.0F, 772.09491F, &rtb_y);

  /* Saturate: '<S15>/Saturation3' incorporates:
   *  Switch: '<S15>/Switch'
   */
  if (gen_kod_c_Y.tb_f1 > 8000.0F) {
    /* Sum: '<S15>/Add9' incorporates:
     *  Outport: '<Root>/tb_f1'
     */
    gen_kod_c_Y.tb_f1 = 8000.0F;
  } else if (gen_kod_c_Y.tb_f1 < 0.0F) {
    /* Sum: '<S15>/Add9' incorporates:
     *  Outport: '<Root>/tb_f1'
     */
    gen_kod_c_Y.tb_f1 = 0.0F;
  }

  /* End of Saturate: '<S15>/Saturation3' */

  /* MATLAB Function: '<S18>/MATLAB Function' incorporates:
   *  Constant: '<Root>/Constant5'
   *  Constant: '<Root>/Constant6'
   *  Constant: '<Root>/Constant7'
   *  Constant: '<S18>/Constant'
   *  Constant: '<S18>/Constant1'
   *  Constant: '<S18>/Constant2'
   *  Constant: '<S18>/Constant3'
   *  Constant: '<S18>/Constant4'
   *  Constant: '<S18>/Constant5'
   */
  gen_kod_c_MATLABFunction_a(0.8F, 9.8F, 341.857605F, -8.0F, 1.7F, 700.0F,
    0.326F, 50.0F, 727.90509F, &rtb_y);

  /* MATLAB Function: '<S2>/lambda_rear' incorporates:
   *  Constant: '<Root>/Constant5'
   *  Constant: '<S2>/Constant3'
   */
  gen_kod_c_lambda_front(gen_kod_c_ConstB.v_safe_k, 50.0F, 0.326, &rtb_y);

  /* MATLAB Function: '<S2>/MATLAB Function1' incorporates:
   *  Constant: '<S2>/Constant2'
   *  Sum: '<S2>/Add1'
   */
  gen_kod_c_MATLABFunction(rtb_y - gen_kod_c_B.lambda_d, 0.1, &rtb_y);

  /* Sum: '<S18>/Add12' incorporates:
   *  Constant: '<Root>/Constant3'
   *  Constant: '<S18>/Constant22'
   *  Constant: '<S18>/Constant23'
   *  Constant: '<S18>/Constant24'
   *  Constant: '<S18>/Constant25'
   *  Product: '<S18>/Divide4'
   */
  gen_kod_c_Y.tb_r1 = (gen_kod_c_ConstB.Product16_i -
                       gen_kod_c_ConstB.Product17_f) - 2040.0F * rtb_y / 0.326F;

  /* Saturate: '<S18>/Saturation2' */
  if (gen_kod_c_Y.tb_r1 > 8000.0F) {
    /* Sum: '<S18>/Add12' incorporates:
     *  Outport: '<Root>/tb_r1'
     */
    gen_kod_c_Y.tb_r1 = 8000.0F;
  } else if (gen_kod_c_Y.tb_r1 < 0.0F) {
    /* Sum: '<S18>/Add12' incorporates:
     *  Outport: '<Root>/tb_r1'
     */
    gen_kod_c_Y.tb_r1 = 0.0F;
  }

  /* End of Saturate: '<S18>/Saturation2' */

  /* Update for DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn' */
  gen_kod_c_DW.DiscreteTransferFcn_states = 0.8F - -0.9835F *
    gen_kod_c_DW.DiscreteTransferFcn_states;

  /* Update for DiscreteTransferFcn: '<S2>/Discrete Transfer Fcn' */
  gen_kod_c_DW.DiscreteTransferFcn_states_p = 0.8F - -0.9835F *
    gen_kod_c_DW.DiscreteTransferFcn_states_p;
}

/* Model initialize function */
void gen_kod_c_initialize(void)
{
  {
    real32_T C1_k;
    real32_T C2_c;
    real32_T C3_j;

    /* SystemInitialize for Chart: '<S1>/Chart' */
    gen_kod_c_Chart_Init(&gen_kod_c_B.lambda_d_c, &C1_k, &C3_j, &C2_c);

    /* SystemInitialize for Chart: '<S2>/Chart' */
    gen_kod_c_Chart_Init(&gen_kod_c_B.lambda_d, &C1_k, &C3_j, &C2_c);
  }
}

/* Model terminate function */
void gen_kod_c_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
