/*
 * File: Controller.h
 *
 * Code generated for Simulink model 'Controller'.
 *
 * Model version                  : 1.1076
 * Simulink Coder version         : 9.0 (R2018b) 24-May-2018
 * C/C++ source code generated on : Fri Dec 11 18:51:47 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_Controller_h_
#define RTW_HEADER_Controller_h_
#include <math.h>
#include <string.h>
#include <stddef.h>
#ifndef Controller_COMMON_INCLUDES_
# define Controller_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* Controller_COMMON_INCLUDES_ */

#include "Controller_types.h"
#include "arm_math.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
# define rtmGetErrorStatus(rtm)        ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
# define rtmSetErrorStatus(rtm, val)   ((rtm)->errorStatus = (val))
#endif

/* Block signals (default storage) */
typedef struct {
  real32_T Saturation;                 /* '<S108>/Saturation' */
  real32_T Saturation_c[2];            /* '<S87>/Saturation' */
} B_Controller_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T DiscreteTimeIntegrator5_DSTATE[3];/* '<S67>/Discrete-Time Integrator5' */
  real32_T DiscreteTimeIntegrator_DSTATE[3];/* '<S70>/Discrete-Time Integrator' */
  real32_T DiscreteTimeIntegrator1_DSTATE[3];/* '<S72>/Discrete-Time Integrator1' */
  real32_T Integrator1_DSTATE;         /* '<S116>/Integrator1' */
  real32_T DiscreteTimeIntegrator_DSTATE_f;/* '<S120>/Discrete-Time Integrator' */
  real32_T DiscreteTimeIntegrator1_DSTAT_a;/* '<S122>/Discrete-Time Integrator1' */
  real32_T Integrator_DSTATE;          /* '<S116>/Integrator' */
  real32_T Integrator1_DSTATE_g[2];    /* '<S94>/Integrator1' */
  real32_T Integrator_DSTATE_o[2];     /* '<S94>/Integrator' */
  real32_T DiscreteTimeIntegrator_DSTATE_m[2];/* '<S99>/Discrete-Time Integrator' */
  real32_T DiscreteTimeIntegrator1_DSTAT_m[2];/* '<S101>/Discrete-Time Integrator1' */
  uint32_T DiscreteTimeIntegrator_DSTATE_n;/* '<S3>/Discrete-Time Integrator' */
  uint8_T Delay_DSTATE;                /* '<S6>/Delay' */
  int8_T DiscreteTimeIntegrator_PrevRese;/* '<S70>/Discrete-Time Integrator' */
  int8_T DiscreteTimeIntegrator1_PrevRes;/* '<S72>/Discrete-Time Integrator1' */
  int8_T DiscreteTimeIntegrator_PrevRe_d;/* '<S120>/Discrete-Time Integrator' */
  int8_T DiscreteTimeIntegrator1_PrevR_a;/* '<S122>/Discrete-Time Integrator1' */
  int8_T DiscreteTimeIntegrator_PrevRe_e;/* '<S99>/Discrete-Time Integrator' */
  int8_T DiscreteTimeIntegrator1_Prev_a4;/* '<S101>/Discrete-Time Integrator1' */
  uint8_T DiscreteTimeIntegrator5_IC_LOAD;/* '<S67>/Discrete-Time Integrator5' */
  uint8_T DiscreteTimeIntegrator1_IC_LOAD;/* '<S72>/Discrete-Time Integrator1' */
  uint8_T Integrator1_IC_LOADING;      /* '<S116>/Integrator1' */
  uint8_T DiscreteTimeIntegrator_IC_LOADI;/* '<S120>/Discrete-Time Integrator' */
  uint8_T DiscreteTimeIntegrator1_IC_LO_f;/* '<S122>/Discrete-Time Integrator1' */
  uint8_T Integrator1_IC_LOADING_e;    /* '<S94>/Integrator1' */
  uint8_T DiscreteTimeIntegrator1_IC_LO_b;/* '<S101>/Discrete-Time Integrator1' */
  boolean_T Veloxity_Z_Controller_MODE;/* '<S6>/Veloxity_Z_Controller' */
  boolean_T Velocity_Controller_MODE;  /* '<S5>/Velocity_Controller' */
} DW_Controller_T;

/* Invariant block signals for system '<S4>/Coxial_Hexacopter_x' */
#if AIRFRAME == 6

