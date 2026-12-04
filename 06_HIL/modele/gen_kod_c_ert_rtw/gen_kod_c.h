/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: gen_kod_c.h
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

#ifndef gen_kod_c_h_
#define gen_kod_c_h_
#ifndef gen_kod_c_COMMON_INCLUDES_
#define gen_kod_c_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* gen_kod_c_COMMON_INCLUDES_ */

#include "gen_kod_c_types.h"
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

/* Block states (default storage) for system '<S1>/Chart' */
typedef struct {
  real32_T mu_2;                       /* '<S1>/Chart' */
  real32_T mu_1;                       /* '<S1>/Chart' */
  uint8_T is_active_c7_gen_kod_c;      /* '<S1>/Chart' */
  uint8_T is_c7_gen_kod_c;             /* '<S1>/Chart' */
  uint8_T temporalCounter_i1;          /* '<S1>/Chart' */
} DW_Chart_gen_kod_c_T;

/* Block signals (default storage) */
typedef struct {
  real32_T lambda_d;                   /* '<S2>/Chart' */
  real32_T lambda_d_c;                 /* '<S1>/Chart' */
} B_gen_kod_c_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T DiscreteTransferFcn_states; /* '<S1>/Discrete Transfer Fcn' */
  real32_T DiscreteTransferFcn_states_p;/* '<S2>/Discrete Transfer Fcn' */
  DW_Chart_gen_kod_c_T sf_Chart_p;     /* '<S2>/Chart' */
  DW_Chart_gen_kod_c_T sf_Chart;       /* '<S1>/Chart' */
} DW_gen_kod_c_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real32_T v_safe;               /* '<S1>/Saturation' */
  const real32_T Product10;            /* '<S6>/Product10' */
  const real32_T Product11;            /* '<S6>/Product11' */
  const real32_T Add10;                /* '<S6>/Add10' */
  const real32_T Divide1;              /* '<S6>/Divide1' */
  const real32_T Product12;            /* '<S6>/Product12' */
  const real32_T Product13;            /* '<S6>/Product13' */
  const real32_T Product14;            /* '<S9>/Product14' */
  const real32_T Product15;            /* '<S9>/Product15' */
  const real32_T Add11;                /* '<S9>/Add11' */
  const real32_T Divide3;              /* '<S9>/Divide3' */
  const real32_T Product16;            /* '<S9>/Product16' */
  const real32_T Product17;            /* '<S9>/Product17' */
  const real32_T v_safe_k;             /* '<S2>/Saturation' */
  const real32_T Product10_c;          /* '<S15>/Product10' */
  const real32_T Product11_p;          /* '<S15>/Product11' */
  const real32_T Add10_f;              /* '<S15>/Add10' */
  const real32_T Divide1_b;            /* '<S15>/Divide1' */
  const real32_T Product12_g;          /* '<S15>/Product12' */
  const real32_T Product13_a;          /* '<S15>/Product13' */
  const real32_T Product14_o;          /* '<S18>/Product14' */
  const real32_T Product15_g;          /* '<S18>/Product15' */
  const real32_T Add11_o;              /* '<S18>/Add11' */
  const real32_T Divide3_i;            /* '<S18>/Divide3' */
  const real32_T Product16_i;          /* '<S18>/Product16' */
  const real32_T Product17_f;          /* '<S18>/Product17' */
} ConstB_gen_kod_c_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T car_acceleration;             /* '<Root>/car_acceleration' */
  real_T car_velocity;                 /* '<Root>/car_velocity' */
  real_T w_f;                          /* '<Root>/w_f' */
  real_T mu_f;                         /* '<Root>/mu_f' */
  real_T w_r;                          /* '<Root>/w_r' */
  real_T mu_r;                         /* '<Root>/mu_r' */
  real_T car_acceleration1;            /* '<Root>/car_acceleration1' */
  real_T car_velocity1;                /* '<Root>/car_velocity1' */
  real_T w_f1;                         /* '<Root>/w_f1' */
  real_T mu_f1;                        /* '<Root>/mu_f1' */
  real_T w_r1;                         /* '<Root>/w_r1' */
  real_T mu_r1;                        /* '<Root>/mu_r1' */
} ExtU_gen_kod_c_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real32_T tb_f;                       /* '<Root>/tb_f' */
  real32_T tb_r;                       /* '<Root>/tb_r' */
  real32_T tb_f1;                      /* '<Root>/tb_f1' */
  real32_T tb_r1;                      /* '<Root>/tb_r1' */
} ExtY_gen_kod_c_T;

/* Real-time Model Data Structure */
struct tag_RTM_gen_kod_c_T {
  const char_T * volatile errorStatus;
};

/* Block signals (default storage) */
extern B_gen_kod_c_T gen_kod_c_B;

/* Block states (default storage) */
extern DW_gen_kod_c_T gen_kod_c_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_gen_kod_c_T gen_kod_c_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_gen_kod_c_T gen_kod_c_Y;
extern const ConstB_gen_kod_c_T gen_kod_c_ConstB;/* constant block i/o */

/* Model entry point functions */
extern void gen_kod_c_initialize(void);
extern void gen_kod_c_step(void);
extern void gen_kod_c_terminate(void);

/* Real-time Model object */
extern RT_MODEL_gen_kod_c_T *const gen_kod_c_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<Root>/Scope' : Unused code path elimination
 * Block '<Root>/Scope1' : Unused code path elimination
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
 * '<Root>' : 'gen_kod_c'
 * '<S1>'   : 'gen_kod_c/regulator_mikro'
 * '<S2>'   : 'gen_kod_c/regulator_mikro1'
 * '<S3>'   : 'gen_kod_c/regulator_mikro/Chart'
 * '<S4>'   : 'gen_kod_c/regulator_mikro/MATLAB Function'
 * '<S5>'   : 'gen_kod_c/regulator_mikro/MATLAB Function1'
 * '<S6>'   : 'gen_kod_c/regulator_mikro/front'
 * '<S7>'   : 'gen_kod_c/regulator_mikro/lambda_front'
 * '<S8>'   : 'gen_kod_c/regulator_mikro/lambda_rear'
 * '<S9>'   : 'gen_kod_c/regulator_mikro/rear'
 * '<S10>'  : 'gen_kod_c/regulator_mikro/front/MATLAB Function'
 * '<S11>'  : 'gen_kod_c/regulator_mikro/rear/MATLAB Function'
 * '<S12>'  : 'gen_kod_c/regulator_mikro1/Chart'
 * '<S13>'  : 'gen_kod_c/regulator_mikro1/MATLAB Function'
 * '<S14>'  : 'gen_kod_c/regulator_mikro1/MATLAB Function1'
 * '<S15>'  : 'gen_kod_c/regulator_mikro1/front'
 * '<S16>'  : 'gen_kod_c/regulator_mikro1/lambda_front'
 * '<S17>'  : 'gen_kod_c/regulator_mikro1/lambda_rear'
 * '<S18>'  : 'gen_kod_c/regulator_mikro1/rear'
 * '<S19>'  : 'gen_kod_c/regulator_mikro1/front/MATLAB Function'
 * '<S20>'  : 'gen_kod_c/regulator_mikro1/rear/MATLAB Function'
 */
#endif                                 /* gen_kod_c_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
