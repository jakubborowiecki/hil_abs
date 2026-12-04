/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: regulator_ecu.c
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

#include "regulator_ecu.h"
#include "rtwtypes.h"
#include "regulator_ecu_private.h"
#include <math.h>
#include "rt_nonfinite.h"

/* Named constants for Chart: '<S1>/Chart' */
#define regulator_ecu_IN_Control       ((uint8_T)1U)
#define regulator_ecu_IN_L1_measure    ((uint8_T)2U)
#define regulator_ecu_IN_L2_measure    ((uint8_T)3U)
#define regulator_ecu_IN_L3_measure    ((uint8_T)4U)
#define regulator_ecu_lambda1          (0.6F)
#define regulator_ecu_lambda2          (0.5F)
#define regulator_ecu_lambda3          (0.1F)

/* Block signals (default storage) */
B_regulator_ecu_T regulator_ecu_B;

/* Block states (default storage) */
DW_regulator_ecu_T regulator_ecu_DW;

/* External inputs (root inport signals with default storage) */
ExtU_regulator_ecu_T regulator_ecu_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_regulator_ecu_T regulator_ecu_Y;

/* Real-time model */
static RT_MODEL_regulator_ecu_T regulator_ecu_M_;
RT_MODEL_regulator_ecu_T *const regulator_ecu_M = &regulator_ecu_M_;

/*
 * Output and update for atomic system:
 *    '<S1>/MATLAB Function'
 *    '<S1>/MATLAB Function1'
 */
void regulator_ecu_MATLABFunction(real32_T rtu_S, real_T rtu_phi, real32_T
  *rty_y)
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
 *    '<S1>/lambda_front'
 *    '<S1>/lambda_rear'
 */
void regulator_ecu_lambda_front(real32_T rtu_v, real32_T rtu_w, real_T rtu_r,
  real32_T *rty_lambda)
{
  *rty_lambda = 1.0F - rtu_w * (real32_T)rtu_r / rtu_v;
}