typedef struct {
  const real32_T pq_column[24];        /* '<S15>/pq_column' */
  const real32_T r_column[12];         /* '<S16>/r_column' */
} ConstB_Coxial_Hexacopter_x_Co_T;

#endif

/* Invariant block signals for system '<S4>/Coxial_Quadcopter_x' */
#if AIRFRAME == 3

typedef struct {
  const real32_T pq_column[16];        /* '<S20>/pq_column' */
  const real32_T r_column[8];          /* '<S21>/r_column' */
} ConstB_Coxial_Quadcopter_x_Co_T;

#endif

/* Invariant block signals for system '<S4>/Hexacopter_+' */
#if AIRFRAME == 5

typedef struct {
  const real32_T pq_column[12];        /* '<S25>/pq_column' */
  const real32_T r_column[6];          /* '<S26>/r_column' */
} ConstB_Hexacopter__Controller_T;

#endif

/* Invariant block signals for system '<S4>/Hexacopter_x' */
#if AIRFRAME == 4

typedef struct {
  const real32_T pq_column[12];        /* '<S30>/pq_column' */
  const real32_T r_column[6];          /* '<S31>/r_column' */
} ConstB_Hexacopter_x_Controlle_T;

#endif

/* Invariant block signals for system '<S4>/Octocopter_+' */
#if AIRFRAME == 8

typedef struct {
  const real32_T pq_column[16];        /* '<S35>/pq_column' */
  const real32_T r_column[8];          /* '<S36>/r_column' */
} ConstB_Octocopter__Controller_T;

#endif

/* Invariant block signals for system '<S4>/Octocopter_x' */
#if AIRFRAME == 7

typedef struct {
  const real32_T pq_column[16];        /* '<S40>/pq_column' */
  const real32_T r_column[8];          /* '<S41>/r_column' */
} ConstB_Octocopter_x_Controlle_T;

#endif

/* Invariant block signals for system '<S4>/Quadcopter_+' */
#if AIRFRAME == 2

typedef struct {
  const real32_T pq_column[8];         /* '<S45>/pq_column' */
  const real32_T r_column[4];          /* '<S46>/r_column' */
} ConstB_Quadcopter__Controller_T;

#endif

/* Invariant block signals for system '<S4>/Quadcopter_x' */
#if AIRFRAME == 1

typedef struct {
  const real32_T pq_column[8];         /* '<S50>/pq_column' */
  const real32_T r_column[4];          /* '<S51>/r_column' */
} ConstB_Quadcopter_x_Controlle_T;

#endif

/* Invariant block signals (default storage) */
typedef struct {
  const real32_T Gain;                 /* '<S82>/Gain' */
  const real32_T Constant[3];          /* '<S70>/Constant' */
  const real32_T Square;               /* '<S117>/Square' */
  const real32_T d;                    /* '<S117>/Multiply' */
  const real32_T Gain4;                /* '<S117>/Gain4' */
  const real32_T VectorConcatenate3[3];/* '<S96>/Vector Concatenate3' */
  const real32_T Square_k;             /* '<S97>/Square' */
  const real32_T Constant_g;           /* '<S99>/Constant' */

#if AIRFRAME == 1

  ConstB_Quadcopter_x_Controlle_T Quadcopter_x;/* '<S4>/Quadcopter_x' */

#define CONSTB_CONTROLLER_T_VARIANT_EXISTS
#endif

#if AIRFRAME == 2

  ConstB_Quadcopter__Controller_T Quadcopter_;/* '<S4>/Quadcopter_+' */

#define CONSTB_CONTROLLER_T_VARIANT_EXISTS
#endif

#if AIRFRAME == 7

  ConstB_Octocopter_x_Controlle_T Octocopter_x;/* '<S4>/Octocopter_x' */

#define CONSTB_CONTROLLER_T_VARIANT_EXISTS
#endif

#if AIRFRAME == 8

  ConstB_Octocopter__Controller_T Octocopter_;/* '<S4>/Octocopter_+' */

#define CONSTB_CONTROLLER_T_VARIANT_EXISTS
#endif

#if AIRFRAME == 4

  ConstB_Hexacopter_x_Controlle_T Hexacopter_x;/* '<S4>/Hexacopter_x' */

#define CONSTB_CONTROLLER_T_VARIANT_EXISTS
#endif

#if AIRFRAME == 5

  ConstB_Hexacopter__Controller_T Hexacopter_;/* '<S4>/Hexacopter_+' */

#define CONSTB_CONTROLLER_T_VARIANT_EXISTS
#endif

#if AIRFRAME == 3

  ConstB_Coxial_Quadcopter_x_Co_T Coxial_Quadcopter_x;/* '<S4>/Coxial_Quadcopter_x' */

#define CONSTB_CONTROLLER_T_VARIANT_EXISTS
#endif

#if AIRFRAME == 6

  ConstB_Coxial_Hexacopter_x_Co_T Coxial_Hexacopter_x;/* '<S4>/Coxial_Hexacopter_x' */

#define CONSTB_CONTROLLER_T_VARIANT_EXISTS
#endif

} ConstB_Controller_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  FMS_Out_Bus FMS_Out;                 /* '<Root>/FMS_Out' */
  INS_Out_Bus INS_Out;                 /* '<Root>/INS_Out' */
} ExtU_Controller_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  Control_Out_Bus Control_Out;         /* '<Root>/Control_Out' */
} ExtY_Controller_T;

