/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: regulator_ecu.h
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

#ifndef regulator_ecu_h_
#define regulator_ecu_h_
#ifndef regulator_ecu_COMMON_INCLUDES_
#define regulator_ecu_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* regulator_ecu_COMMON_INCLUDES_ */

#include "regulator_ecu_types.h"
#include "rtGetNaN.h"
#include <stddef.h>
#include "MW_target_hardware_resources.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block signals (default storage) */
typedef struct {
  real32_T lambda_d;                   /* '<S1>/Chart' */
} B_regulator_ecu_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T DiscreteTransferFcn_states; /* '<S1>/Discrete Transfer Fcn' */
  real32_T mu_2;                       /* '<S1>/Chart' */
  real32_T mu_1;                       /* '<S1>/Chart' */
  uint16_T temporalCounter_i1;         /* '<S1>/Chart' */
  uint8_T is_active_c7_regulator_ecu;  /* '<S1>/Chart' */
  uint8_T is_c7_regulator_ecu;         /* '<S1>/Chart' */
} DW_regulator_ecu_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real32_T v_safe;               /* '<S1>/Saturation' */
  const real32_T Product10;            /* '<S5>/Product10' */
  const real32_T Product11;            /* '<S5>/Product11' */
  const real32_T Add10;                /* '<S5>/Add10' */
  const real32_T Divide1;              /* '<S5>/Divide1' */
  const real32_T Product12;            /* '<S5>/Product12' */
  const real32_T Product13;            /* '<S5>/Product13' */
  const real32_T Product14;            /* '<S8>/Product14' */
  const real32_T Product15;            /* '<S8>/Product15' */
  const real32_T Add11;                /* '<S8>/Add11' */
  const real32_T Divide3;              /* '<S8>/Divide3' */
  const real32_T Product16;            /* '<S8>/Product16' */
  const real32_T Product17;            /* '<S8>/Product17' */
} ConstB_regulator_ecu_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T car_acceleration;             /* '<Root>/car_acceleration' */
  real_T car_velocity;                 /* '<Root>/car_velocity' */
  real_T w_f;                          /* '<Root>/w_f' */
  real_T mu_f;                         /* '<Root>/mu_f' */
  real_T w_r;                          /* '<Root>/w_r' */
  real_T mu_r;                         /* '<Root>/mu_r' */
} ExtU_regulator_ecu_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real32_T tb_f;                       /* '<Root>/tb_f' */
  real32_T tb_r;                       /* '<Root>/tb_r' */
} ExtY_regulator_ecu_T;

/* Real-time Model Data Structure */
struct tag_RTM_regulator_ecu_T {
  const char_T * volatile errorStatus;
};

/* Block signals (default storage) */
extern B_regulator_ecu_T regulator_ecu_B;

/* Block states (default storage) */
extern DW_regulator_ecu_T regulator_ecu_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_regulator_ecu_T regulator_ecu_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_regulator_ecu_T regulator_ecu_Y;
extern const ConstB_regulator_ecu_T regulator_ecu_ConstB;/* constant block i/o */

/* Model entry point functions */
extern void regulator_ecu_initialize(void);
extern void regulator_ecu_step(void);
extern void regulator_ecu_terminate(void);

/* Real-time Model object */
extern RT_MODEL_regulator_ecu_T *const regulator_ecu_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<Root>/Scope' : Unused code path elimination
 */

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
 * '<Root>' : 'regulator_ecu'
 * '<S1>'   : 'regulator_ecu/regulator_mikro'
 * '<S2>'   : 'regulator_ecu/regulator_mikro/Chart'
 * '<S3>'   : 'regulator_ecu/regulator_mikro/MATLAB Function'
 * '<S4>'   : 'regulator_ecu/regulator_mikro/MATLAB Function1'
 * '<S5>'   : 'regulator_ecu/regulator_mikro/front'
 * '<S6>'   : 'regulator_ecu/regulator_mikro/lambda_front'
 * '<S7>'   : 'regulator_ecu/regulator_mikro/lambda_rear'
 * '<S8>'   : 'regulator_ecu/regulator_mikro/rear'
 * '<S9>'   : 'regulator_ecu/regulator_mikro/front/MATLAB Function'
 * '<S10>'  : 'regulator_ecu/regulator_mikro/rear/MATLAB Function'
 */
#endif                                 /* regulator_ecu_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