/* Model step function */
void regulator_ecu_step(void)
{
  real32_T C1;
  real32_T C2;
  real32_T C3;
  real32_T rtb_Switch;

  /* MATLAB Function: '<S1>/lambda_front' incorporates:
   *  Constant: '<Root>/Constant1'
   *  Constant: '<S1>/Constant'
   */
  regulator_ecu_lambda_front(regulator_ecu_ConstB.v_safe, 50.0F, 0.326,
    &rtb_Switch);

  /* DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn' */
  C2 = 0.01653F * regulator_ecu_DW.DiscreteTransferFcn_states;

  /* Chart: '<S1>/Chart' incorporates:
   *  DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn'
   */
  if (regulator_ecu_DW.temporalCounter_i1 < 511) {
    regulator_ecu_DW.temporalCounter_i1++;
  }

  if (regulator_ecu_DW.is_active_c7_regulator_ecu == 0) {
    regulator_ecu_DW.is_active_c7_regulator_ecu = 1U;
    regulator_ecu_DW.temporalCounter_i1 = 0U;
    regulator_ecu_DW.is_c7_regulator_ecu = regulator_ecu_IN_L1_measure;
    regulator_ecu_B.lambda_d = regulator_ecu_lambda1;
  } else {
    switch (regulator_ecu_DW.is_c7_regulator_ecu) {
     case regulator_ecu_IN_Control:
      break;

     case regulator_ecu_IN_L1_measure:
      if (regulator_ecu_DW.temporalCounter_i1 >= 410) {
        regulator_ecu_DW.temporalCounter_i1 = 0U;
        regulator_ecu_DW.is_c7_regulator_ecu = regulator_ecu_IN_L2_measure;
        regulator_ecu_DW.mu_1 = C2;
        regulator_ecu_B.lambda_d = regulator_ecu_lambda2;
      }
      break;

     case regulator_ecu_IN_L2_measure:
      if (regulator_ecu_DW.temporalCounter_i1 >= 410) {
        regulator_ecu_DW.temporalCounter_i1 = 0U;
        regulator_ecu_DW.is_c7_regulator_ecu = regulator_ecu_IN_L3_measure;
        regulator_ecu_DW.mu_2 = C2;
        regulator_ecu_B.lambda_d = regulator_ecu_lambda3;
      }
      break;

     default:
      /* case IN_L3_measure: */
      if (regulator_ecu_DW.temporalCounter_i1 >= 410) {
        regulator_ecu_DW.is_c7_regulator_ecu = regulator_ecu_IN_Control;
        C1 = (regulator_ecu_DW.mu_1 * regulator_ecu_lambda2 -
              regulator_ecu_DW.mu_2 * regulator_ecu_lambda1) / -0.100000024F;
        C3 = (regulator_ecu_DW.mu_1 - regulator_ecu_DW.mu_2) / -0.100000024F;
        C2 = logf(fmaxf(C1 / ((C1 - C2) - C3 * regulator_ecu_lambda3), 0.0001F))
          / regulator_ecu_lambda3;
        regulator_ecu_B.lambda_d = logf(fmaxf(C1 * C2 / C3, 0.0001F)) / C2;
      }
      break;
    }
  }

  /* End of Chart: '<S1>/Chart' */

  /* MATLAB Function: '<S1>/MATLAB Function' incorporates:
   *  Constant: '<S1>/Constant1'
   *  Sum: '<S1>/Add7'
   */
  regulator_ecu_MATLABFunction(rtb_Switch - regulator_ecu_B.lambda_d, 0.1,
    &rtb_Switch);

  /* Sum: '<S5>/Add9' incorporates:
   *  Constant: '<Root>/Constant'
   *  Constant: '<S5>/Constant14'
   *  Constant: '<S5>/Constant15'
   *  Constant: '<S5>/Constant16'
   *  Constant: '<S5>/Constant17'
   *  Product: '<S5>/Divide2'
   */
  regulator_ecu_Y.tb_f = (regulator_ecu_ConstB.Product12 -
    regulator_ecu_ConstB.Product13) - 2040.0F * rtb_Switch / 0.326F;

  /* Saturate: '<S5>/Saturation3' incorporates:
   *  Switch: '<S5>/Switch'
   */
  if (regulator_ecu_Y.tb_f > 8000.0F) {
    /* Sum: '<S5>/Add9' incorporates:
     *  Outport: '<Root>/tb_f'
     */
    regulator_ecu_Y.tb_f = 8000.0F;
  } else if (regulator_ecu_Y.tb_f < 0.0F) {
    /* Sum: '<S5>/Add9' incorporates:
     *  Outport: '<Root>/tb_f'
     */
    regulator_ecu_Y.tb_f = 0.0F;
  }

  /* End of Saturate: '<S5>/Saturation3' */

  /* MATLAB Function: '<S1>/lambda_rear' incorporates:
   *  Constant: '<Root>/Constant1'
   *  Constant: '<S1>/Constant3'
   */
  regulator_ecu_lambda_front(regulator_ecu_ConstB.v_safe, 50.0F, 0.326,
    &rtb_Switch);

  /* MATLAB Function: '<S1>/MATLAB Function1' incorporates:
   *  Constant: '<S1>/Constant2'
   *  Sum: '<S1>/Add1'
   */
  regulator_ecu_MATLABFunction(rtb_Switch - regulator_ecu_B.lambda_d, 0.1,
    &rtb_Switch);

  /* Sum: '<S8>/Add12' incorporates:
   *  Constant: '<Root>/Constant'
   *  Constant: '<S8>/Constant22'
   *  Constant: '<S8>/Constant23'
   *  Constant: '<S8>/Constant24'
   *  Constant: '<S8>/Constant25'
   *  Product: '<S8>/Divide4'
   */
  regulator_ecu_Y.tb_r = (regulator_ecu_ConstB.Product16 -
    regulator_ecu_ConstB.Product17) - 2040.0F * rtb_Switch / 0.326F;

  /* Saturate: '<S8>/Saturation2' */
  if (regulator_ecu_Y.tb_r > 8000.0F) {
    /* Sum: '<S8>/Add12' incorporates:
     *  Outport: '<Root>/tb_r'
     */
    regulator_ecu_Y.tb_r = 8000.0F;
  } else if (regulator_ecu_Y.tb_r < 0.0F) {
    /* Sum: '<S8>/Add12' incorporates:
     *  Outport: '<Root>/tb_r'
     */
    regulator_ecu_Y.tb_r = 0.0F;
  }

  /* End of Saturate: '<S8>/Saturation2' */

  /* Update for DiscreteTransferFcn: '<S1>/Discrete Transfer Fcn' */
  regulator_ecu_DW.DiscreteTransferFcn_states = 0.8F - -0.9835F *
    regulator_ecu_DW.DiscreteTransferFcn_states;
}

/* Model initialize function */
void regulator_ecu_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void regulator_ecu_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