/* Real-time Model Data Structure */
struct tag_RTM_Controller_T {
  const char_T *errorStatus;
};

/* Block signals (default storage) */
extern B_Controller_T Controller_B;

/* Block states (default storage) */
extern DW_Controller_T Controller_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_Controller_T Controller_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_Controller_T Controller_Y;

/* External data declarations for dependent source files */
extern const Control_Out_Bus Controller_rtZControl_Out_Bus;/* Control_Out_Bus ground */
extern const ConstB_Controller_T Controller_ConstB;/* constant block i/o */

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern real32_T att_cmd_B_rad[2];      /* '<S78>/Switch' */
extern real32_T att_est_B_rad[2];      /* '<S81>/Signal Copy' */
extern real32_T rate_cmd_B_radPs[3];   /* '<S62>/Switch' */
extern real32_T rate_est_B_radPs[3];   /* '<S66>/Signal Copy' */
extern real32_T w_cmd_C_mPs;           /* '<S116>/Integrator1' */
extern real32_T w_est_C_mPs;           /* '<S113>/Signal Copy1' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern struct_fRz5qqE5A8xo00a6ucTTsC CONTROL_PARAM;/* Variable: CONTROL_PARAM
                                                    * Referenced by:
                                                    *   '<S108>/hover_throttle'
                                                    *   '<S15>/Constant'
                                                    *   '<S15>/Constant1'
                                                    *   '<S16>/Constant'
                                                    *   '<S16>/Constant1'
                                                    *   '<S20>/Constant'
                                                    *   '<S20>/Constant1'
                                                    *   '<S21>/Constant'
                                                    *   '<S21>/Constant1'
                                                    *   '<S25>/Constant'
                                                    *   '<S25>/Constant1'
                                                    *   '<S26>/Constant'
                                                    *   '<S26>/Constant1'
                                                    *   '<S30>/Constant'
                                                    *   '<S30>/Constant1'
                                                    *   '<S31>/Constant'
                                                    *   '<S31>/Constant1'
                                                    *   '<S35>/Constant'
                                                    *   '<S35>/Constant1'
                                                    *   '<S36>/Constant'
                                                    *   '<S36>/Constant1'
                                                    *   '<S40>/Constant'
                                                    *   '<S40>/Constant1'
                                                    *   '<S41>/Constant'
                                                    *   '<S41>/Constant1'
                                                    *   '<S45>/Constant'
                                                    *   '<S45>/Constant1'
                                                    *   '<S46>/Constant'
                                                    *   '<S46>/Constant1'
                                                    *   '<S50>/Constant'
                                                    *   '<S50>/Constant1'
                                                    *   '<S51>/Constant'
                                                    *   '<S51>/Constant1'
                                                    *   '<S51>/Saturation'
                                                    *   '<S87>/Saturation'
                                                    *   '<S61>/Saturation'
                                                    *   '<S61>/Saturation1'
                                                    *   '<S94>/Constant'
                                                    *   '<S98>/kd'
                                                    *   '<S98>/Saturation'
                                                    *   '<S99>/ki'
                                                    *   '<S99>/Discrete-Time Integrator'
                                                    *   '<S100>/kp'
                                                    *   '<S119>/kd'
                                                    *   '<S119>/Saturation'
                                                    *   '<S120>/Constant'
                                                    *   '<S120>/ki'
                                                    *   '<S120>/Discrete-Time Integrator'
                                                    *   '<S121>/kp'
                                                    *   '<S64>/Gain'
                                                    *   '<S64>/Gain1'
                                                    *   '<S64>/Gain2'
                                                    *   '<S80>/Constant1'
                                                    *   '<S80>/Constant2'
                                                    *   '<S69>/gain1'
                                                    *   '<S69>/gain2'
                                                    *   '<S69>/gain3'
                                                    *   '<S69>/Saturation'
                                                    *   '<S70>/gain1'
                                                    *   '<S70>/gain2'
                                                    *   '<S70>/gain3'
                                                    *   '<S70>/Discrete-Time Integrator'
                                                    *   '<S71>/gain1'
                                                    *   '<S71>/gain2'
                                                    *   '<S71>/gain3'
                                                    */
extern struct_ny3PY9hontv4J5WqwlFzJB CONTROL_EXPORT;/* Variable: CONTROL_EXPORT
                                                     * Referenced by: '<S3>/Constant'
                                                     */

/* Model entry point functions */
extern void Controller_init(void);
extern void Controller_step(void);
extern void Controller_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Controller_T *const Controller_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S83>/Data Type Duplicate' : Unused code path elimination
 * Block '<S83>/Data Type Propagation' : Unused code path elimination
 * Block '<S3>/Data Type Conversion' : Eliminate redundant data type conversion
 * Block '<S15>/Reshape' : Reshape block reduction
 * Block '<S20>/Reshape' : Reshape block reduction
 * Block '<S25>/Reshape' : Reshape block reduction
 * Block '<S30>/Reshape' : Reshape block reduction
 * Block '<S35>/Reshape' : Reshape block reduction
 * Block '<S40>/Reshape' : Reshape block reduction
 * Block '<S45>/Reshape' : Reshape block reduction
 * Block '<S50>/Reshape' : Reshape block reduction
 * Block '<S67>/Data Type Conversion' : Eliminate redundant data type conversion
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
 * '<Root>' : 'Controller'
 * '<S1>'   : 'Controller/Bus_Constructor'
 * '<S2>'   : 'Controller/Controller'
 * '<S3>'   : 'Controller/Bus_Constructor/timestamp'
 * '<S4>'   : 'Controller/Controller/Control_Allocation'
 * '<S5>'   : 'Controller/Controller/Horizontal_Control'
 * '<S6>'   : 'Controller/Controller/Vertical_Control'
 * '<S7>'   : 'Controller/Controller/Control_Allocation/Coxial_Hexacopter_x'
 * '<S8>'   : 'Controller/Controller/Control_Allocation/Coxial_Quadcopter_x'
 * '<S9>'   : 'Controller/Controller/Control_Allocation/Hexacopter_+'
 * '<S10>'  : 'Controller/Controller/Control_Allocation/Hexacopter_x'
 * '<S11>'  : 'Controller/Controller/Control_Allocation/Octocopter_+'
 * '<S12>'  : 'Controller/Controller/Control_Allocation/Octocopter_x'
 * '<S13>'  : 'Controller/Controller/Control_Allocation/Quadcopter_+'
 * '<S14>'  : 'Controller/Controller/Control_Allocation/Quadcopter_x'
 * '<S15>'  : 'Controller/Controller/Control_Allocation/Coxial_Hexacopter_x/Roll_Pitch_Remix'
 * '<S16>'  : 'Controller/Controller/Control_Allocation/Coxial_Hexacopter_x/Yaw_Remix'
 * '<S17>'  : 'Controller/Controller/Control_Allocation/Coxial_Hexacopter_x/actuator_cmd_routing'
 * '<S18>'  : 'Controller/Controller/Control_Allocation/Coxial_Hexacopter_x/Roll_Pitch_Remix/PQ_Remix'
 * '<S19>'  : 'Controller/Controller/Control_Allocation/Coxial_Hexacopter_x/Yaw_Remix/R_Remix'
 * '<S20>'  : 'Controller/Controller/Control_Allocation/Coxial_Quadcopter_x/Roll_Pitch_Remix'
 * '<S21>'  : 'Controller/Controller/Control_Allocation/Coxial_Quadcopter_x/Yaw_Remix'
 * '<S22>'  : 'Controller/Controller/Control_Allocation/Coxial_Quadcopter_x/actuator_cmd_routing'
 * '<S23>'  : 'Controller/Controller/Control_Allocation/Coxial_Quadcopter_x/Roll_Pitch_Remix/PQ_Remix'
 * '<S24>'  : 'Controller/Controller/Control_Allocation/Coxial_Quadcopter_x/Yaw_Remix/R_Remix'
 * '<S25>'  : 'Controller/Controller/Control_Allocation/Hexacopter_+/Roll_Pitch_Remix'
 * '<S26>'  : 'Controller/Controller/Control_Allocation/Hexacopter_+/Yaw_Remix'
 * '<S27>'  : 'Controller/Controller/Control_Allocation/Hexacopter_+/actuator_cmd_routing'
 * '<S28>'  : 'Controller/Controller/Control_Allocation/Hexacopter_+/Roll_Pitch_Remix/PQ_Remix'
 * '<S29>'  : 'Controller/Controller/Control_Allocation/Hexacopter_+/Yaw_Remix/R_Remix'
 * '<S30>'  : 'Controller/Controller/Control_Allocation/Hexacopter_x/Roll_Pitch_Remix'
 * '<S31>'  : 'Controller/Controller/Control_Allocation/Hexacopter_x/Yaw_Remix'
 * '<S32>'  : 'Controller/Controller/Control_Allocation/Hexacopter_x/actuator_cmd_routing'
 * '<S33>'  : 'Controller/Controller/Control_Allocation/Hexacopter_x/Roll_Pitch_Remix/PQ_Remix'
 * '<S34>'  : 'Controller/Controller/Control_Allocation/Hexacopter_x/Yaw_Remix/R_Remix'
 * '<S35>'  : 'Controller/Controller/Control_Allocation/Octocopter_+/Roll_Pitch_Remix'
 * '<S36>'  : 'Controller/Controller/Control_Allocation/Octocopter_+/Yaw_Remix'
 * '<S37>'  : 'Controller/Controller/Control_Allocation/Octocopter_+/actuator_cmd_routing'
 * '<S38>'  : 'Controller/Controller/Control_Allocation/Octocopter_+/Roll_Pitch_Remix/PQ_Remix'
 * '<S39>'  : 'Controller/Controller/Control_Allocation/Octocopter_+/Yaw_Remix/R_Remix'
 * '<S40>'  : 'Controller/Controller/Control_Allocation/Octocopter_x/Roll_Pitch_Remix'
 * '<S41>'  : 'Controller/Controller/Control_Allocation/Octocopter_x/Yaw_Remix'
 * '<S42>'  : 'Controller/Controller/Control_Allocation/Octocopter_x/actuator_cmd_routing'
 * '<S43>'  : 'Controller/Controller/Control_Allocation/Octocopter_x/Roll_Pitch_Remix/PQ_Remix'
 * '<S44>'  : 'Controller/Controller/Control_Allocation/Octocopter_x/Yaw_Remix/R_Remix'
 * '<S45>'  : 'Controller/Controller/Control_Allocation/Quadcopter_+/Roll_Pitch_Remix'
 * '<S46>'  : 'Controller/Controller/Control_Allocation/Quadcopter_+/Yaw_Remix'
 * '<S47>'  : 'Controller/Controller/Control_Allocation/Quadcopter_+/actuator_cmd_routing'
 * '<S48>'  : 'Controller/Controller/Control_Allocation/Quadcopter_+/Roll_Pitch_Remix/PQ_Remix'
 * '<S49>'  : 'Controller/Controller/Control_Allocation/Quadcopter_+/Yaw_Remix/R_Remix'
 * '<S50>'  : 'Controller/Controller/Control_Allocation/Quadcopter_x/Roll_Pitch_Remix'
 * '<S51>'  : 'Controller/Controller/Control_Allocation/Quadcopter_x/Yaw_Remix'
 * '<S52>'  : 'Controller/Controller/Control_Allocation/Quadcopter_x/actuator_cmd_routing'
 * '<S53>'  : 'Controller/Controller/Control_Allocation/Quadcopter_x/Roll_Pitch_Remix/PQ_Remix'
 * '<S54>'  : 'Controller/Controller/Control_Allocation/Quadcopter_x/Yaw_Remix/R_Remix'
 * '<S55>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller'
 * '<S56>'  : 'Controller/Controller/Horizontal_Control/Compare To Constant'
 * '<S57>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller'
 * '<S58>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop'
 * '<S59>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop'
 * '<S60>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller'
 * '<S61>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Signal_Convert'
 * '<S62>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Signal_Select'
 * '<S63>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/Error'
 * '<S64>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/Feedforward_Controller'
 * '<S65>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/PID_Controller'
 * '<S66>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/Error/Bus_Select'
 * '<S67>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/Error/First Order LPF'
 * '<S68>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/Feedforward_Controller/DeadZone'
 * '<S69>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/PID_Controller/D_Control'
 * '<S70>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/PID_Controller/I_Control'
 * '<S71>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/PID_Controller/P_Control'
 * '<S72>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Rate_Controller/PID_Controller/D_Control/DT Filter'
 * '<S73>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Signal_Convert/Euler To Angle Rate'
 * '<S74>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Signal_Select/Compare To Constant'
 * '<S75>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Signal_Select/Compare To Constant1'
 * '<S76>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Inner_Loop/Signal_Select/Offboard_Signal_Select'
 * '<S77>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Attitude_Controller'
 * '<S78>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Signal_Select'
 * '<S79>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Attitude_Controller/Error'
 * '<S80>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Attitude_Controller/Sqrt_Root_Controller'
 * '<S81>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Attitude_Controller/Error/Bus_Select'
 * '<S82>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Attitude_Controller/Sqrt_Root_Controller/Sqrt_Root_Control'
 * '<S83>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Attitude_Controller/Sqrt_Root_Controller/Sqrt_Root_Control/Saturation Dynamic1'
 * '<S84>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Signal_Select/Compare To Constant'
 * '<S85>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Signal_Select/Compare To Constant1'
 * '<S86>'  : 'Controller/Controller/Horizontal_Control/Attitude_Controller/Outter_Loop/Signal_Select/Offboard_Signal_Select'
 * '<S87>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Accel_to_Attitude_CMD'
 * '<S88>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Error'
 * '<S89>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/PID_Controller'
 * '<S90>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Signal_Select'
 * '<S91>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Accel_to_Attitude_CMD/Vector Modulus'
 * '<S92>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Error/Bus_Select'
 * '<S93>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Error/Compare To Zero'
 * '<S94>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Error/TD'
 * '<S95>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Error/Bus_Select/Psi To DCM'
 * '<S96>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Error/Bus_Select/Psi To DCM/Rotation Matrix Z'
 * '<S97>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Error/TD/fhan'
 * '<S98>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/PID_Controller/D_Control'
 * '<S99>'  : 'Controller/Controller/Horizontal_Control/Velocity_Controller/PID_Controller/I_Control'
 * '<S100>' : 'Controller/Controller/Horizontal_Control/Velocity_Controller/PID_Controller/P_Control'
 * '<S101>' : 'Controller/Controller/Horizontal_Control/Velocity_Controller/PID_Controller/D_Control/DT Filter'
 * '<S102>' : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Signal_Select/Offboard'
 * '<S103>' : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Signal_Select/Offboard_Signal_Select'
 * '<S104>' : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Signal_Select/Offboard_Signal_Select/Compare To Zero'
 * '<S105>' : 'Controller/Controller/Horizontal_Control/Velocity_Controller/Signal_Select/Offboard_Signal_Select/Compare To Zero2'
 * '<S106>' : 'Controller/Controller/Vertical_Control/Compare To Constant'
 * '<S107>' : 'Controller/Controller/Vertical_Control/Signal_Select'
 * '<S108>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller'
 * '<S109>' : 'Controller/Controller/Vertical_Control/Signal_Select/Compare To Constant'
 * '<S110>' : 'Controller/Controller/Vertical_Control/Signal_Select/Compare To Constant1'
 * '<S111>' : 'Controller/Controller/Vertical_Control/Signal_Select/Offboard_Signal_Select'
 * '<S112>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/Boosted_Throttle'
 * '<S113>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/Error'
 * '<S114>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/PID_Controller'
 * '<S115>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/Error/Compare To Zero'
 * '<S116>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/Error/TD'
 * '<S117>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/Error/TD/fhan '
 * '<S118>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/PID_Controller/Compare To Constant'
 * '<S119>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/PID_Controller/D_Control'
 * '<S120>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/PID_Controller/I_Control'
 * '<S121>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/PID_Controller/P_Control'
 * '<S122>' : 'Controller/Controller/Vertical_Control/Veloxity_Z_Controller/PID_Controller/D_Control/DT Filter'
 */
#endif                                 /* RTW_HEADER_Controller_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
