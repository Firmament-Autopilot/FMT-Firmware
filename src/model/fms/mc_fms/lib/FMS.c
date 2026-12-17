/*
 * File: FMS.c
 *
 * Code generated for Simulink model 'FMS'.
 *
 * Model version                  : 1.2436
 * Simulink Coder version         : 9.0 (R2018b) 24-May-2018
 * C/C++ source code generated on : Thu Dec 17 16:37:47 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "FMS.h"
#include "FMS_private.h"

/* Named constants for Chart: '<S441>/Motion Status' */
#define FMS_IN_Brake                   ((uint8_T)1U)
#define FMS_IN_Hold                    ((uint8_T)2U)
#define FMS_IN_Move                    ((uint8_T)3U)
#define FMS_IN_NO_ACTIVE_CHILD         ((uint8_T)0U)

/* Named constants for Chart: '<S451>/Motion State' */
#define FMS_IN_Brake_c                 ((uint8_T)1U)
#define FMS_IN_Hold_c                  ((uint8_T)2U)
#define FMS_IN_Move_o                  ((uint8_T)3U)
#define FMS_IN_NO_ACTIVE_CHILD_g       ((uint8_T)0U)

/* Named constants for Chart: '<S141>/Motion State' */
#define FMS_IN_Brake_f                 ((uint8_T)1U)
#define FMS_IN_Hold_j                  ((uint8_T)2U)
#define FMS_IN_Move_o4                 ((uint8_T)3U)
#define FMS_IN_NO_ACTIVE_CHILD_b       ((uint8_T)0U)

/* Named constants for Chart: '<S52>/Motion Status' */
#define FMS_IN_Brake_h                 ((uint8_T)1U)
#define FMS_IN_Hold_n                  ((uint8_T)2U)
#define FMS_IN_Move_f                  ((uint8_T)3U)
#define FMS_IN_NO_ACTIVE_CHILD_n       ((uint8_T)0U)

/* Named constants for Chart: '<S373>/Motion State' */
#define FMS_IN_Brake_o                 ((uint8_T)1U)
#define FMS_IN_Hold_d                  ((uint8_T)2U)
#define FMS_IN_Move_n                  ((uint8_T)3U)
#define FMS_IN_NO_ACTIVE_CHILD_h       ((uint8_T)0U)

/* Named constants for Chart: '<Root>/FMS State Machine' */
#define FMS_IN_Acro                    ((uint8_T)1U)
#define FMS_IN_Altitude                ((uint8_T)2U)
#define FMS_IN_Arm                     ((uint8_T)1U)
#define FMS_IN_Assist                  ((uint8_T)1U)
#define FMS_IN_Auto                    ((uint8_T)2U)
#define FMS_IN_Check                   ((uint8_T)1U)
#define FMS_IN_Connect                 ((uint8_T)1U)
#define FMS_IN_Disarm                  ((uint8_T)2U)
#define FMS_IN_Disarming               ((uint8_T)1U)
#define FMS_IN_Hold_h                  ((uint8_T)1U)
#define FMS_IN_Idle                    ((uint8_T)3U)
#define FMS_IN_InValidManualMode       ((uint8_T)1U)
#define FMS_IN_InvalidArmMode          ((uint8_T)3U)
#define FMS_IN_InvalidAssistMode       ((uint8_T)3U)
#define FMS_IN_InvalidAutoMode         ((uint8_T)1U)
#define FMS_IN_Land                    ((uint8_T)2U)
#define FMS_IN_Land_j                  ((uint8_T)3U)
#define FMS_IN_Listen                  ((uint8_T)2U)
#define FMS_IN_Loiter                  ((uint8_T)1U)
#define FMS_IN_Loiter_p                ((uint8_T)4U)
#define FMS_IN_Lost                    ((uint8_T)2U)
#define FMS_IN_Manual                  ((uint8_T)4U)
#define FMS_IN_Manual_g                ((uint8_T)2U)
#define FMS_IN_Mission                 ((uint8_T)2U)
#define FMS_IN_NextWP                  ((uint8_T)5U)
#define FMS_IN_Offboard                ((uint8_T)3U)
#define FMS_IN_Position                ((uint8_T)4U)
#define FMS_IN_Return                  ((uint8_T)3U)
#define FMS_IN_Return_h                ((uint8_T)6U)
#define FMS_IN_Run                     ((uint8_T)2U)
#define FMS_IN_Send                    ((uint8_T)3U)
#define FMS_IN_SetSpeed                ((uint8_T)7U)
#define FMS_IN_Stabilize               ((uint8_T)5U)
#define FMS_IN_Standby                 ((uint8_T)3U)
#define FMS_IN_SubMode                 ((uint8_T)5U)
#define FMS_IN_Takeoff                 ((uint8_T)4U)
#define FMS_IN_Takeoff_Waypoint        ((uint8_T)9U)
#define FMS_IN_Takeoff_d               ((uint8_T)8U)
#define FMS_IN_Waypoint                ((uint8_T)10U)
#define FMS_event_DisarmEvent          (0)

/* Named constants for Chart: '<Root>/SafeMode' */
#define FMS_IN_Manual_b                ((uint8_T)3U)
#define FMS_IN_Mission_c               ((uint8_T)4U)
#define FMS_IN_Offboard_h              ((uint8_T)5U)
#define FMS_IN_Position_k              ((uint8_T)6U)
#define FMS_IN_Stabilize_k             ((uint8_T)7U)
#define FMS_IN_Unknown                 ((uint8_T)8U)

const FMS_Out_Bus FMS_rtZFMS_Out_Bus = {
  0U,                                  /* timestamp */
  0.0F,                                /* p_cmd */
  0.0F,                                /* q_cmd */
  0.0F,                                /* r_cmd */
  0.0F,                                /* phi_cmd */
  0.0F,                                /* theta_cmd */
  0.0F,                                /* psi_rate_cmd */
  0.0F,                                /* u_cmd */
  0.0F,                                /* v_cmd */
  0.0F,                                /* w_cmd */
  0.0F,                                /* ax_cmd */
  0.0F,                                /* ay_cmd */
  0.0F,                                /* az_cmd */

  {
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U }
  ,                                    /* actuator_cmd */
  0U,                                  /* throttle_cmd */
  0U,                                  /* cmd_mask */
  0U,                                  /* status */
  0U,                                  /* state */
  0U,                                  /* ext_state */
  0U,                                  /* ctrl_mode */
  0U,                                  /* mode */
  0U,                                  /* reset */
  0U,                                  /* wp_consume */
  0U,                                  /* wp_current */

  {
    0.0F, 0.0F, 0.0F, 0.0F }
  ,                                    /* home */
  0U                                   /* error */
} ;                                    /* FMS_Out_Bus ground */

/* Exported block parameters */
struct_VObA8ypT3yo2zSwMqlxWZC FMS_PARAM = {
  0.15F,
  0.15F,
  0.1F,
  0.1F,
  1.2F,
  1.5F,
  5.0F,
  2.5F,
  2.5F,
  1.57079637F,
  0.52359879F,
  2.0F,
  5.0F,
  5.0F,
  1.2F,
  1.0F,
  0.5F,
  0.3F,
  0.6F,
  120U,
  1U,
  1300U,
  0.5F
} ;                                    /* Variable: FMS_PARAM
                                        * Referenced by:
                                        *   '<Root>/ACCEPT_R'
                                        *   '<S3>/Constant1'
                                        *   '<S7>/Land_Lock_Thro'
                                        *   '<S28>/Constant'
                                        *   '<S504>/Constant1'
                                        *   '<S504>/Gain'
                                        *   '<S505>/Constant'
                                        *   '<S49>/Gain'
                                        *   '<S49>/Gain1'
                                        *   '<S128>/Gain'
                                        *   '<S128>/Gain1'
                                        *   '<S130>/Constant'
                                        *   '<S246>/Saturation'
                                        *   '<S247>/Saturation1'
                                        *   '<S247>/Saturation2'
                                        *   '<S247>/Saturation3'
                                        *   '<S397>/Land_Speed'
                                        *   '<S398>/Saturation1'
                                        *   '<S407>/Gain'
                                        *   '<S491>/Takeoff_Speed'
                                        *   '<S492>/Gain2'
                                        *   '<S492>/Saturation1'
                                        *   '<S51>/Saturation1'
                                        *   '<S63>/Dead Zone'
                                        *   '<S63>/Gain'
                                        *   '<S64>/Dead Zone'
                                        *   '<S64>/Gain'
                                        *   '<S65>/Constant'
                                        *   '<S66>/Constant'
                                        *   '<S71>/Saturation'
                                        *   '<S86>/Saturation1'
                                        *   '<S97>/Saturation'
                                        *   '<S109>/Saturation1'
                                        *   '<S132>/Dead Zone'
                                        *   '<S132>/Gain'
                                        *   '<S133>/Dead Zone'
                                        *   '<S133>/Gain'
                                        *   '<S134>/Constant'
                                        *   '<S135>/Constant'
                                        *   '<S140>/Saturation'
                                        *   '<S158>/Gain'
                                        *   '<S302>/Gain2'
                                        *   '<S309>/Gain1'
                                        *   '<S309>/Gain2'
                                        *   '<S362>/Saturation1'
                                        *   '<S372>/Saturation'
                                        *   '<S384>/Saturation1'
                                        *   '<S399>/Constant'
                                        *   '<S402>/Gain2'
                                        *   '<S424>/Gain'
                                        *   '<S424>/Saturation1'
                                        *   '<S427>/vel'
                                        *   '<S432>/Constant'
                                        *   '<S432>/L1_GAIN'
                                        *   '<S53>/Gain2'
                                        *   '<S54>/Gain1'
                                        *   '<S60>/Constant'
                                        *   '<S73>/Gain2'
                                        *   '<S74>/Gain1'
                                        *   '<S81>/Constant'
                                        *   '<S88>/Gain2'
                                        *   '<S89>/Gain1'
                                        *   '<S95>/Constant'
                                        *   '<S99>/Gain2'
                                        *   '<S100>/Gain1'
                                        *   '<S107>/Constant'
                                        *   '<S111>/Gain2'
                                        *   '<S112>/Gain6'
                                        *   '<S125>/Constant'
                                        *   '<S126>/Constant'
                                        *   '<S142>/Gain2'
                                        *   '<S143>/Gain1'
                                        *   '<S150>/Constant'
                                        *   '<S171>/Gain'
                                        *   '<S171>/Saturation1'
                                        *   '<S174>/vel'
                                        *   '<S179>/Constant'
                                        *   '<S179>/L1_GAIN'
                                        *   '<S365>/Gain2'
                                        *   '<S366>/Gain1'
                                        *   '<S375>/Gain2'
                                        *   '<S376>/Gain1'
                                        *   '<S387>/Gain2'
                                        *   '<S388>/Gain6'
                                        *   '<S411>/Gain2'
                                        *   '<S411>/Saturation'
                                        *   '<S412>/Integrator'
                                        *   '<S56>/Land_Speed'
                                        *   '<S57>/Constant'
                                        *   '<S59>/Dead Zone'
                                        *   '<S59>/Gain'
                                        *   '<S78>/Dead Zone'
                                        *   '<S78>/Gain'
                                        *   '<S79>/Constant'
                                        *   '<S91>/Land_Speed'
                                        *   '<S92>/Constant'
                                        *   '<S94>/Dead Zone'
                                        *   '<S94>/Gain'
                                        *   '<S104>/Dead Zone'
                                        *   '<S104>/Gain'
                                        *   '<S105>/Constant'
                                        *   '<S117>/Dead Zone'
                                        *   '<S117>/Gain'
                                        *   '<S118>/Dead Zone'
                                        *   '<S118>/Gain'
                                        *   '<S120>/Constant'
                                        *   '<S147>/Dead Zone'
                                        *   '<S147>/Gain'
                                        *   '<S148>/Constant'
                                        *   '<S161>/Gain2'
                                        *   '<S161>/Saturation'
                                        *   '<S162>/Integrator'
                                        *   '<S182>/Gain2'
                                        *   '<S182>/Relay'
                                        *   '<S182>/Saturation1'
                                        *   '<S368>/Dead Zone'
                                        *   '<S368>/Gain'
                                        *   '<S380>/Dead Zone'
                                        *   '<S380>/Gain'
                                        *   '<S392>/Dead Zone'
                                        *   '<S392>/Gain'
                                        *   '<S393>/Dead Zone'
                                        *   '<S393>/Gain'
                                        *   '<S440>/Saturation1'
                                        *   '<S450>/Saturation1'
                                        *   '<S193>/Saturation1'
                                        *   '<S203>/Saturation1'
                                        *   '<S443>/Gain2'
                                        *   '<S444>/Gain1'
                                        *   '<S453>/Gain2'
                                        *   '<S454>/Gain6'
                                        *   '<S196>/Gain2'
                                        *   '<S197>/Gain1'
                                        *   '<S206>/Gain2'
                                        *   '<S207>/Gain6'
                                        *   '<S446>/Dead Zone'
                                        *   '<S446>/Gain'
                                        *   '<S458>/Dead Zone'
                                        *   '<S458>/Gain'
                                        *   '<S459>/Dead Zone'
                                        *   '<S459>/Gain'
                                        *   '<S199>/Dead Zone'
                                        *   '<S199>/Gain'
                                        *   '<S211>/Dead Zone'
                                        *   '<S211>/Gain'
                                        *   '<S212>/Dead Zone'
                                        *   '<S212>/Gain'
                                        */

struct_i6HyuFQRjfkj8sSCv2bg5D FMS_EXPORT = {
  4U,

  { 77, 67, 32, 70, 77, 83, 32, 118, 49, 46, 48, 46, 48, 0 }
} ;                                    /* Variable: FMS_EXPORT
                                        * Referenced by:
                                        *   '<S1>/Constant'
                                        *   '<S13>/Constant1'
                                        *   '<S502>/Constant'
                                        */

/* Block signals (default storage) */
B_FMS_T FMS_B;

/* Block states (default storage) */
DW_FMS_T FMS_DW;

/* Previous zero-crossings (trigger) states */
PrevZCX_FMS_T FMS_PrevZCX;

/* External inputs (root inport signals with default storage) */
ExtU_FMS_T FMS_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_FMS_T FMS_Y;

/* Real-time model */
RT_MODEL_FMS_T FMS_M_;
RT_MODEL_FMS_T *const FMS_M = &FMS_M_;

/* Forward declaration for local functions */
static void FMS_Mode(void);
static void FMS_enter_internal_c1_FMS(void);
static void FMS_sf_msg_send_M(void);
static boolean_T FMS_CheckCmdValid(FMS_Cmd cmd_in, PilotMode mode_in, uint32_T
  ins_flag, uint32_T error);
static boolean_T FMS_BottomRight(real32_T pilot_cmd_stick_yaw, real32_T
  pilot_cmd_stick_throttle);
static boolean_T FMS_BottomLeft(real32_T pilot_cmd_stick_yaw, real32_T
  pilot_cmd_stick_throttle);
static boolean_T FMS_sf_msg_pop_M(void);
static real32_T FMS_norm_c(const real32_T x[2]);
static real32_T FMS_norm(const real32_T x[3]);
static void FMS_exit_internal_Mission(void);
static void FMS_Mission(void);
static real_T FMS_getArmMode(PilotMode pilotMode);
static void FMS_enter_internal_Auto(void);
static void FMS_enter_internal_Arm(void);
static void FMS_SubMode(void);
static void FMS_exit_internal_Arm(void);
static void FMS_Arm(void);
static real_T FMS_ManualArmEvent(real32_T pilot_cmd_stick_throttle, uint32_T
  pilot_cmd_mode);
static void FMS_Vehicle(void);
static void FMS_c11_FMS(void);
static void FMS_sf_msg_discard_M(void);
static void initialize_msg_local_queues_for(void);

/*
 * System initialize for action system:
 *    '<S440>/Hold Control'
 *    '<S362>/Hold Control'
 *    '<S193>/Hold Control'
 *    '<S51>/Hold Control'
 *    '<S86>/Hold Control'
 */
void FMS_HoldControl_Init(DW_HoldControl_FMS_T *localDW)
{
  /* InitializeConditions for Delay: '<S443>/Delay' */
  localDW->icLoad = 1U;
}

/*
 * System reset for action system:
 *    '<S440>/Hold Control'
 *    '<S362>/Hold Control'
 *    '<S193>/Hold Control'
 *    '<S51>/Hold Control'
 *    '<S86>/Hold Control'
 */
void FMS_HoldControl_Reset(DW_HoldControl_FMS_T *localDW)
{
  /* InitializeConditions for Delay: '<S443>/Delay' */
  localDW->icLoad = 1U;
}

/*
 * Output and update for action system:
 *    '<S440>/Hold Control'
 *    '<S362>/Hold Control'
 *    '<S193>/Hold Control'
 *    '<S51>/Hold Control'
 *    '<S86>/Hold Control'
 */
void FMS_HoldControl(real32_T rtu_FMS_In, real32_T *rty_w_cmd_mPs,
                     DW_HoldControl_FMS_T *localDW)
{
  /* Delay: '<S443>/Delay' incorporates:
   *  Gain: '<S445>/Gain'
   */
  if (localDW->icLoad != 0) {
    localDW->Delay_DSTATE = -rtu_FMS_In;
  }

  /* Gain: '<S443>/Gain2' incorporates:
   *  Delay: '<S443>/Delay'
   *  Gain: '<S445>/Gain'
   *  Sum: '<S443>/Sum'
   */
  *rty_w_cmd_mPs = (localDW->Delay_DSTATE - (-rtu_FMS_In)) * FMS_PARAM.MC_Z_P;

  /* Update for Delay: '<S443>/Delay' */
  localDW->icLoad = 0U;
}

/*
 * Output and update for action system:
 *    '<S440>/Brake Control'
 *    '<S362>/Brake Control'
 *    '<S372>/Brake Control'
 *    '<S193>/Brake Control'
 */
void FMS_BrakeControl(real32_T *rty_psi_rate_cmd_radPs)
{
  /* SignalConversion: '<S442>/OutportBuffer_InsertedFor_psi_rate_cmd_radPs_at_inport_0' incorporates:
   *  Constant: '<S442>/Brake Speed'
   */
  *rty_psi_rate_cmd_radPs = 0.0F;
}

/*
 * System initialize for action system:
 *    '<S440>/Move Control'
 *    '<S362>/Move Control'
 *    '<S193>/Move Control'
 */
void FMS_MoveControl_Init(DW_MoveControl_FMS_T *localDW)
{
  /* InitializeConditions for DiscreteIntegrator: '<S447>/Integrator1' */
  localDW->Integrator1_DSTATE = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S447>/Integrator' */
  localDW->Integrator_DSTATE = 0.0F;
}

/*
 * System reset for action system:
 *    '<S440>/Move Control'
 *    '<S362>/Move Control'
 *    '<S193>/Move Control'
 */
void FMS_MoveControl_Reset(DW_MoveControl_FMS_T *localDW)
{
  /* InitializeConditions for DiscreteIntegrator: '<S447>/Integrator1' */
  localDW->Integrator1_DSTATE = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S447>/Integrator' */
  localDW->Integrator_DSTATE = 0.0F;
}

/*
 * Output and update for action system:
 *    '<S440>/Move Control'
 *    '<S362>/Move Control'
 *    '<S193>/Move Control'
 */
void FMS_MoveControl(real32_T rtu_FMS_In, real32_T *rty_w_cmd_mPs, const
                     ConstB_MoveControl_FMS_T *localC, DW_MoveControl_FMS_T
                     *localDW)
{
  real32_T rtb_Add3_mj;
  real32_T rtb_Subtract3_k;
  real32_T rtb_a_g;
  real32_T rtb_Add4_k;
  real32_T rtb_a_m;

  /* Product: '<S448>/Multiply1' incorporates:
   *  Constant: '<S448>/const1'
   *  DiscreteIntegrator: '<S447>/Integrator'
   */
  rtb_Add3_mj = localDW->Integrator_DSTATE * 0.05F;

  /* DeadZone: '<S446>/Dead Zone' */
  if (rtu_FMS_In > FMS_PARAM.MC_THROTTLE_DZ) {
    rtb_a_g = rtu_FMS_In - FMS_PARAM.MC_THROTTLE_DZ;
  } else if (rtu_FMS_In >= -FMS_PARAM.MC_THROTTLE_DZ) {
    rtb_a_g = 0.0F;
  } else {
    rtb_a_g = rtu_FMS_In - (-FMS_PARAM.MC_THROTTLE_DZ);
  }

  /* End of DeadZone: '<S446>/Dead Zone' */

  /* Sum: '<S448>/Add' incorporates:
   *  DiscreteIntegrator: '<S447>/Integrator1'
   *  Gain: '<S444>/Gain1'
   *  Gain: '<S446>/Gain'
   *  Sum: '<S447>/Subtract'
   */
  rtb_Subtract3_k = (localDW->Integrator1_DSTATE - 1.0F / (1.0F -
    FMS_PARAM.MC_THROTTLE_DZ) * rtb_a_g * -FMS_PARAM.MC_VEL_Z_LIM) + rtb_Add3_mj;

  /* Signum: '<S448>/Sign' */
  if (rtb_Subtract3_k < 0.0F) {
    rtb_a_g = -1.0F;
  } else if (rtb_Subtract3_k > 0.0F) {
    rtb_a_g = 1.0F;
  } else {
    rtb_a_g = rtb_Subtract3_k;
  }

  /* End of Signum: '<S448>/Sign' */

  /* Sum: '<S448>/Add2' incorporates:
   *  Abs: '<S448>/Abs'
   *  Gain: '<S448>/Gain'
   *  Gain: '<S448>/Gain1'
   *  Product: '<S448>/Multiply2'
   *  Product: '<S448>/Multiply3'
   *  Sqrt: '<S448>/Sqrt'
   *  Sum: '<S448>/Add1'
   *  Sum: '<S448>/Subtract'
   */
  rtb_a_g = (sqrtf((8.0F * fabsf(rtb_Subtract3_k) + localC->d) * localC->d) -
             localC->d) * 0.5F * rtb_a_g + rtb_Add3_mj;

  /* Sum: '<S448>/Add4' */
  rtb_Add4_k = (rtb_Subtract3_k - rtb_a_g) + rtb_Add3_mj;

  /* Sum: '<S448>/Add3' */
  rtb_Add3_mj = rtb_Subtract3_k + localC->d;

  /* Sum: '<S448>/Subtract1' */
  rtb_Subtract3_k -= localC->d;

  /* Signum: '<S448>/Sign1' */
  if (rtb_Add3_mj < 0.0F) {
    rtb_Add3_mj = -1.0F;
  } else {
    if (rtb_Add3_mj > 0.0F) {
      rtb_Add3_mj = 1.0F;
    }
  }

  /* End of Signum: '<S448>/Sign1' */

  /* Signum: '<S448>/Sign2' */
  if (rtb_Subtract3_k < 0.0F) {
    rtb_Subtract3_k = -1.0F;
  } else {
    if (rtb_Subtract3_k > 0.0F) {
      rtb_Subtract3_k = 1.0F;
    }
  }

  /* End of Signum: '<S448>/Sign2' */

  /* Sum: '<S448>/Add5' incorporates:
   *  Gain: '<S448>/Gain2'
   *  Product: '<S448>/Multiply4'
   *  Sum: '<S448>/Subtract2'
   */
  rtb_a_g += (rtb_Add3_mj - rtb_Subtract3_k) * 0.5F * rtb_Add4_k;

  /* SignalConversion: '<S444>/OutportBufferForw_cmd_mPs' incorporates:
   *  DiscreteIntegrator: '<S447>/Integrator1'
   */
  *rty_w_cmd_mPs = localDW->Integrator1_DSTATE;

  /* Update for DiscreteIntegrator: '<S447>/Integrator1' incorporates:
   *  DiscreteIntegrator: '<S447>/Integrator'
   */
  localDW->Integrator1_DSTATE += 0.004F * localDW->Integrator_DSTATE;

  /* Sum: '<S448>/Add6' */
  rtb_Add3_mj = rtb_a_g + localC->d;

  /* Sum: '<S448>/Subtract3' */
  rtb_Subtract3_k = rtb_a_g - localC->d;

  /* Signum: '<S448>/Sign5' */
  if (rtb_a_g < 0.0F) {
    rtb_Add4_k = -1.0F;
  } else if (rtb_a_g > 0.0F) {
    rtb_Add4_k = 1.0F;
  } else {
    rtb_Add4_k = rtb_a_g;
  }

  /* End of Signum: '<S448>/Sign5' */

  /* Signum: '<S448>/Sign3' */
  if (rtb_Add3_mj < 0.0F) {
    rtb_Add3_mj = -1.0F;
  } else {
    if (rtb_Add3_mj > 0.0F) {
      rtb_Add3_mj = 1.0F;
    }
  }

  /* End of Signum: '<S448>/Sign3' */

  /* Signum: '<S448>/Sign4' */
  if (rtb_Subtract3_k < 0.0F) {
    rtb_Subtract3_k = -1.0F;
  } else {
    if (rtb_Subtract3_k > 0.0F) {
      rtb_Subtract3_k = 1.0F;
    }
  }

  /* End of Signum: '<S448>/Sign4' */

  /* Signum: '<S448>/Sign6' */
  if (rtb_a_g < 0.0F) {
    rtb_a_m = -1.0F;
  } else if (rtb_a_g > 0.0F) {
    rtb_a_m = 1.0F;
  } else {
    rtb_a_m = rtb_a_g;
  }

  /* End of Signum: '<S448>/Sign6' */

  /* Update for DiscreteIntegrator: '<S447>/Integrator' incorporates:
   *  Constant: '<S448>/const'
   *  Gain: '<S448>/Gain3'
   *  Product: '<S448>/Divide'
   *  Product: '<S448>/Multiply5'
   *  Product: '<S448>/Multiply6'
   *  Sum: '<S448>/Subtract4'
   *  Sum: '<S448>/Subtract5'
   *  Sum: '<S448>/Subtract6'
   */
  localDW->Integrator_DSTATE += ((rtb_a_g / localC->d - rtb_Add4_k) *
    localC->Gain4 * ((rtb_Add3_mj - rtb_Subtract3_k) * 0.5F) - rtb_a_m * 78.448F)
    * 0.004F;
}

/*
 * System initialize for atomic system:
 *    '<S441>/Motion Status'
 *    '<S363>/Motion Status'
 *    '<S194>/Motion Status'
 */
void FMS_MotionStatus_Init(DW_MotionStatus_FMS_T *localDW)
{
  localDW->temporalCounter_i1 = 0U;
  localDW->is_active_c10_FMS = 0U;
  localDW->is_c10_FMS = FMS_IN_NO_ACTIVE_CHILD;
}

/*
 * System reset for atomic system:
 *    '<S441>/Motion Status'
 *    '<S363>/Motion Status'
 *    '<S194>/Motion Status'
 */
void FMS_MotionStatus_Reset(DW_MotionStatus_FMS_T *localDW)
{
  localDW->temporalCounter_i1 = 0U;
  localDW->is_active_c10_FMS = 0U;
  localDW->is_c10_FMS = FMS_IN_NO_ACTIVE_CHILD;
}

/*
 * Output and update for atomic system:
 *    '<S441>/Motion Status'
 *    '<S363>/Motion Status'
 *    '<S194>/Motion Status'
 */
void FMS_MotionStatus(real32_T rtu_motion_req, real32_T rtu_speed, MotionState
                      *rty_state, DW_MotionStatus_FMS_T *localDW)
{
  /* Chart: '<S441>/Motion Status' */
  if (localDW->temporalCounter_i1 < 511U) {
    localDW->temporalCounter_i1++;
  }

  if (localDW->is_active_c10_FMS == 0U) {
    localDW->is_active_c10_FMS = 1U;
    localDW->is_c10_FMS = FMS_IN_Move;
    *rty_state = MotionState_Move;
  } else {
    switch (localDW->is_c10_FMS) {
     case FMS_IN_Brake:
      *rty_state = MotionState_Brake;
      if ((rtu_speed <= 0.15) || (localDW->temporalCounter_i1 >= 375U)) {
        localDW->is_c10_FMS = FMS_IN_Hold;
        *rty_state = MotionState_Hold;
      } else {
        if (rtu_motion_req == 1.0F) {
          localDW->is_c10_FMS = FMS_IN_Move;
          *rty_state = MotionState_Move;
        }
      }
      break;

     case FMS_IN_Hold:
      *rty_state = MotionState_Hold;
      if (rtu_motion_req == 1.0F) {
        localDW->is_c10_FMS = FMS_IN_Move;
        *rty_state = MotionState_Move;
      }
      break;

     default:
      *rty_state = MotionState_Move;
      if (rtu_motion_req == 0.0F) {
        localDW->is_c10_FMS = FMS_IN_Brake;
        localDW->temporalCounter_i1 = 0U;
        *rty_state = MotionState_Brake;
      }
      break;
    }
  }

  /* End of Chart: '<S441>/Motion Status' */
}

/*
 * System initialize for action system:
 *    '<S450>/Hold Control'
 *    '<S384>/Hold Control'
 *    '<S203>/Hold Control'
 */
void FMS_HoldControl_c_Init(DW_HoldControl_FMS_j_T *localDW)
{
  /* InitializeConditions for Delay: '<S453>/Delay' */
  localDW->icLoad = 1U;
}

/*
 * System reset for action system:
 *    '<S450>/Hold Control'
 *    '<S384>/Hold Control'
 *    '<S203>/Hold Control'
 */
void FMS_HoldControl_k_Reset(DW_HoldControl_FMS_j_T *localDW)
{
  /* InitializeConditions for Delay: '<S453>/Delay' */
  localDW->icLoad = 1U;
}

/*
 * Output and update for action system:
 *    '<S450>/Hold Control'
 *    '<S384>/Hold Control'
 *    '<S203>/Hold Control'
 */
void FMS_HoldControl_m(real32_T rtu_FMS_In, real32_T rtu_FMS_In_o, real32_T
  rtu_FMS_In_f, real32_T rty_uv_cmd_mPs[2], const ConstB_HoldControl_FMS_f_T
  *localC, DW_HoldControl_FMS_j_T *localDW)
{
  real32_T rtb_VectorConcatenate_d4[9];
  real32_T rtb_VectorConcatenate_bg[3];
  int32_T i;
  real32_T rtb_VectorConcatenate_bg_tmp;
  real32_T rtb_VectorConcatenate_bg_tmp_0;

  /* Delay: '<S453>/Delay' incorporates:
   *  SignalConversion: '<S453>/TmpSignal ConversionAtDelayInport2'
   */
  if (localDW->icLoad != 0) {
    localDW->Delay_DSTATE[0] = rtu_FMS_In;
    localDW->Delay_DSTATE[1] = rtu_FMS_In_o;
  }

  /* Trigonometry: '<S457>/Trigonometric Function1' incorporates:
   *  Gain: '<S456>/Gain'
   *  Trigonometry: '<S457>/Trigonometric Function3'
   */
  rtb_VectorConcatenate_bg_tmp_0 = arm_cos_f32(-rtu_FMS_In_f);
  rtb_VectorConcatenate_d4[0] = rtb_VectorConcatenate_bg_tmp_0;

  /* Trigonometry: '<S457>/Trigonometric Function' incorporates:
   *  Gain: '<S456>/Gain'
   *  Trigonometry: '<S457>/Trigonometric Function2'
   */
  rtb_VectorConcatenate_bg_tmp = arm_sin_f32(-rtu_FMS_In_f);
  rtb_VectorConcatenate_d4[1] = rtb_VectorConcatenate_bg_tmp;

  /* SignalConversion: '<S457>/ConcatBufferAtVector Concatenate1In3' incorporates:
   *  Constant: '<S457>/Constant3'
   */
  rtb_VectorConcatenate_d4[2] = 0.0F;

  /* Gain: '<S457>/Gain' */
  rtb_VectorConcatenate_d4[3] = -rtb_VectorConcatenate_bg_tmp;

  /* Trigonometry: '<S457>/Trigonometric Function3' */
  rtb_VectorConcatenate_d4[4] = rtb_VectorConcatenate_bg_tmp_0;

  /* SignalConversion: '<S457>/ConcatBufferAtVector Concatenate2In3' incorporates:
   *  Constant: '<S457>/Constant4'
   */
  rtb_VectorConcatenate_d4[5] = 0.0F;

  /* SignalConversion: '<S457>/ConcatBufferAtVector ConcatenateIn3' */
  rtb_VectorConcatenate_d4[6] = localC->VectorConcatenate3[0];
  rtb_VectorConcatenate_d4[7] = localC->VectorConcatenate3[1];
  rtb_VectorConcatenate_d4[8] = localC->VectorConcatenate3[2];

  /* SignalConversion: '<S453>/TmpSignal ConversionAtMultiplyInport2' incorporates:
   *  Delay: '<S453>/Delay'
   *  SignalConversion: '<S453>/TmpSignal ConversionAtDelayInport2'
   *  Sum: '<S453>/Sum'
   */
  rtb_VectorConcatenate_bg_tmp_0 = localDW->Delay_DSTATE[0] - rtu_FMS_In;
  rtb_VectorConcatenate_bg_tmp = localDW->Delay_DSTATE[1] - rtu_FMS_In_o;

  /* Product: '<S453>/Multiply' incorporates:
   *  SignalConversion: '<S453>/TmpSignal ConversionAtMultiplyInport2'
   */
  for (i = 0; i < 3; i++) {
    rtb_VectorConcatenate_bg[i] = rtb_VectorConcatenate_d4[i + 3] *
      rtb_VectorConcatenate_bg_tmp + rtb_VectorConcatenate_d4[i] *
      rtb_VectorConcatenate_bg_tmp_0;
  }

  /* End of Product: '<S453>/Multiply' */

  /* Gain: '<S453>/Gain2' */
  rty_uv_cmd_mPs[0] = FMS_PARAM.MC_XY_P * rtb_VectorConcatenate_bg[0];
  rty_uv_cmd_mPs[1] = FMS_PARAM.MC_XY_P * rtb_VectorConcatenate_bg[1];

  /* Update for Delay: '<S453>/Delay' */
  localDW->icLoad = 0U;
}

/*
 * Output and update for action system:
 *    '<S450>/Brake Control'
 *    '<S384>/Brake Control'
 *    '<S203>/Brake Control'
 */
void FMS_BrakeControl_h(real32_T rty_uv_cmd_mPs[2])
{
  /* SignalConversion: '<S452>/OutportBuffer_InsertedFor_uv_cmd_mPs_at_inport_0' */
  rty_uv_cmd_mPs[0] = 0.0F;
  rty_uv_cmd_mPs[1] = 0.0F;
}

/*
 * System initialize for action system:
 *    '<S450>/Move Control'
 *    '<S384>/Move Control'
 *    '<S203>/Move Control'
 */
void FMS_MoveControl_l_Init(DW_MoveControl_FMS_f_T *localDW)
{
  /* InitializeConditions for DiscreteIntegrator: '<S460>/Integrator1' */
  localDW->Integrator1_DSTATE[0] = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S460>/Integrator' */
  localDW->Integrator_DSTATE[0] = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S460>/Integrator1' */
  localDW->Integrator1_DSTATE[1] = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S460>/Integrator' */
  localDW->Integrator_DSTATE[1] = 0.0F;
}

/*
 * System reset for action system:
 *    '<S450>/Move Control'
 *    '<S384>/Move Control'
 *    '<S203>/Move Control'
 */
void FMS_MoveControl_i_Reset(DW_MoveControl_FMS_f_T *localDW)
{
  /* InitializeConditions for DiscreteIntegrator: '<S460>/Integrator1' */
  localDW->Integrator1_DSTATE[0] = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S460>/Integrator' */
  localDW->Integrator_DSTATE[0] = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S460>/Integrator1' */
  localDW->Integrator1_DSTATE[1] = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S460>/Integrator' */
  localDW->Integrator_DSTATE[1] = 0.0F;
}

/*
 * Output and update for action system:
 *    '<S450>/Move Control'
 *    '<S384>/Move Control'
 *    '<S203>/Move Control'
 */
void FMS_MoveControl_j(real32_T rtu_FMS_In, real32_T rtu_FMS_In_o, real32_T
  rty_uv_cmd_mPs[2], const ConstB_MoveControl_FMS_i_T *localC,
  DW_MoveControl_FMS_f_T *localDW)
{
  real32_T rtb_Subtract3_p;
  real32_T rtb_Add3_lk_idx_0;
  real32_T rtb_Subtract3_l_idx_0;
  real32_T rtb_Add3_lk_idx_1;
  real32_T rtb_Subtract3_l_idx_1;
  real32_T u;
  real32_T rtb_Subtract3_l_idx_0_0;

  /* SignalConversion: '<S454>/OutportBufferForuv_cmd_mPs' incorporates:
   *  DiscreteIntegrator: '<S460>/Integrator1'
   */
  rty_uv_cmd_mPs[0] = localDW->Integrator1_DSTATE[0];

  /* Product: '<S461>/Multiply1' incorporates:
   *  Constant: '<S461>/const1'
   *  DiscreteIntegrator: '<S460>/Integrator'
   */
  rtb_Add3_lk_idx_0 = localDW->Integrator_DSTATE[0] * 0.05F;

  /* SignalConversion: '<S454>/OutportBufferForuv_cmd_mPs' incorporates:
   *  DiscreteIntegrator: '<S460>/Integrator1'
   */
  rty_uv_cmd_mPs[1] = localDW->Integrator1_DSTATE[1];

  /* Product: '<S461>/Multiply1' incorporates:
   *  Constant: '<S461>/const1'
   *  DiscreteIntegrator: '<S460>/Integrator'
   */
  rtb_Add3_lk_idx_1 = localDW->Integrator_DSTATE[1] * 0.05F;

  /* DeadZone: '<S458>/Dead Zone' */
  if (rtu_FMS_In > FMS_PARAM.MC_PITCH_DZ) {
    rtb_Subtract3_l_idx_1 = rtu_FMS_In - FMS_PARAM.MC_PITCH_DZ;
  } else if (rtu_FMS_In >= -FMS_PARAM.MC_PITCH_DZ) {
    rtb_Subtract3_l_idx_1 = 0.0F;
  } else {
    rtb_Subtract3_l_idx_1 = rtu_FMS_In - (-FMS_PARAM.MC_PITCH_DZ);
  }

  /* End of DeadZone: '<S458>/Dead Zone' */

  /* Sum: '<S461>/Add' incorporates:
   *  DiscreteIntegrator: '<S460>/Integrator1'
   *  Gain: '<S454>/Gain6'
   *  Gain: '<S458>/Gain'
   *  Sum: '<S460>/Subtract'
   */
  rtb_Subtract3_l_idx_0 = (localDW->Integrator1_DSTATE[0] - 1.0F / (1.0F -
    FMS_PARAM.MC_PITCH_DZ) * rtb_Subtract3_l_idx_1 * FMS_PARAM.MC_VEL_XY_LIM) +
    rtb_Add3_lk_idx_0;

  /* DeadZone: '<S459>/Dead Zone' */
  if (rtu_FMS_In_o > FMS_PARAM.MC_ROLL_DZ) {
    rtb_Subtract3_l_idx_1 = rtu_FMS_In_o - FMS_PARAM.MC_ROLL_DZ;
  } else if (rtu_FMS_In_o >= -FMS_PARAM.MC_ROLL_DZ) {
    rtb_Subtract3_l_idx_1 = 0.0F;
  } else {
    rtb_Subtract3_l_idx_1 = rtu_FMS_In_o - (-FMS_PARAM.MC_ROLL_DZ);
  }

  /* End of DeadZone: '<S459>/Dead Zone' */

  /* Sum: '<S461>/Add' incorporates:
   *  DiscreteIntegrator: '<S460>/Integrator1'
   *  Gain: '<S454>/Gain6'
   *  Gain: '<S459>/Gain'
   *  Sum: '<S460>/Subtract'
   */
  rtb_Subtract3_l_idx_1 = (localDW->Integrator1_DSTATE[1] - 1.0F / (1.0F -
    FMS_PARAM.MC_ROLL_DZ) * rtb_Subtract3_l_idx_1 * FMS_PARAM.MC_VEL_XY_LIM) +
    rtb_Add3_lk_idx_1;

  /* Signum: '<S461>/Sign' */
  if (rtb_Subtract3_l_idx_0 < 0.0F) {
    rtb_Subtract3_l_idx_0_0 = -1.0F;
  } else if (rtb_Subtract3_l_idx_0 > 0.0F) {
    rtb_Subtract3_l_idx_0_0 = 1.0F;
  } else {
    rtb_Subtract3_l_idx_0_0 = rtb_Subtract3_l_idx_0;
  }

  /* Sum: '<S461>/Add2' incorporates:
   *  Abs: '<S461>/Abs'
   *  Gain: '<S461>/Gain'
   *  Gain: '<S461>/Gain1'
   *  Product: '<S461>/Multiply2'
   *  Product: '<S461>/Multiply3'
   *  Signum: '<S461>/Sign'
   *  Sqrt: '<S461>/Sqrt'
   *  Sum: '<S461>/Add1'
   *  Sum: '<S461>/Subtract'
   */
  rtb_Subtract3_l_idx_0_0 = (sqrtf((8.0F * fabsf(rtb_Subtract3_l_idx_0) +
    localC->d) * localC->d) - localC->d) * 0.5F * rtb_Subtract3_l_idx_0_0 +
    rtb_Add3_lk_idx_0;

  /* Sum: '<S461>/Add3' incorporates:
   *  Signum: '<S461>/Sign'
   */
  u = rtb_Subtract3_l_idx_0 + localC->d;

  /* Sum: '<S461>/Subtract1' incorporates:
   *  Signum: '<S461>/Sign'
   */
  rtb_Subtract3_p = rtb_Subtract3_l_idx_0 - localC->d;

  /* Signum: '<S461>/Sign1' */
  if (u < 0.0F) {
    u = -1.0F;
  } else {
    if (u > 0.0F) {
      u = 1.0F;
    }
  }

  /* Signum: '<S461>/Sign2' */
  if (rtb_Subtract3_p < 0.0F) {
    rtb_Subtract3_p = -1.0F;
  } else {
    if (rtb_Subtract3_p > 0.0F) {
      rtb_Subtract3_p = 1.0F;
    }
  }

  /* Sum: '<S461>/Add5' incorporates:
   *  Gain: '<S461>/Gain2'
   *  Product: '<S461>/Multiply4'
   *  Signum: '<S461>/Sign'
   *  Sum: '<S461>/Add2'
   *  Sum: '<S461>/Add4'
   *  Sum: '<S461>/Subtract2'
   */
  rtb_Subtract3_l_idx_0_0 += ((rtb_Subtract3_l_idx_0 - rtb_Subtract3_l_idx_0_0)
    + rtb_Add3_lk_idx_0) * ((u - rtb_Subtract3_p) * 0.5F);

  /* Update for DiscreteIntegrator: '<S460>/Integrator1' incorporates:
   *  DiscreteIntegrator: '<S460>/Integrator'
   */
  localDW->Integrator1_DSTATE[0] += 0.004F * localDW->Integrator_DSTATE[0];

  /* Signum: '<S461>/Sign3' incorporates:
   *  Sum: '<S461>/Add6'
   */
  u = rtb_Subtract3_l_idx_0_0 + localC->d;

  /* Signum: '<S461>/Sign4' incorporates:
   *  Sum: '<S461>/Subtract3'
   */
  rtb_Add3_lk_idx_0 = rtb_Subtract3_l_idx_0_0 - localC->d;

  /* Signum: '<S461>/Sign5' */
  if (rtb_Subtract3_l_idx_0_0 < 0.0F) {
    rtb_Subtract3_l_idx_0 = -1.0F;
  } else if (rtb_Subtract3_l_idx_0_0 > 0.0F) {
    rtb_Subtract3_l_idx_0 = 1.0F;
  } else {
    rtb_Subtract3_l_idx_0 = rtb_Subtract3_l_idx_0_0;
  }

  /* Signum: '<S461>/Sign3' */
  if (u < 0.0F) {
    u = -1.0F;
  } else {
    if (u > 0.0F) {
      u = 1.0F;
    }
  }

  /* Signum: '<S461>/Sign4' */
  if (rtb_Add3_lk_idx_0 < 0.0F) {
    rtb_Add3_lk_idx_0 = -1.0F;
  } else {
    if (rtb_Add3_lk_idx_0 > 0.0F) {
      rtb_Add3_lk_idx_0 = 1.0F;
    }
  }

  /* Signum: '<S461>/Sign6' */
  if (rtb_Subtract3_l_idx_0_0 < 0.0F) {
    rtb_Subtract3_p = -1.0F;
  } else if (rtb_Subtract3_l_idx_0_0 > 0.0F) {
    rtb_Subtract3_p = 1.0F;
  } else {
    rtb_Subtract3_p = rtb_Subtract3_l_idx_0_0;
  }

  /* Update for DiscreteIntegrator: '<S460>/Integrator' incorporates:
   *  Constant: '<S461>/const'
   *  Gain: '<S461>/Gain3'
   *  Product: '<S461>/Divide'
   *  Product: '<S461>/Multiply5'
   *  Product: '<S461>/Multiply6'
   *  Sum: '<S461>/Subtract4'
   *  Sum: '<S461>/Subtract5'
   *  Sum: '<S461>/Subtract6'
   */
  localDW->Integrator_DSTATE[0] += ((rtb_Subtract3_l_idx_0_0 / localC->d -
    rtb_Subtract3_l_idx_0) * localC->Gain4 * ((u - rtb_Add3_lk_idx_0) * 0.5F) -
    rtb_Subtract3_p * 58.836F) * 0.004F;

  /* Signum: '<S461>/Sign' */
  if (rtb_Subtract3_l_idx_1 < 0.0F) {
    rtb_Add3_lk_idx_0 = -1.0F;
  } else if (rtb_Subtract3_l_idx_1 > 0.0F) {
    rtb_Add3_lk_idx_0 = 1.0F;
  } else {
    rtb_Add3_lk_idx_0 = rtb_Subtract3_l_idx_1;
  }

  /* Sum: '<S461>/Add2' incorporates:
   *  Abs: '<S461>/Abs'
   *  Gain: '<S461>/Gain'
   *  Gain: '<S461>/Gain1'
   *  Product: '<S461>/Multiply2'
   *  Product: '<S461>/Multiply3'
   *  Signum: '<S461>/Sign'
   *  Sqrt: '<S461>/Sqrt'
   *  Sum: '<S461>/Add1'
   *  Sum: '<S461>/Subtract'
   */
  rtb_Subtract3_l_idx_0_0 = (sqrtf((8.0F * fabsf(rtb_Subtract3_l_idx_1) +
    localC->d) * localC->d) - localC->d) * 0.5F * rtb_Add3_lk_idx_0 +
    rtb_Add3_lk_idx_1;

  /* Sum: '<S461>/Add3' incorporates:
   *  Signum: '<S461>/Sign'
   */
  u = rtb_Subtract3_l_idx_1 + localC->d;

  /* Sum: '<S461>/Subtract1' incorporates:
   *  Signum: '<S461>/Sign'
   */
  rtb_Subtract3_p = rtb_Subtract3_l_idx_1 - localC->d;

  /* Signum: '<S461>/Sign1' */
  if (u < 0.0F) {
    u = -1.0F;
  } else {
    if (u > 0.0F) {
      u = 1.0F;
    }
  }

  /* Signum: '<S461>/Sign2' */
  if (rtb_Subtract3_p < 0.0F) {
    rtb_Subtract3_p = -1.0F;
  } else {
    if (rtb_Subtract3_p > 0.0F) {
      rtb_Subtract3_p = 1.0F;
    }
  }

  /* Sum: '<S461>/Add5' incorporates:
   *  Gain: '<S461>/Gain2'
   *  Product: '<S461>/Multiply4'
   *  Signum: '<S461>/Sign'
   *  Sum: '<S461>/Add2'
   *  Sum: '<S461>/Add4'
   *  Sum: '<S461>/Subtract2'
   */
  rtb_Subtract3_l_idx_0_0 += ((rtb_Subtract3_l_idx_1 - rtb_Subtract3_l_idx_0_0)
    + rtb_Add3_lk_idx_1) * ((u - rtb_Subtract3_p) * 0.5F);

  /* Update for DiscreteIntegrator: '<S460>/Integrator1' incorporates:
   *  DiscreteIntegrator: '<S460>/Integrator'
   */
  localDW->Integrator1_DSTATE[1] += 0.004F * localDW->Integrator_DSTATE[1];

  /* Signum: '<S461>/Sign3' incorporates:
   *  Sum: '<S461>/Add6'
   */
  u = rtb_Subtract3_l_idx_0_0 + localC->d;

  /* Signum: '<S461>/Sign4' incorporates:
   *  Sum: '<S461>/Subtract3'
   */
  rtb_Add3_lk_idx_0 = rtb_Subtract3_l_idx_0_0 - localC->d;

  /* Signum: '<S461>/Sign5' */
  if (rtb_Subtract3_l_idx_0_0 < 0.0F) {
    rtb_Subtract3_l_idx_0 = -1.0F;
  } else if (rtb_Subtract3_l_idx_0_0 > 0.0F) {
    rtb_Subtract3_l_idx_0 = 1.0F;
  } else {
    rtb_Subtract3_l_idx_0 = rtb_Subtract3_l_idx_0_0;
  }

  /* Signum: '<S461>/Sign3' */
  if (u < 0.0F) {
    u = -1.0F;
  } else {
    if (u > 0.0F) {
      u = 1.0F;
    }
  }

  /* Signum: '<S461>/Sign4' */
  if (rtb_Add3_lk_idx_0 < 0.0F) {
    rtb_Add3_lk_idx_0 = -1.0F;
  } else {
    if (rtb_Add3_lk_idx_0 > 0.0F) {
      rtb_Add3_lk_idx_0 = 1.0F;
    }
  }

  /* Signum: '<S461>/Sign6' */
  if (rtb_Subtract3_l_idx_0_0 < 0.0F) {
    rtb_Subtract3_p = -1.0F;
  } else if (rtb_Subtract3_l_idx_0_0 > 0.0F) {
    rtb_Subtract3_p = 1.0F;
  } else {
    rtb_Subtract3_p = rtb_Subtract3_l_idx_0_0;
  }

  /* Update for DiscreteIntegrator: '<S460>/Integrator' incorporates:
   *  Constant: '<S461>/const'
   *  Gain: '<S461>/Gain3'
   *  Product: '<S461>/Divide'
   *  Product: '<S461>/Multiply5'
   *  Product: '<S461>/Multiply6'
   *  Sum: '<S461>/Subtract4'
   *  Sum: '<S461>/Subtract5'
   *  Sum: '<S461>/Subtract6'
   */
  localDW->Integrator_DSTATE[1] += ((rtb_Subtract3_l_idx_0_0 / localC->d -
    rtb_Subtract3_l_idx_0) * localC->Gain4 * ((u - rtb_Add3_lk_idx_0) * 0.5F) -
    rtb_Subtract3_p * 58.836F) * 0.004F;
}

/*
 * System initialize for atomic system:
 *    '<S451>/Motion State'
 *    '<S385>/Motion State'
 *    '<S204>/Motion State'
 */
void FMS_MotionState_Init(DW_MotionState_FMS_T *localDW)
{
  localDW->temporalCounter_i1 = 0U;
  localDW->is_active_c23_FMS = 0U;
  localDW->is_c23_FMS = FMS_IN_NO_ACTIVE_CHILD_g;
}

/*
 * System reset for atomic system:
 *    '<S451>/Motion State'
 *    '<S385>/Motion State'
 *    '<S204>/Motion State'
 */
void FMS_MotionState_Reset(DW_MotionState_FMS_T *localDW)
{
  localDW->temporalCounter_i1 = 0U;
  localDW->is_active_c23_FMS = 0U;
  localDW->is_c23_FMS = FMS_IN_NO_ACTIVE_CHILD_g;
}

/*
 * Output and update for atomic system:
 *    '<S451>/Motion State'
 *    '<S385>/Motion State'
 *    '<S204>/Motion State'
 */
void FMS_MotionState(real32_T rtu_motion_req, real32_T rtu_speed, MotionState
                     *rty_state, DW_MotionState_FMS_T *localDW)
{
  /* Chart: '<S451>/Motion State' */
  if (localDW->temporalCounter_i1 < 1023U) {
    localDW->temporalCounter_i1++;
  }

  if (localDW->is_active_c23_FMS == 0U) {
    localDW->is_active_c23_FMS = 1U;
    localDW->is_c23_FMS = FMS_IN_Move_o;
    *rty_state = MotionState_Move;
  } else {
    switch (localDW->is_c23_FMS) {
     case FMS_IN_Brake_c:
      *rty_state = MotionState_Brake;
      if ((rtu_speed <= 0.2) || (localDW->temporalCounter_i1 >= 625U)) {
        localDW->is_c23_FMS = FMS_IN_Hold_c;
        *rty_state = MotionState_Hold;
      } else {
        if (rtu_motion_req == 1.0F) {
          localDW->is_c23_FMS = FMS_IN_Move_o;
          *rty_state = MotionState_Move;
        }
      }
      break;

     case FMS_IN_Hold_c:
      *rty_state = MotionState_Hold;
      if (rtu_motion_req == 1.0F) {
        localDW->is_c23_FMS = FMS_IN_Move_o;
        *rty_state = MotionState_Move;
      }
      break;

     default:
      *rty_state = MotionState_Move;
      if (rtu_motion_req == 0.0F) {
        localDW->is_c23_FMS = FMS_IN_Brake_c;
        localDW->temporalCounter_i1 = 0U;
        *rty_state = MotionState_Brake;
      }
      break;
    }
  }

  /* End of Chart: '<S451>/Motion State' */
}

/*
 * Output and update for atomic system:
 *    '<S429>/NearbyRefWP'
 *    '<S176>/NearbyRefWP'
 */
void FMS_NearbyRefWP(const real32_T rtu_P2[2], real32_T rtu_P3, real32_T
                     rtu_P3_d, real32_T rtu_L1, real32_T rty_P[2], real32_T
                     *rty_d)
{
  real32_T P3P2_idx_0;
  real32_T P3P2_idx_1;

  /* SignalConversion: '<S465>/TmpSignal ConversionAt SFunction Inport2' */
  P3P2_idx_0 = rtu_P2[0] - rtu_P3;
  P3P2_idx_1 = rtu_P2[1] - rtu_P3_d;
  P3P2_idx_0 = sqrtf(P3P2_idx_0 * P3P2_idx_0 + P3P2_idx_1 * P3P2_idx_1);
  if (P3P2_idx_0 <= rtu_L1) {
    *rty_d = P3P2_idx_0;
    rty_P[0] = rtu_P2[0];
    rty_P[1] = rtu_P2[1];
  } else {
    *rty_d = -1.0F;
    rty_P[0] = 0.0F;
    rty_P[1] = 0.0F;
  }
}

/*
 * System initialize for action system:
 *    '<S372>/Hold Control'
 *    '<S140>/Hold Control'
 *    '<S71>/Hold Control'
 *    '<S97>/Hold Control'
 */
void FMS_HoldControl_e_Init(DW_HoldControl_FMS_g_T *localDW)
{
  /* InitializeConditions for Delay: '<S375>/Delay' */
  localDW->icLoad = 1U;
}

/*
 * System reset for action system:
 *    '<S372>/Hold Control'
 *    '<S140>/Hold Control'
 *    '<S71>/Hold Control'
 *    '<S97>/Hold Control'
 */
void FMS_HoldControl_kp_Reset(DW_HoldControl_FMS_g_T *localDW)
{
  /* InitializeConditions for Delay: '<S375>/Delay' */
  localDW->icLoad = 1U;
}

/*
 * Output and update for action system:
 *    '<S372>/Hold Control'
 *    '<S140>/Hold Control'
 *    '<S71>/Hold Control'
 *    '<S97>/Hold Control'
 */
void FMS_HoldControl_k(real32_T rtu_FMS_In, real32_T *rty_psi_rate_cmd_radPs,
  DW_HoldControl_FMS_g_T *localDW)
{
  real32_T rtb_psi_error_rad;
  real32_T rtb_Abs_nb;

  /* Delay: '<S375>/Delay' */
  if (localDW->icLoad != 0) {
    localDW->Delay_DSTATE = rtu_FMS_In;
  }

  /* Sum: '<S375>/Sum' incorporates:
   *  Delay: '<S375>/Delay'
   */
  rtb_psi_error_rad = localDW->Delay_DSTATE - rtu_FMS_In;

  /* Abs: '<S378>/Abs' */
  rtb_Abs_nb = fabsf(rtb_psi_error_rad);

  /* Switch: '<S378>/Switch' incorporates:
   *  Constant: '<S378>/Constant'
   *  Constant: '<S379>/Constant'
   *  Product: '<S378>/Multiply'
   *  RelationalOperator: '<S379>/Compare'
   *  Sum: '<S378>/Subtract'
   */
  if (rtb_Abs_nb > 3.14159274F) {
    /* Signum: '<S378>/Sign' */
    if (rtb_psi_error_rad < 0.0F) {
      rtb_psi_error_rad = -1.0F;
    } else {
      if (rtb_psi_error_rad > 0.0F) {
        rtb_psi_error_rad = 1.0F;
      }
    }

    /* End of Signum: '<S378>/Sign' */
    rtb_psi_error_rad *= rtb_Abs_nb - 6.28318548F;
  }

  /* End of Switch: '<S378>/Switch' */

  /* Gain: '<S375>/Gain2' */
  *rty_psi_rate_cmd_radPs = FMS_PARAM.MC_YAW_P * rtb_psi_error_rad;

  /* Update for Delay: '<S375>/Delay' */
  localDW->icLoad = 0U;
}

/*
 * Output and update for action system:
 *    '<S39>/Unknown'
 *    '<S37>/Unknown'
 *    '<S36>/Unknown'
 *    '<S32>/Unknown'
 */
void FMS_Unknown(FMS_Out_Bus *rty_FMS_Out, const ConstB_Unknown_FMS_T *localC)
{
  int32_T i;

  /* BusAssignment: '<S358>/Bus Assignment' incorporates:
   *  Constant: '<S358>/Constant'
   *  Constant: '<S358>/Constant2'
   *  SignalConversion: '<S358>/TmpHiddenBufferAtBus AssignmentInport1'
   */
  *rty_FMS_Out = FMS_rtZFMS_Out_Bus;
  rty_FMS_Out->reset = 1U;
  rty_FMS_Out->status = localC->DataTypeConversion;
  rty_FMS_Out->state = localC->DataTypeConversion1;
  rty_FMS_Out->actuator_cmd[0] = 1000U;
  rty_FMS_Out->actuator_cmd[1] = 1000U;
  rty_FMS_Out->actuator_cmd[2] = 1000U;
  rty_FMS_Out->actuator_cmd[3] = 1000U;
  for (i = 0; i < 12; i++) {
    rty_FMS_Out->actuator_cmd[i + 4] = 0U;
  }

  /* End of BusAssignment: '<S358>/Bus Assignment' */
}

/*
 * System initialize for action system:
 *    '<S140>/Move Control'
 *    '<S71>/Move Control'
 *    '<S97>/Move Control'
 */
void FMS_MoveControl_o_Init(DW_MoveControl_FMS_l_T *localDW)
{
  /* InitializeConditions for DiscreteIntegrator: '<S148>/Integrator1' */
  localDW->Integrator1_DSTATE = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S148>/Integrator' */
  localDW->Integrator_DSTATE = 0.0F;
}

/*
 * System reset for action system:
 *    '<S140>/Move Control'
 *    '<S71>/Move Control'
 *    '<S97>/Move Control'
 */
void FMS_MoveControl_ie_Reset(DW_MoveControl_FMS_l_T *localDW)
{
  /* InitializeConditions for DiscreteIntegrator: '<S148>/Integrator1' */
  localDW->Integrator1_DSTATE = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S148>/Integrator' */
  localDW->Integrator_DSTATE = 0.0F;
}

/*
 * Output and update for action system:
 *    '<S140>/Move Control'
 *    '<S71>/Move Control'
 *    '<S97>/Move Control'
 */
void FMS_MoveControl_k(real32_T rtu_FMS_In, real32_T *rty_psi_rate_cmd_radPs,
  DW_MoveControl_FMS_l_T *localDW)
{
  real32_T rtb_Multiply7_a;
  real32_T rtb_d_i;
  real32_T rtb_Add3_d;
  real32_T rtb_Subtract3_is;
  real32_T rtb_a_a;
  real32_T rtb_Add4_a;
  real32_T rtb_a_o;

  /* Saturate: '<S149>/Saturation' incorporates:
   *  Constant: '<S148>/Constant'
   */
  if (FMS_PARAM.MC_STICK_SENS > 1.0F) {
    rtb_Multiply7_a = 1.0F;
  } else if (FMS_PARAM.MC_STICK_SENS < 0.0F) {
    rtb_Multiply7_a = 0.0F;
  } else {
    rtb_Multiply7_a = FMS_PARAM.MC_STICK_SENS;
  }

  /* End of Saturate: '<S149>/Saturation' */

  /* Product: '<S149>/Multiply8' incorporates:
   *  Constant: '<S149>/Constant1'
   *  Constant: '<S149>/const1'
   *  Sum: '<S149>/Subtract8'
   */
  rtb_d_i = (1.5F - rtb_Multiply7_a) * 0.02F;

  /* Product: '<S149>/Multiply1' incorporates:
   *  DiscreteIntegrator: '<S148>/Integrator'
   */
  rtb_Add3_d = localDW->Integrator_DSTATE * rtb_d_i;

  /* DeadZone: '<S147>/Dead Zone' */
  if (rtu_FMS_In > FMS_PARAM.MC_YAW_DZ) {
    rtb_a_a = rtu_FMS_In - FMS_PARAM.MC_YAW_DZ;
  } else if (rtu_FMS_In >= -FMS_PARAM.MC_YAW_DZ) {
    rtb_a_a = 0.0F;
  } else {
    rtb_a_a = rtu_FMS_In - (-FMS_PARAM.MC_YAW_DZ);
  }

  /* End of DeadZone: '<S147>/Dead Zone' */

  /* Sum: '<S149>/Add' incorporates:
   *  DiscreteIntegrator: '<S148>/Integrator1'
   *  Gain: '<S143>/Gain1'
   *  Gain: '<S147>/Gain'
   *  Sum: '<S148>/Subtract'
   */
  rtb_Subtract3_is = (localDW->Integrator1_DSTATE - 1.0F / (1.0F -
    FMS_PARAM.MC_YAW_DZ) * rtb_a_a * FMS_PARAM.MC_YAWRATE_LIM) + rtb_Add3_d;

  /* Product: '<S149>/Multiply7' incorporates:
   *  Constant: '<S149>/Constant'
   *  Constant: '<S149>/const'
   *  Sum: '<S149>/Subtract7'
   */
  rtb_Multiply7_a = (0.5F + rtb_Multiply7_a) * 62.831852F;

  /* Product: '<S149>/Multiply' incorporates:
   *  Math: '<S149>/Square'
   */
  rtb_d_i = rtb_d_i * rtb_d_i * rtb_Multiply7_a;

  /* Signum: '<S149>/Sign' */
  if (rtb_Subtract3_is < 0.0F) {
    rtb_a_a = -1.0F;
  } else if (rtb_Subtract3_is > 0.0F) {
    rtb_a_a = 1.0F;
  } else {
    rtb_a_a = rtb_Subtract3_is;
  }

  /* End of Signum: '<S149>/Sign' */

  /* Sum: '<S149>/Add2' incorporates:
   *  Abs: '<S149>/Abs'
   *  Gain: '<S149>/Gain'
   *  Gain: '<S149>/Gain1'
   *  Product: '<S149>/Multiply2'
   *  Product: '<S149>/Multiply3'
   *  Sqrt: '<S149>/Sqrt'
   *  Sum: '<S149>/Add1'
   *  Sum: '<S149>/Subtract'
   */
  rtb_a_a = (sqrtf((8.0F * fabsf(rtb_Subtract3_is) + rtb_d_i) * rtb_d_i) -
             rtb_d_i) * 0.5F * rtb_a_a + rtb_Add3_d;

  /* Sum: '<S149>/Add4' */
  rtb_Add4_a = (rtb_Subtract3_is - rtb_a_a) + rtb_Add3_d;

  /* Sum: '<S149>/Add3' */
  rtb_Add3_d = rtb_Subtract3_is + rtb_d_i;

  /* Sum: '<S149>/Subtract1' */
  rtb_Subtract3_is -= rtb_d_i;

  /* Signum: '<S149>/Sign1' */
  if (rtb_Add3_d < 0.0F) {
    rtb_Add3_d = -1.0F;
  } else {
    if (rtb_Add3_d > 0.0F) {
      rtb_Add3_d = 1.0F;
    }
  }

  /* End of Signum: '<S149>/Sign1' */

  /* Signum: '<S149>/Sign2' */
  if (rtb_Subtract3_is < 0.0F) {
    rtb_Subtract3_is = -1.0F;
  } else {
    if (rtb_Subtract3_is > 0.0F) {
      rtb_Subtract3_is = 1.0F;
    }
  }

  /* End of Signum: '<S149>/Sign2' */

  /* Sum: '<S149>/Add5' incorporates:
   *  Gain: '<S149>/Gain2'
   *  Product: '<S149>/Multiply4'
   *  Sum: '<S149>/Subtract2'
   */
  rtb_a_a += (rtb_Add3_d - rtb_Subtract3_is) * 0.5F * rtb_Add4_a;

  /* SignalConversion: '<S143>/OutportBufferForpsi_rate_cmd_radPs' incorporates:
   *  DiscreteIntegrator: '<S148>/Integrator1'
   */
  *rty_psi_rate_cmd_radPs = localDW->Integrator1_DSTATE;

  /* Update for DiscreteIntegrator: '<S148>/Integrator1' incorporates:
   *  DiscreteIntegrator: '<S148>/Integrator'
   */
  localDW->Integrator1_DSTATE += 0.004F * localDW->Integrator_DSTATE;

  /* Sum: '<S149>/Add6' */
  rtb_Add3_d = rtb_a_a + rtb_d_i;

  /* Sum: '<S149>/Subtract3' */
  rtb_Subtract3_is = rtb_a_a - rtb_d_i;

  /* Signum: '<S149>/Sign5' */
  if (rtb_a_a < 0.0F) {
    rtb_Add4_a = -1.0F;
  } else if (rtb_a_a > 0.0F) {
    rtb_Add4_a = 1.0F;
  } else {
    rtb_Add4_a = rtb_a_a;
  }

  /* End of Signum: '<S149>/Sign5' */

  /* Signum: '<S149>/Sign3' */
  if (rtb_Add3_d < 0.0F) {
    rtb_Add3_d = -1.0F;
  } else {
    if (rtb_Add3_d > 0.0F) {
      rtb_Add3_d = 1.0F;
    }
  }

  /* End of Signum: '<S149>/Sign3' */

  /* Signum: '<S149>/Sign4' */
  if (rtb_Subtract3_is < 0.0F) {
    rtb_Subtract3_is = -1.0F;
  } else {
    if (rtb_Subtract3_is > 0.0F) {
      rtb_Subtract3_is = 1.0F;
    }
  }

  /* End of Signum: '<S149>/Sign4' */

  /* Signum: '<S149>/Sign6' */
  if (rtb_a_a < 0.0F) {
    rtb_a_o = -1.0F;
  } else if (rtb_a_a > 0.0F) {
    rtb_a_o = 1.0F;
  } else {
    rtb_a_o = rtb_a_a;
  }

  /* End of Signum: '<S149>/Sign6' */

  /* Update for DiscreteIntegrator: '<S148>/Integrator' incorporates:
   *  Gain: '<S149>/Gain3'
   *  Gain: '<S149>/Gain4'
   *  Product: '<S149>/Divide'
   *  Product: '<S149>/Multiply5'
   *  Product: '<S149>/Multiply6'
   *  Sum: '<S149>/Subtract4'
   *  Sum: '<S149>/Subtract5'
   *  Sum: '<S149>/Subtract6'
   */
  localDW->Integrator_DSTATE += ((rtb_a_a / rtb_d_i - rtb_Add4_a) *
    -rtb_Multiply7_a * ((rtb_Add3_d - rtb_Subtract3_is) * 0.5F) - rtb_a_o *
    rtb_Multiply7_a) * 0.004F;
}

/*
 * System initialize for atomic system:
 *    '<S141>/Motion State'
 *    '<S72>/Motion State'
 *    '<S98>/Motion State'
 */
void FMS_MotionState_l_Init(DW_MotionState_FMS_g_T *localDW)
{
  localDW->temporalCounter_i1 = 0U;
  localDW->is_active_c19_FMS = 0U;
  localDW->is_c19_FMS = FMS_IN_NO_ACTIVE_CHILD_b;
}

/*
 * System reset for atomic system:
 *    '<S141>/Motion State'
 *    '<S72>/Motion State'
 *    '<S98>/Motion State'
 */
void FMS_MotionState_j_Reset(DW_MotionState_FMS_g_T *localDW)
{
  localDW->temporalCounter_i1 = 0U;
  localDW->is_active_c19_FMS = 0U;
  localDW->is_c19_FMS = FMS_IN_NO_ACTIVE_CHILD_b;
}

/*
 * Output and update for atomic system:
 *    '<S141>/Motion State'
 *    '<S72>/Motion State'
 *    '<S98>/Motion State'
 */
void FMS_MotionState_e(boolean_T rtu_motion_req, real32_T rtu_speed, MotionState
  *rty_state, DW_MotionState_FMS_g_T *localDW)
{
  /* Chart: '<S141>/Motion State' */
  if (localDW->temporalCounter_i1 < 255U) {
    localDW->temporalCounter_i1++;
  }

  if (localDW->is_active_c19_FMS == 0U) {
    localDW->is_active_c19_FMS = 1U;
    localDW->is_c19_FMS = FMS_IN_Move_o4;
    *rty_state = MotionState_Move;
  } else {
    switch (localDW->is_c19_FMS) {
     case FMS_IN_Brake_f:
      *rty_state = MotionState_Brake;
      if ((rtu_speed <= 0.1) || (localDW->temporalCounter_i1 >= 250U)) {
        localDW->is_c19_FMS = FMS_IN_Hold_j;
        *rty_state = MotionState_Hold;
      } else {
        if (rtu_motion_req) {
          localDW->is_c19_FMS = FMS_IN_Move_o4;
          *rty_state = MotionState_Move;
        }
      }
      break;

     case FMS_IN_Hold_j:
      *rty_state = MotionState_Hold;
      if (rtu_motion_req) {
        localDW->is_c19_FMS = FMS_IN_Move_o4;
        *rty_state = MotionState_Move;
      }
      break;

     default:
      *rty_state = MotionState_Move;
      if (!rtu_motion_req) {
        localDW->is_c19_FMS = FMS_IN_Brake_f;
        localDW->temporalCounter_i1 = 0U;
        *rty_state = MotionState_Brake;
      }
      break;
    }
  }

  /* End of Chart: '<S141>/Motion State' */
}

/*
 * Output and update for action system:
 *    '<S51>/Move Control'
 *    '<S86>/Move Control'
 */
void FMS_MoveControl_l(real32_T rtu_FMS_In, real32_T rtu_FMS_In_l, uint32_T
  rtu_FMS_In_i, real32_T *rty_w_cmd_mPs)
{
  real32_T rtb_Gain1_j;

  /* DeadZone: '<S59>/Dead Zone' */
  if (rtu_FMS_In > FMS_PARAM.MC_THROTTLE_DZ) {
    rtb_Gain1_j = rtu_FMS_In - FMS_PARAM.MC_THROTTLE_DZ;
  } else if (rtu_FMS_In >= -FMS_PARAM.MC_THROTTLE_DZ) {
    rtb_Gain1_j = 0.0F;
  } else {
    rtb_Gain1_j = rtu_FMS_In - (-FMS_PARAM.MC_THROTTLE_DZ);
  }

  /* End of DeadZone: '<S59>/Dead Zone' */

  /* Gain: '<S54>/Gain1' incorporates:
   *  Gain: '<S59>/Gain'
   */
  rtb_Gain1_j = 1.0F / (1.0F - FMS_PARAM.MC_THROTTLE_DZ) * rtb_Gain1_j *
    -FMS_PARAM.MC_VEL_Z_LIM;

  /* Switch: '<S54>/Switch' incorporates:
   *  Constant: '<S56>/Land_Speed'
   *  Constant: '<S57>/Constant'
   *  Constant: '<S58>/Constant'
   *  Gain: '<S56>/Gain'
   *  Logic: '<S54>/Logical Operator'
   *  MinMax: '<S56>/Min'
   *  RelationalOperator: '<S57>/Compare'
   *  RelationalOperator: '<S58>/Compare'
   *  S-Function (sfix_bitop): '<S54>/cmd_p valid'
   */
  if ((rtb_Gain1_j > 0.0F) && ((rtu_FMS_In_i & 256U) != 0U) && (rtu_FMS_In_l <=
       FMS_PARAM.MC_ASSIST_LAND_H)) {
    *rty_w_cmd_mPs = 0.5F * fminf(FMS_PARAM.MC_LAND_SPEED, rtb_Gain1_j);
  } else {
    *rty_w_cmd_mPs = rtb_Gain1_j;
  }

  /* End of Switch: '<S54>/Switch' */
}

/*
 * System initialize for atomic system:
 *    '<S52>/Motion Status'
 *    '<S87>/Motion Status'
 */
void FMS_MotionStatus_o_Init(DW_MotionStatus_FMS_a_T *localDW)
{
  localDW->temporalCounter_i1 = 0U;
  localDW->is_active_c17_FMS = 0U;
  localDW->is_c17_FMS = FMS_IN_NO_ACTIVE_CHILD_n;
}

/*
 * System reset for atomic system:
 *    '<S52>/Motion Status'
 *    '<S87>/Motion Status'
 */
void FMS_MotionStatus_n_Reset(DW_MotionStatus_FMS_a_T *localDW)
{
  localDW->temporalCounter_i1 = 0U;
  localDW->is_active_c17_FMS = 0U;
  localDW->is_c17_FMS = FMS_IN_NO_ACTIVE_CHILD_n;
}

/*
 * Output and update for atomic system:
 *    '<S52>/Motion Status'
 *    '<S87>/Motion Status'
 */
void FMS_MotionStatus_b(boolean_T rtu_motion_req, real32_T rtu_speed,
  MotionState *rty_state, DW_MotionStatus_FMS_a_T *localDW)
{
  /* Chart: '<S52>/Motion Status' */
  if (localDW->temporalCounter_i1 < 511U) {
    localDW->temporalCounter_i1++;
  }

  if (localDW->is_active_c17_FMS == 0U) {
    localDW->is_active_c17_FMS = 1U;
    localDW->is_c17_FMS = FMS_IN_Move_f;
    *rty_state = MotionState_Move;
  } else {
    switch (localDW->is_c17_FMS) {
     case FMS_IN_Brake_h:
      *rty_state = MotionState_Brake;
      if ((rtu_speed <= 0.15) || (localDW->temporalCounter_i1 >= 375U)) {
        localDW->is_c17_FMS = FMS_IN_Hold_n;
        *rty_state = MotionState_Hold;
      } else {
        if (rtu_motion_req) {
          localDW->is_c17_FMS = FMS_IN_Move_f;
          *rty_state = MotionState_Move;
        }
      }
      break;

     case FMS_IN_Hold_n:
      *rty_state = MotionState_Hold;
      if (rtu_motion_req) {
        localDW->is_c17_FMS = FMS_IN_Move_f;
        *rty_state = MotionState_Move;
      }
      break;

     default:
      *rty_state = MotionState_Move;
      if (!rtu_motion_req) {
        localDW->is_c17_FMS = FMS_IN_Brake_h;
        localDW->temporalCounter_i1 = 0U;
        *rty_state = MotionState_Brake;
      }
      break;
    }
  }

  /* End of Chart: '<S52>/Motion Status' */
}

real_T rt_modd(real_T u0, real_T u1)
{
  real_T y;
  boolean_T yEq;
  real_T q;
  y = u0;
  if (u0 == 0.0) {
    y = 0.0;
  } else {
    if (u1 != 0.0) {
      y = fmod(u0, u1);
      yEq = (y == 0.0);
      if ((!yEq) && (u1 > floor(u1))) {
        q = fabs(u0 / u1);
        yEq = (fabs(q - floor(q + 0.5)) <= DBL_EPSILON * q);
      }

      if (yEq) {
        y = 0.0;
      } else {
        if ((u0 < 0.0) != (u1 < 0.0)) {
          y += u1;
        }
      }
    }
  }

  return y;
}

/* Output and update for function-call system: '<S6>/Vehicle.Arm.Auto.Mission.LLA2FLAT' */
void F_VehicleArmAutoMissionLLA2FLAT(const real_T rtu_lla[3], const real_T
  rtu_llo[2], real_T rtu_href, real_T rtu_psio, real32_T rty_pos[3], const
  ConstB_VehicleArmAutoMissionL_T *localC)
{
  real_T rtb_Sum2_ee;
  real_T rtb_Gain_d;
  real_T rtb_Sum3_l;
  real_T rtb_Sum_d;
  int32_T rtb_Compare_dy_0;
  real_T rtb_Sum_e_idx_0;

  /* Gain: '<S507>/deg2rad' */
  rtb_Sum_e_idx_0 = 0.017453292519943295 * rtu_llo[0];

  /* Trigonometry: '<S508>/Sin' */
  rtb_Sum2_ee = sin(rtb_Sum_e_idx_0);

  /* Math: '<S508>/Square1' */
  rtb_Sum2_ee *= rtb_Sum2_ee;

  /* Product: '<S508>/Multiply1' incorporates:
   *  Product: '<S508>/Multiply'
   */
  rtb_Gain_d = localC->ff * rtb_Sum2_ee;

  /* Product: '<S508>/Divide' incorporates:
   *  Constant: '<S508>/Constant'
   *  Constant: '<S508>/R'
   *  Sqrt: '<S508>/Sqrt'
   *  Sum: '<S508>/Sum1'
   */
  rtb_Sum2_ee = 6.378137E+6 / sqrt(1.0 - rtb_Gain_d);

  /* Product: '<S508>/Product3' incorporates:
   *  Constant: '<S508>/Constant1'
   *  Product: '<S508>/Multiply1'
   *  Sum: '<S508>/Sum2'
   */
  rtb_Gain_d = 1.0 / (1.0 - rtb_Gain_d) * localC->Sum4 * rtb_Sum2_ee;

  /* Product: '<S508>/Multiply2' incorporates:
   *  Trigonometry: '<S508>/Cos'
   */
  rtb_Sum2_ee *= cos(rtb_Sum_e_idx_0);

  /* Sum: '<S507>/Sum' */
  rtb_Sum_e_idx_0 = rtu_lla[0] - rtu_llo[0];

  /* Abs: '<S512>/Abs' incorporates:
   *  Abs: '<S515>/Abs1'
   *  Switch: '<S512>/Switch1'
   */
  rtb_Sum_d = fabs(rtb_Sum_e_idx_0);

  /* Switch: '<S512>/Switch1' incorporates:
   *  Abs: '<S512>/Abs'
   *  Bias: '<S512>/Bias2'
   *  Bias: '<S512>/Bias3'
   *  Constant: '<S509>/Constant'
   *  Constant: '<S509>/Constant1'
   *  Constant: '<S514>/Constant'
   *  Gain: '<S512>/Gain1'
   *  Product: '<S512>/Multiply'
   *  RelationalOperator: '<S514>/Compare'
   *  Switch: '<S509>/Switch'
   */
  if (rtb_Sum_d > 90.0) {
    /* Switch: '<S515>/Switch1' incorporates:
     *  Bias: '<S515>/Bias2'
     *  Bias: '<S515>/Bias3'
     *  Constant: '<S515>/Constant'
     *  Constant: '<S516>/Constant'
     *  Math: '<S515>/Math Function'
     *  RelationalOperator: '<S516>/Compare'
     */
    if (rtb_Sum_d > 180.0) {
      rtb_Sum_e_idx_0 = rt_modd(rtb_Sum_e_idx_0 + 180.0, 360.0) + -180.0;
    }

    /* End of Switch: '<S515>/Switch1' */

    /* Signum: '<S512>/Sign' */
    if (rtb_Sum_e_idx_0 < 0.0) {
      rtb_Sum_e_idx_0 = -1.0;
    } else {
      if (rtb_Sum_e_idx_0 > 0.0) {
        rtb_Sum_e_idx_0 = 1.0;
      }
    }

    /* End of Signum: '<S512>/Sign' */
    rtb_Sum_e_idx_0 *= -(rtb_Sum_d + -90.0) + 90.0;
    rtb_Compare_dy_0 = 180;
  } else {
    rtb_Compare_dy_0 = 0;
  }

  /* Sum: '<S509>/Sum' incorporates:
   *  Sum: '<S507>/Sum'
   */
  rtb_Sum_d = (rtu_lla[1] - rtu_llo[1]) + (real_T)rtb_Compare_dy_0;

  /* Product: '<S507>/Multiply' incorporates:
   *  Gain: '<S507>/deg2rad1'
   */
  rtb_Sum_e_idx_0 = 0.017453292519943295 * rtb_Sum_e_idx_0 * rtb_Gain_d;

  /* Switch: '<S511>/Switch1' incorporates:
   *  Abs: '<S511>/Abs1'
   *  Bias: '<S511>/Bias2'
   *  Bias: '<S511>/Bias3'
   *  Constant: '<S511>/Constant'
   *  Constant: '<S513>/Constant'
   *  Math: '<S511>/Math Function'
   *  RelationalOperator: '<S513>/Compare'
   */
  if (fabs(rtb_Sum_d) > 180.0) {
    rtb_Sum_d = rt_modd(rtb_Sum_d + 180.0, 360.0) + -180.0;
  }

  /* End of Switch: '<S511>/Switch1' */

  /* Product: '<S507>/Multiply' incorporates:
   *  Gain: '<S507>/deg2rad1'
   */
  rtb_Sum_d = 0.017453292519943295 * rtb_Sum_d * rtb_Sum2_ee;

  /* Gain: '<S507>/deg2rad2' */
  rtb_Sum2_ee = 0.017453292519943295 * rtu_psio;

  /* Trigonometry: '<S510>/SinCos' */
  rtb_Sum3_l = sin(rtb_Sum2_ee);
  rtb_Gain_d = cos(rtb_Sum2_ee);

  /* Sum: '<S510>/Sum2' incorporates:
   *  Product: '<S510>/Multiply1'
   *  Product: '<S510>/Multiply2'
   */
  rtb_Sum2_ee = rtb_Sum_e_idx_0 * rtb_Gain_d + rtb_Sum_d * rtb_Sum3_l;

  /* Product: '<S510>/Multiply3' */
  rtb_Sum3_l *= rtb_Sum_e_idx_0;

  /* Product: '<S510>/Multiply4' */
  rtb_Gain_d *= rtb_Sum_d;

  /* Sum: '<S510>/Sum3' */
  rtb_Sum3_l = rtb_Gain_d - rtb_Sum3_l;

  /* DataTypeConversion: '<S503>/Data Type Conversion' incorporates:
   *  Gain: '<S507>/Gain'
   *  Sum: '<S507>/Sum1'
   */
  rty_pos[0] = (real32_T)rtb_Sum2_ee;
  rty_pos[1] = (real32_T)rtb_Sum3_l;
  rty_pos[2] = (real32_T)-(rtu_lla[2] + rtu_href);
}

/* Function for Chart: '<Root>/SafeMode' */
static void FMS_Mode(void)
{
  boolean_T guard1 = false;
  boolean_T guard2 = false;
  boolean_T guard3 = false;
  boolean_T guard4 = false;
  boolean_T guard5 = false;
  boolean_T guard6 = false;

  /* Delay: '<S15>/Delay' */
  if (((FMS_DW.mode_prev != FMS_DW.mode_start) || (FMS_DW.flag_prev !=
        FMS_DW.flag_start)) && (FMS_DW.Delay_DSTATE_cn != PilotMode_None)) {
    FMS_B.degrade = 0.0;
    guard1 = false;
    guard2 = false;
    guard3 = false;
    guard4 = false;
    guard5 = false;
    guard6 = false;
    if (FMS_DW.Delay_DSTATE_cn == PilotMode_Offboard) {
      if (((FMS_U.INS_Out.flag & 4U) != 0U) && ((FMS_U.INS_Out.flag & 16U) != 0U)
          && ((FMS_U.INS_Out.flag & 64U) != 0U) && ((FMS_U.INS_Out.flag & 128U)
           != 0U)) {
        FMS_DW.is_Mode = FMS_IN_Offboard_h;
        FMS_B.target_mode = PilotMode_Offboard;
      } else {
        FMS_B.degrade = 1.0;
        guard6 = true;
      }
    } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Mission) {
      guard6 = true;
    } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Position) {
      guard5 = true;
    } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Altitude) {
      guard4 = true;
    } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Stabilize) {
      guard3 = true;
    } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Acro) {
      guard2 = true;
    } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Manual) {
      guard1 = true;
    } else {
      FMS_DW.is_Mode = FMS_IN_Unknown;
      FMS_B.target_mode = PilotMode_None;
    }

    if (guard6) {
      if (((FMS_U.INS_Out.flag & 4U) != 0U) && ((FMS_U.INS_Out.flag & 16U) != 0U)
          && ((FMS_U.INS_Out.flag & 32U) != 0U) && ((FMS_U.INS_Out.flag & 64U)
           != 0U) && ((FMS_U.INS_Out.flag & 128U) != 0U)) {
        FMS_DW.is_Mode = FMS_IN_Mission_c;
        FMS_B.target_mode = PilotMode_Mission;
      } else {
        FMS_B.degrade = 1.0;
        guard5 = true;
      }
    }

    if (guard5) {
      if (((FMS_U.INS_Out.flag & 4U) != 0U) && ((FMS_U.INS_Out.flag & 16U) != 0U)
          && ((FMS_U.INS_Out.flag & 64U) != 0U) && ((FMS_U.INS_Out.flag & 128U)
           != 0U)) {
        FMS_DW.is_Mode = FMS_IN_Position_k;
        FMS_B.target_mode = PilotMode_Position;
      } else {
        FMS_B.degrade = 1.0;
        guard4 = true;
      }
    }

    if (guard4) {
      if (((FMS_U.INS_Out.flag & 4U) != 0U) && ((FMS_U.INS_Out.flag & 128U) !=
           0U)) {
        FMS_DW.is_Mode = FMS_IN_Altitude;
        FMS_B.target_mode = PilotMode_Altitude;
      } else {
        FMS_B.degrade = 1.0;
        guard3 = true;
      }
    }

    if (guard3) {
      if ((FMS_U.INS_Out.flag & 4U) != 0U) {
        FMS_DW.is_Mode = FMS_IN_Stabilize_k;
        FMS_B.target_mode = PilotMode_Stabilize;
      } else {
        FMS_B.degrade = 1.0;
        guard2 = true;
      }
    }

    if (guard2) {
      if ((FMS_U.INS_Out.flag & 4U) != 0U) {
        FMS_DW.is_Mode = FMS_IN_Acro;
        FMS_B.target_mode = PilotMode_Acro;
      } else {
        FMS_B.degrade = 1.0;
        guard1 = true;
      }
    }

    if (guard1) {
      FMS_DW.is_Mode = FMS_IN_Manual_b;
      FMS_B.target_mode = PilotMode_Manual;
    }
  } else {
    switch (FMS_DW.is_Mode) {
     case FMS_IN_Acro:
      FMS_B.target_mode = PilotMode_Acro;
      break;

     case FMS_IN_Altitude:
      FMS_B.target_mode = PilotMode_Altitude;
      break;

     case FMS_IN_Manual_b:
      FMS_B.target_mode = PilotMode_Manual;
      break;

     case FMS_IN_Mission_c:
      FMS_B.target_mode = PilotMode_Mission;
      break;

     case FMS_IN_Offboard_h:
      FMS_B.target_mode = PilotMode_Offboard;
      break;

     case FMS_IN_Position_k:
      FMS_B.target_mode = PilotMode_Position;
      break;

     case FMS_IN_Stabilize_k:
      FMS_B.target_mode = PilotMode_Stabilize;
      break;

     default:
      FMS_B.target_mode = PilotMode_None;
      break;
    }
  }

  /* End of Delay: '<S15>/Delay' */
}

/* Function for Chart: '<Root>/SafeMode' */
static void FMS_enter_internal_c1_FMS(void)
{
  boolean_T guard1 = false;
  boolean_T guard2 = false;
  boolean_T guard3 = false;
  boolean_T guard4 = false;
  boolean_T guard5 = false;
  boolean_T guard6 = false;
  FMS_B.degrade = 0.0;

  /* Delay: '<S15>/Delay' */
  guard1 = false;
  guard2 = false;
  guard3 = false;
  guard4 = false;
  guard5 = false;
  guard6 = false;
  if (FMS_DW.Delay_DSTATE_cn == PilotMode_Offboard) {
    if (((FMS_U.INS_Out.flag & 4U) != 0U) && ((FMS_U.INS_Out.flag & 16U) != 0U) &&
        ((FMS_U.INS_Out.flag & 64U) != 0U) && ((FMS_U.INS_Out.flag & 128U) != 0U))
    {
      FMS_DW.is_Mode = FMS_IN_Offboard_h;
      FMS_B.target_mode = PilotMode_Offboard;
    } else {
      FMS_B.degrade = 1.0;
      guard6 = true;
    }
  } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Mission) {
    guard6 = true;
  } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Position) {
    guard5 = true;
  } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Altitude) {
    guard4 = true;
  } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Stabilize) {
    guard3 = true;
  } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Acro) {
    guard2 = true;
  } else if (FMS_DW.Delay_DSTATE_cn == PilotMode_Manual) {
    guard1 = true;
  } else {
    FMS_DW.is_Mode = FMS_IN_Unknown;
    FMS_B.target_mode = PilotMode_None;
  }

  if (guard6) {
    if (((FMS_U.INS_Out.flag & 4U) != 0U) && ((FMS_U.INS_Out.flag & 16U) != 0U) &&
        ((FMS_U.INS_Out.flag & 32U) != 0U) && ((FMS_U.INS_Out.flag & 64U) != 0U)
        && ((FMS_U.INS_Out.flag & 128U) != 0U)) {
      FMS_DW.is_Mode = FMS_IN_Mission_c;
      FMS_B.target_mode = PilotMode_Mission;
    } else {
      FMS_B.degrade = 1.0;
      guard5 = true;
    }
  }

  if (guard5) {
    if (((FMS_U.INS_Out.flag & 4U) != 0U) && ((FMS_U.INS_Out.flag & 16U) != 0U) &&
        ((FMS_U.INS_Out.flag & 64U) != 0U) && ((FMS_U.INS_Out.flag & 128U) != 0U))
    {
      FMS_DW.is_Mode = FMS_IN_Position_k;
      FMS_B.target_mode = PilotMode_Position;
    } else {
      FMS_B.degrade = 1.0;
      guard4 = true;
    }
  }

  if (guard4) {
    if (((FMS_U.INS_Out.flag & 4U) != 0U) && ((FMS_U.INS_Out.flag & 128U) != 0U))
    {
      FMS_DW.is_Mode = FMS_IN_Altitude;
      FMS_B.target_mode = PilotMode_Altitude;
    } else {
      FMS_B.degrade = 1.0;
      guard3 = true;
    }
  }

  if (guard3) {
    if ((FMS_U.INS_Out.flag & 4U) != 0U) {
      FMS_DW.is_Mode = FMS_IN_Stabilize_k;
      FMS_B.target_mode = PilotMode_Stabilize;
    } else {
      FMS_B.degrade = 1.0;
      guard2 = true;
    }
  }

  if (guard2) {
    if ((FMS_U.INS_Out.flag & 4U) != 0U) {
      FMS_DW.is_Mode = FMS_IN_Acro;
      FMS_B.target_mode = PilotMode_Acro;
    } else {
      FMS_B.degrade = 1.0;
      guard1 = true;
    }
  }

  if (guard1) {
    FMS_DW.is_Mode = FMS_IN_Manual_b;
    FMS_B.target_mode = PilotMode_Manual;
  }

  /* End of Delay: '<S15>/Delay' */
}

int32_T FMS_emplace(Queue_FMS_Cmd *q, const FMS_Cmd *dataIn)
{
  int32_T isEmplaced;
  int32_T newTail;
  Msg_FMS_Cmd *msg;
  newTail = (q->fTail + 1) % q->fCapacity;
  if (q->fHead == newTail) {
    isEmplaced = 0;
  } else {
    q->fTail = newTail;
    msg = &q->fArray[newTail];
    msg->fData = *dataIn;
    if (q->fHead == -1) {
      q->fHead = q->fTail;
    }

    isEmplaced = 1;
  }

  return isEmplaced;
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_sf_msg_send_M(void)
{
  FMS_emplace(&FMS_DW.Queue_FMS_Cmd_b, &FMS_DW.M_msgReservedData);
}

/* Function for Chart: '<Root>/FMS State Machine' */
static boolean_T FMS_CheckCmdValid(FMS_Cmd cmd_in, PilotMode mode_in, uint32_T
  ins_flag, uint32_T error)
{
  boolean_T valid;
  valid = false;
  switch (cmd_in) {
   case FMS_Cmd_Takeoff:
   case FMS_Cmd_Land:
   case FMS_Cmd_Return:
   case FMS_Cmd_Pause:
    if (((ins_flag & 1U) != 0U) && ((ins_flag & 4U) != 0U) && ((ins_flag & 8U)
         != 0U)) {
      if (((ins_flag & 16U) != 0U) && ((ins_flag & 64U) != 0U) && ((ins_flag &
            128U) != 0U)) {
        valid = true;
      }

      if ((cmd_in == FMS_Cmd_Takeoff) && (error != 0U)) {
        valid = false;
      }
    }
    break;

   case FMS_Cmd_PreArm:
    if (((ins_flag & 1U) == 0U) || ((ins_flag & 4U) == 0U) || ((ins_flag & 8U) ==
         0U) || (error != 0U)) {
    } else {
      switch (mode_in) {
       case PilotMode_Position:
       case PilotMode_Mission:
       case PilotMode_Offboard:
        if (((ins_flag & 16U) != 0U) && ((ins_flag & 64U) != 0U) && ((ins_flag &
              128U) != 0U)) {
          valid = true;
        }
        break;

       case PilotMode_Altitude:
        if ((ins_flag & 128U) != 0U) {
          valid = true;
        }
        break;

       case PilotMode_Stabilize:
        valid = true;
        break;
      }
    }
    break;

   case FMS_Cmd_Continue:
    if ((mode_in == PilotMode_Offboard) || (mode_in == PilotMode_Mission)) {
      valid = true;
    }
    break;

   case FMS_Cmd_Disarm:
    valid = true;
    break;
  }

  return valid;
}

/* Function for Chart: '<Root>/FMS State Machine' */
static boolean_T FMS_BottomRight(real32_T pilot_cmd_stick_yaw, real32_T
  pilot_cmd_stick_throttle)
{
  return (pilot_cmd_stick_throttle < -0.8) && (pilot_cmd_stick_yaw > 0.8);
}

/* Function for Chart: '<Root>/FMS State Machine' */
static boolean_T FMS_BottomLeft(real32_T pilot_cmd_stick_yaw, real32_T
  pilot_cmd_stick_throttle)
{
  return (pilot_cmd_stick_throttle < -0.8) && (pilot_cmd_stick_yaw < -0.8);
}

int32_T FMS_pop(Queue_FMS_Cmd *q, Msg_FMS_Cmd *elementOut)
{
  int32_T isPop;
  if (q->fHead == -1) {
    isPop = 0;
  } else {
    *elementOut = q->fArray[q->fHead];
    isPop = 1;
    if (q->fHead == q->fTail) {
      q->fHead = -1;
      q->fTail = -1;
    } else {
      q->fHead = (q->fHead + 1) % q->fCapacity;
    }
  }

  return isPop;
}

/* Function for Chart: '<Root>/FMS State Machine' */
static boolean_T FMS_sf_msg_pop_M(void)
{
  boolean_T isPresent;
  if (FMS_DW.M_isValid) {
    isPresent = true;
  } else {
    FMS_DW.M_msgHandle = FMS_pop(&FMS_DW.Queue_FMS_Cmd_b, &FMS_DW.Msg_FMS_Cmd_i
      [0]) != 0 ? (void *)&FMS_DW.Msg_FMS_Cmd_i[0] : NULL;
    if (FMS_DW.M_msgHandle != NULL) {
      FMS_DW.M_msgDataPtr = &((Msg_FMS_Cmd *)FMS_DW.M_msgHandle)->fData;
      isPresent = true;
      FMS_DW.M_msgReservedData = *(FMS_Cmd *)FMS_DW.M_msgDataPtr;
      FMS_DW.M_isValid = true;
    } else {
      isPresent = false;
      FMS_DW.M_isValid = false;
    }
  }

  return isPresent;
}

/* Function for Chart: '<Root>/FMS State Machine' */
static real32_T FMS_norm_c(const real32_T x[2])
{
  real32_T y;
  real32_T scale;
  real32_T absxk;
  real32_T t;
  scale = 1.29246971E-26F;
  absxk = fabsf(x[0]);
  if (absxk > 1.29246971E-26F) {
    y = 1.0F;
    scale = absxk;
  } else {
    t = absxk / 1.29246971E-26F;
    y = t * t;
  }

  absxk = fabsf(x[1]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0F;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  return scale * sqrtf(y);
}

/* Function for Chart: '<Root>/FMS State Machine' */
static real32_T FMS_norm(const real32_T x[3])
{
  real32_T y;
  real32_T scale;
  real32_T absxk;
  real32_T t;
  scale = 1.29246971E-26F;
  absxk = fabsf(x[0]);
  if (absxk > 1.29246971E-26F) {
    y = 1.0F;
    scale = absxk;
  } else {
    t = absxk / 1.29246971E-26F;
    y = t * t;
  }

  absxk = fabsf(x[1]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0F;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  absxk = fabsf(x[2]);
  if (absxk > scale) {
    t = scale / absxk;
    y = y * t * t + 1.0F;
    scale = absxk;
  } else {
    t = absxk / scale;
    y += t * t;
  }

  return scale * sqrtf(y);
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_exit_internal_Mission(void)
{
  FMS_DW.is_Mission = FMS_IN_NO_ACTIVE_CHILD_h;
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_Mission(void)
{
  real32_T rtb_reachable_distance;
  real32_T rtb_Sqrt;
  real32_T tmp[2];
  real32_T tmp_0[3];
  uint32_T qY;
  int32_T tmp_1;
  if (FMS_DW.mission_timestamp_prev != FMS_DW.mission_timestamp_start) {
    FMS_exit_internal_Mission();
    FMS_DW.is_Mission = FMS_IN_NextWP;

    /* Inport: '<Root>/Mission_Data' */
    if (FMS_B.wp_index <= FMS_U.Mission_Data.valid_items) {
      FMS_DW.nav_cmd = FMS_U.Mission_Data.command[FMS_B.wp_index - 1];
    } else {
      FMS_DW.nav_cmd = (uint16_T)NAV_Cmd_None;
      qY = FMS_B.wp_index - /*MW:OvSatOk*/ 1U;
      if (qY > FMS_B.wp_index) {
        qY = 0U;
      }

      FMS_B.wp_consume = (uint8_T)qY;
    }
  } else {
    switch (FMS_DW.is_Mission) {
     case FMS_IN_Disarming:
      FMS_DW.is_Mission = FMS_IN_NO_ACTIVE_CHILD_h;
      FMS_DW.is_Auto = FMS_IN_NO_ACTIVE_CHILD_h;
      FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
      FMS_DW.is_Vehicle = FMS_IN_Disarm;
      FMS_B.state = VehicleState_Disarm;
      break;

     case FMS_IN_Hold_d:
      /* Inport: '<Root>/Mission_Data' */
      if (FMS_DW.temporalCounter_i1 >= FMS_U.Mission_Data.param1[FMS_B.wp_index
          - 1] * 250.0F) {
        tmp_1 = (int32_T)(FMS_B.wp_index + 1U);
        if ((uint32_T)tmp_1 > 255U) {
          tmp_1 = 255;
        }

        FMS_B.wp_index = (uint8_T)tmp_1;
        FMS_DW.is_Mission = FMS_IN_NextWP;
        if (FMS_B.wp_index <= FMS_U.Mission_Data.valid_items) {
          FMS_DW.nav_cmd = FMS_U.Mission_Data.command[FMS_B.wp_index - 1];
        } else {
          FMS_DW.nav_cmd = (uint16_T)NAV_Cmd_None;
          qY = FMS_B.wp_index - /*MW:OvSatOk*/ 1U;
          if (qY > FMS_B.wp_index) {
            qY = 0U;
          }

          FMS_B.wp_consume = (uint8_T)qY;
        }
      }
      break;

     case FMS_IN_Land_j:
      if ((!FMS_B.on_ground) || (!FMS_DW.condWasTrueAtLastTimeStep_1)) {
        FMS_DW.durationLastReferenceTick_1 = FMS_DW.chartAbsoluteTimeCounter;
      }

      FMS_DW.condWasTrueAtLastTimeStep_1 = FMS_B.on_ground;
      if (FMS_DW.chartAbsoluteTimeCounter - FMS_DW.durationLastReferenceTick_1 >=
          500) {
        tmp_1 = (int32_T)(FMS_B.wp_index + 1U);
        if ((uint32_T)tmp_1 > 255U) {
          tmp_1 = 255;
        }

        FMS_B.wp_index = (uint8_T)tmp_1;
        FMS_DW.is_Mission = FMS_IN_NextWP;

        /* Inport: '<Root>/Mission_Data' */
        if (FMS_B.wp_index <= FMS_U.Mission_Data.valid_items) {
          FMS_DW.nav_cmd = FMS_U.Mission_Data.command[FMS_B.wp_index - 1];
        } else {
          FMS_DW.nav_cmd = (uint16_T)NAV_Cmd_None;
          qY = FMS_B.wp_index - /*MW:OvSatOk*/ 1U;
          if (qY > FMS_B.wp_index) {
            qY = 0U;
          }

          FMS_B.wp_consume = (uint8_T)qY;
        }
      }
      break;

     case FMS_IN_Loiter_p:
      break;

     case FMS_IN_NextWP:
      if (FMS_DW.nav_cmd == (int32_T)NAV_Cmd_Takeoff) {
        FMS_DW.is_Mission = FMS_IN_Takeoff_d;
        FMS_B.Cmd_In.cur_waypoint[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
        FMS_B.Cmd_In.cur_waypoint[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R;
        FMS_B.Cmd_In.cur_waypoint[2] = FMS_B.BusConversion_InsertedFor_FMSSt.h_R;

        /* Inport: '<Root>/Mission_Data' */
        FMS_B.lla[0] = (real_T)FMS_U.Mission_Data.x[FMS_B.wp_index - 1] * 1.0E-7;
        FMS_B.lla[1] = (real_T)FMS_U.Mission_Data.y[FMS_B.wp_index - 1] * 1.0E-7;
        FMS_B.lla[2] = -(FMS_U.Mission_Data.z[FMS_B.wp_index - 1] + FMS_DW.home
                         [2]);
        FMS_B.llo[0] = FMS_DW.llo[0];
        FMS_B.llo[1] = FMS_DW.llo[1];
        FMS_B.href = 0.0;
        FMS_B.psio = 0.0;

        /* Outputs for Function Call SubSystem: '<S6>/Vehicle.Arm.Auto.Mission.LLA2FLAT' */
        F_VehicleArmAutoMissionLLA2FLAT(FMS_B.lla, FMS_B.llo, FMS_B.href,
          FMS_B.psio, FMS_B.DataTypeConversion,
          &FMS_ConstB.VehicleArmAutoMissionLLA2FLAT);

        /* End of Outputs for SubSystem: '<S6>/Vehicle.Arm.Auto.Mission.LLA2FLAT' */
        FMS_B.Cmd_In.sp_waypoint[0] = FMS_B.DataTypeConversion[0];
        FMS_B.cur_waypoint[0] = FMS_B.Cmd_In.cur_waypoint[0];
        FMS_B.sp_waypoint[0] = FMS_B.Cmd_In.sp_waypoint[0];
        FMS_B.Cmd_In.sp_waypoint[1] = FMS_B.DataTypeConversion[1];
        FMS_B.cur_waypoint[1] = FMS_B.Cmd_In.cur_waypoint[1];
        FMS_B.sp_waypoint[1] = FMS_B.Cmd_In.sp_waypoint[1];
        FMS_B.Cmd_In.sp_waypoint[2] = FMS_B.DataTypeConversion[2];
        FMS_B.cur_waypoint[2] = FMS_B.Cmd_In.cur_waypoint[2];
        FMS_B.sp_waypoint[2] = FMS_B.Cmd_In.sp_waypoint[2];

        /* Outputs for Function Call SubSystem: '<S6>/Vehicle.Arm.Auto.Mission.Takeoff.reachable_wp' */
        /* Sum: '<S504>/Sum' */
        FMS_B.Switch1[0] = FMS_B.sp_waypoint[0] - FMS_B.cur_waypoint[0];
        FMS_B.Switch1[1] = FMS_B.sp_waypoint[1] - FMS_B.cur_waypoint[1];

        /* Gain: '<S504>/Gain' incorporates:
         *  Constant: '<S504>/Constant1'
         *  Product: '<S504>/Divide'
         *  Sum: '<S504>/Sum1'
         */
        rtb_reachable_distance = 1.0F / FMS_PARAM.MC_TAKEOFF_SPEED *
          (FMS_B.sp_waypoint[2] - FMS_B.cur_waypoint[2]) *
          (FMS_PARAM.MC_VEL_XY_LIM / 5.0F);

        /* Sqrt: '<S517>/Sqrt' incorporates:
         *  Math: '<S517>/Square'
         *  Sum: '<S517>/Sum of Elements'
         */
        rtb_Sqrt = sqrtf(FMS_B.Switch1[0] * FMS_B.Switch1[0] + FMS_B.Switch1[1] *
                         FMS_B.Switch1[1]);

        /* Switch: '<S504>/Switch1' incorporates:
         *  Product: '<S504>/Multiply'
         *  Sum: '<S504>/Sum2'
         *  Sum: '<S504>/Sum3'
         */
        if (rtb_Sqrt - rtb_reachable_distance > 0.0F) {
          /* Product: '<S504>/Divide1' */
          rtb_reachable_distance /= rtb_Sqrt;

          /* Saturate: '<S504>/Saturation' */
          if (rtb_reachable_distance > 1.0F) {
            rtb_reachable_distance = 1.0F;
          } else {
            if (rtb_reachable_distance < 0.0F) {
              rtb_reachable_distance = 0.0F;
            }
          }

          /* End of Saturate: '<S504>/Saturation' */
          FMS_B.Switch1[0] = rtb_reachable_distance * FMS_B.Switch1[0] +
            FMS_B.cur_waypoint[0];
          FMS_B.Switch1[1] = rtb_reachable_distance * FMS_B.Switch1[1] +
            FMS_B.cur_waypoint[1];
        } else {
          FMS_B.Switch1[0] = FMS_B.sp_waypoint[0];
          FMS_B.Switch1[1] = FMS_B.sp_waypoint[1];
        }

        /* End of Switch: '<S504>/Switch1' */
        /* End of Outputs for SubSystem: '<S6>/Vehicle.Arm.Auto.Mission.Takeoff.reachable_wp' */
        FMS_B.Cmd_In.sp_waypoint[0] = FMS_B.Switch1[0];
        FMS_B.Cmd_In.sp_waypoint[1] = FMS_B.Switch1[1];
        FMS_B.state = VehicleState_Takeoff;
      } else if (FMS_DW.nav_cmd == (int32_T)NAV_Cmd_Waypoint) {
        FMS_DW.is_Mission = FMS_IN_Waypoint;
        FMS_B.Cmd_In.cur_waypoint[0] = FMS_B.Cmd_In.sp_waypoint[0];
        FMS_B.Cmd_In.cur_waypoint[1] = FMS_B.Cmd_In.sp_waypoint[1];
        FMS_B.Cmd_In.cur_waypoint[2] = FMS_B.Cmd_In.sp_waypoint[2];

        /* Inport: '<Root>/Mission_Data' */
        FMS_B.lla[0] = (real_T)FMS_U.Mission_Data.x[FMS_B.wp_index - 1] * 1.0E-7;
        FMS_B.lla[1] = (real_T)FMS_U.Mission_Data.y[FMS_B.wp_index - 1] * 1.0E-7;
        FMS_B.lla[2] = -(FMS_U.Mission_Data.z[FMS_B.wp_index - 1] + FMS_DW.home
                         [2]);
        FMS_B.llo[0] = FMS_DW.llo[0];
        FMS_B.llo[1] = FMS_DW.llo[1];
        FMS_B.href = 0.0;
        FMS_B.psio = 0.0;

        /* Outputs for Function Call SubSystem: '<S6>/Vehicle.Arm.Auto.Mission.LLA2FLAT' */
        F_VehicleArmAutoMissionLLA2FLAT(FMS_B.lla, FMS_B.llo, FMS_B.href,
          FMS_B.psio, FMS_B.DataTypeConversion,
          &FMS_ConstB.VehicleArmAutoMissionLLA2FLAT);

        /* End of Outputs for SubSystem: '<S6>/Vehicle.Arm.Auto.Mission.LLA2FLAT' */
        FMS_B.Cmd_In.sp_waypoint[0] = FMS_B.DataTypeConversion[0];
        FMS_B.Cmd_In.sp_waypoint[1] = FMS_B.DataTypeConversion[1];
        FMS_B.Cmd_In.sp_waypoint[2] = FMS_B.DataTypeConversion[2];

        /* Inport: '<Root>/Mission_Data' */
        if (FMS_U.Mission_Data.param4[FMS_B.wp_index - 1] >= 0.0F) {
          FMS_B.Cmd_In.set_yaw = FMS_U.Mission_Data.param4[FMS_B.wp_index - 1] /
            180.0F * 3.14159274F;
        } else {
          FMS_B.Cmd_In.set_yaw = atan2f(FMS_B.Cmd_In.sp_waypoint[1] -
            FMS_B.Cmd_In.cur_waypoint[1], FMS_B.Cmd_In.sp_waypoint[0] -
            FMS_B.Cmd_In.cur_waypoint[0]);
        }

        FMS_B.state = VehicleState_Mission;
      } else if (FMS_DW.nav_cmd == (int32_T)NAV_Cmd_SetSpeed) {
        FMS_DW.is_Mission = FMS_IN_SetSpeed;

        /* Inport: '<Root>/Mission_Data' */
        FMS_B.Cmd_In.set_speed = FMS_U.Mission_Data.param2[FMS_B.wp_index - 1];
      } else if (FMS_DW.nav_cmd == (int32_T)NAV_Cmd_Land) {
        FMS_DW.durationLastReferenceTick_1 = FMS_DW.chartAbsoluteTimeCounter;
        FMS_DW.is_Mission = FMS_IN_Land_j;
        FMS_B.Cmd_In.sp_waypoint[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
        FMS_B.Cmd_In.sp_waypoint[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R;
        FMS_B.Cmd_In.sp_waypoint[2] = 0.0F;
        FMS_B.state = VehicleState_Land;
        FMS_DW.condWasTrueAtLastTimeStep_1 = FMS_B.on_ground;
      } else if (FMS_DW.nav_cmd == (int32_T)NAV_Cmd_Return) {
        FMS_DW.is_Mission = FMS_IN_Return_h;
        FMS_B.Cmd_In.sp_waypoint[0] = FMS_DW.home[0];
        FMS_B.Cmd_In.sp_waypoint[1] = FMS_DW.home[1];
        FMS_B.Cmd_In.sp_waypoint[2] = FMS_B.BusConversion_InsertedFor_FMSSt.h_R;
        FMS_B.state = VehicleState_Return;
      } else if (FMS_B.on_ground) {
        FMS_DW.is_Mission = FMS_IN_Disarming;
      } else {
        FMS_DW.is_Mission = FMS_IN_Loiter_p;
        FMS_B.state = VehicleState_Hold;
      }
      break;

     case FMS_IN_Return_h:
      tmp[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R -
        FMS_B.Cmd_In.sp_waypoint[0];
      tmp[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R -
        FMS_B.Cmd_In.sp_waypoint[1];
      if (FMS_norm_c(tmp) < 0.5F) {
        FMS_DW.durationLastReferenceTick_1 = FMS_DW.chartAbsoluteTimeCounter;
        FMS_DW.is_Mission = FMS_IN_Land_j;
        FMS_B.Cmd_In.sp_waypoint[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
        FMS_B.Cmd_In.sp_waypoint[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R;
        FMS_B.Cmd_In.sp_waypoint[2] = 0.0F;
        FMS_B.state = VehicleState_Land;
        FMS_DW.condWasTrueAtLastTimeStep_1 = FMS_B.on_ground;
      }
      break;

     case FMS_IN_SetSpeed:
      tmp_1 = (int32_T)(FMS_B.wp_index + 1U);
      if ((uint32_T)tmp_1 > 255U) {
        tmp_1 = 255;
      }

      FMS_B.wp_index = (uint8_T)tmp_1;
      FMS_DW.is_Mission = FMS_IN_NextWP;

      /* Inport: '<Root>/Mission_Data' */
      if (FMS_B.wp_index <= FMS_U.Mission_Data.valid_items) {
        FMS_DW.nav_cmd = FMS_U.Mission_Data.command[FMS_B.wp_index - 1];
      } else {
        FMS_DW.nav_cmd = (uint16_T)NAV_Cmd_None;
        qY = FMS_B.wp_index - /*MW:OvSatOk*/ 1U;
        if (qY > FMS_B.wp_index) {
          qY = 0U;
        }

        FMS_B.wp_consume = (uint8_T)qY;
      }
      break;

     case FMS_IN_Takeoff_d:
      if (FMS_B.BusConversion_InsertedFor_FMSSt.h_R >= FMS_B.Cmd_In.sp_waypoint
          [2]) {
        tmp[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R -
          FMS_B.Cmd_In.sp_waypoint[0];
        tmp[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R -
          FMS_B.Cmd_In.sp_waypoint[1];

        /* Constant: '<Root>/ACCEPT_R' */
        if (FMS_norm_c(tmp) <= FMS_PARAM.MC_ACCEPT_R) {
          FMS_DW.is_Mission = FMS_IN_Takeoff_Waypoint;
          FMS_B.Cmd_In.cur_waypoint[0] =
            FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
          FMS_B.Cmd_In.cur_waypoint[1] =
            FMS_B.BusConversion_InsertedFor_FMSSt.y_R;
          FMS_B.Cmd_In.cur_waypoint[2] =
            FMS_B.BusConversion_InsertedFor_FMSSt.h_R;

          /* Inport: '<Root>/Mission_Data' */
          FMS_B.lla[0] = (real_T)FMS_U.Mission_Data.x[FMS_B.wp_index - 1] *
            1.0E-7;
          FMS_B.lla[1] = (real_T)FMS_U.Mission_Data.y[FMS_B.wp_index - 1] *
            1.0E-7;
          FMS_B.lla[2] = -(FMS_U.Mission_Data.z[FMS_B.wp_index - 1] +
                           FMS_DW.home[2]);
          FMS_B.llo[0] = FMS_DW.llo[0];
          FMS_B.llo[1] = FMS_DW.llo[1];
          FMS_B.href = 0.0;
          FMS_B.psio = 0.0;

          /* Outputs for Function Call SubSystem: '<S6>/Vehicle.Arm.Auto.Mission.LLA2FLAT' */
          F_VehicleArmAutoMissionLLA2FLAT(FMS_B.lla, FMS_B.llo, FMS_B.href,
            FMS_B.psio, FMS_B.DataTypeConversion,
            &FMS_ConstB.VehicleArmAutoMissionLLA2FLAT);

          /* End of Outputs for SubSystem: '<S6>/Vehicle.Arm.Auto.Mission.LLA2FLAT' */
          FMS_B.Cmd_In.sp_waypoint[0] = FMS_B.DataTypeConversion[0];
          FMS_B.Cmd_In.sp_waypoint[1] = FMS_B.DataTypeConversion[1];
          FMS_B.Cmd_In.sp_waypoint[2] = FMS_B.DataTypeConversion[2];
          FMS_B.state = VehicleState_Mission;
        } else {
          tmp_1 = (int32_T)(FMS_B.wp_index + 1U);
          if ((uint32_T)tmp_1 > 255U) {
            tmp_1 = 255;
          }

          FMS_B.wp_index = (uint8_T)tmp_1;
          FMS_DW.is_Mission = FMS_IN_NextWP;

          /* Inport: '<Root>/Mission_Data' */
          if (FMS_B.wp_index <= FMS_U.Mission_Data.valid_items) {
            FMS_DW.nav_cmd = FMS_U.Mission_Data.command[FMS_B.wp_index - 1];
          } else {
            FMS_DW.nav_cmd = (uint16_T)NAV_Cmd_None;
            qY = FMS_B.wp_index - /*MW:OvSatOk*/ 1U;
            if (qY > FMS_B.wp_index) {
              qY = 0U;
            }

            FMS_B.wp_consume = (uint8_T)qY;
          }
        }
      }
      break;

     case FMS_IN_Takeoff_Waypoint:
      tmp_0[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R -
        FMS_B.Cmd_In.sp_waypoint[0];
      tmp_0[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R -
        FMS_B.Cmd_In.sp_waypoint[1];
      tmp_0[2] = FMS_B.BusConversion_InsertedFor_FMSSt.h_R -
        FMS_B.Cmd_In.sp_waypoint[2];

      /* Constant: '<Root>/ACCEPT_R' */
      if (FMS_norm(tmp_0) <= FMS_PARAM.MC_ACCEPT_R) {
        tmp_1 = (int32_T)(FMS_B.wp_index + 1U);
        if ((uint32_T)tmp_1 > 255U) {
          tmp_1 = 255;
        }

        FMS_B.wp_index = (uint8_T)tmp_1;
        FMS_DW.is_Mission = FMS_IN_NextWP;

        /* Inport: '<Root>/Mission_Data' */
        if (FMS_B.wp_index <= FMS_U.Mission_Data.valid_items) {
          FMS_DW.nav_cmd = FMS_U.Mission_Data.command[FMS_B.wp_index - 1];
        } else {
          FMS_DW.nav_cmd = (uint16_T)NAV_Cmd_None;
          qY = FMS_B.wp_index - /*MW:OvSatOk*/ 1U;
          if (qY > FMS_B.wp_index) {
            qY = 0U;
          }

          FMS_B.wp_consume = (uint8_T)qY;
        }
      }
      break;

     case FMS_IN_Waypoint:
      tmp_0[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R -
        FMS_B.Cmd_In.sp_waypoint[0];
      tmp_0[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R -
        FMS_B.Cmd_In.sp_waypoint[1];
      tmp_0[2] = FMS_B.BusConversion_InsertedFor_FMSSt.h_R -
        FMS_B.Cmd_In.sp_waypoint[2];

      /* Constant: '<Root>/ACCEPT_R' */
      if (FMS_norm(tmp_0) <= FMS_PARAM.MC_ACCEPT_R) {
        FMS_B.Cmd_In.set_speed = 0.0F;
        FMS_B.Cmd_In.set_yaw = -1.0F;

        /* Inport: '<Root>/Mission_Data' */
        if (FMS_U.Mission_Data.param1[FMS_B.wp_index - 1] > 0.0F) {
          FMS_DW.is_Mission = FMS_IN_Hold_d;
          FMS_DW.temporalCounter_i1 = 0U;
          FMS_B.state = VehicleState_Hold;
        } else {
          tmp_1 = (int32_T)(FMS_B.wp_index + 1U);
          if ((uint32_T)tmp_1 > 255U) {
            tmp_1 = 255;
          }

          FMS_B.wp_index = (uint8_T)tmp_1;
          FMS_DW.is_Mission = FMS_IN_NextWP;
          if (FMS_B.wp_index <= FMS_U.Mission_Data.valid_items) {
            FMS_DW.nav_cmd = FMS_U.Mission_Data.command[FMS_B.wp_index - 1];
          } else {
            FMS_DW.nav_cmd = (uint16_T)NAV_Cmd_None;
            qY = FMS_B.wp_index - /*MW:OvSatOk*/ 1U;
            if (qY > FMS_B.wp_index) {
              qY = 0U;
            }

            FMS_B.wp_consume = (uint8_T)qY;
          }
        }
      }
      break;
    }
  }
}

/* Function for Chart: '<Root>/FMS State Machine' */
static real_T FMS_getArmMode(PilotMode pilotMode)
{
  real_T armMode;
  switch (pilotMode) {
   case PilotMode_Manual:
    armMode = 1.0;
    break;

   case PilotMode_Acro:
    armMode = 2.0;
    break;

   case PilotMode_Stabilize:
    armMode = 2.0;
    break;

   case PilotMode_Altitude:
    armMode = 2.0;
    break;

   case PilotMode_Position:
    armMode = 2.0;
    break;

   case PilotMode_Mission:
    armMode = 3.0;
    break;

   case PilotMode_Offboard:
    armMode = 3.0;
    break;

   default:
    armMode = 0.0;
    break;
  }

  return armMode;
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_enter_internal_Auto(void)
{
  uint32_T qY;
  switch (FMS_B.target_mode) {
   case PilotMode_Offboard:
    FMS_DW.is_Auto = FMS_IN_Offboard;
    if (FMS_B.LogicalOperator) {
      FMS_DW.is_Offboard = FMS_IN_Run;
      FMS_B.state = VehicleState_Offboard;
    } else {
      FMS_DW.is_Offboard = FMS_IN_Loiter;
      FMS_B.state = VehicleState_Hold;
    }
    break;

   case PilotMode_Mission:
    FMS_DW.is_Auto = FMS_IN_Mission;
    FMS_DW.llo[0] = FMS_B.BusConversion_InsertedFor_FMSSt.lat_0 *
      57.295779513082323;
    FMS_DW.llo[1] = FMS_B.BusConversion_InsertedFor_FMSSt.lon_0 *
      57.295779513082323;
    FMS_B.Cmd_In.sp_waypoint[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
    FMS_B.Cmd_In.sp_waypoint[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R;
    FMS_B.Cmd_In.sp_waypoint[2] = FMS_B.BusConversion_InsertedFor_FMSSt.h_R;
    FMS_B.Cmd_In.set_speed = 0.0F;
    FMS_B.Cmd_In.set_yaw = -1.0F;
    FMS_DW.is_Mission = FMS_IN_NextWP;

    /* Inport: '<Root>/Mission_Data' */
    if (FMS_B.wp_index <= FMS_U.Mission_Data.valid_items) {
      FMS_DW.nav_cmd = FMS_U.Mission_Data.command[FMS_B.wp_index - 1];
    } else {
      FMS_DW.nav_cmd = (uint16_T)NAV_Cmd_None;
      qY = FMS_B.wp_index - /*MW:OvSatOk*/ 1U;
      if (qY > FMS_B.wp_index) {
        qY = 0U;
      }

      FMS_B.wp_consume = (uint8_T)qY;
    }

    /* End of Inport: '<Root>/Mission_Data' */
    break;

   default:
    FMS_DW.is_Auto = FMS_IN_InvalidAutoMode;
    break;
  }
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_enter_internal_Arm(void)
{
  real_T tmp;
  tmp = FMS_getArmMode(FMS_B.target_mode);
  if (tmp == 3.0) {
    FMS_DW.is_Arm = FMS_IN_Auto;
    FMS_enter_internal_Auto();
  } else if (tmp == 2.0) {
    FMS_DW.is_Arm = FMS_IN_Assist;
    switch (FMS_B.target_mode) {
     case PilotMode_Acro:
      FMS_DW.is_Assist = FMS_IN_Acro;
      FMS_B.state = VehicleState_Acro;
      break;

     case PilotMode_Stabilize:
      FMS_DW.is_Assist = FMS_IN_Stabilize;
      FMS_B.state = VehicleState_Stabilize;
      break;

     case PilotMode_Altitude:
      FMS_DW.is_Assist = FMS_IN_Altitude;
      FMS_B.state = VehicleState_Altitude;
      break;

     case PilotMode_Position:
      FMS_DW.is_Assist = FMS_IN_Position;
      FMS_B.state = VehicleState_Position;
      break;

     default:
      FMS_DW.is_Assist = FMS_IN_InvalidAssistMode;
      break;
    }
  } else if (tmp == 1.0) {
    FMS_DW.is_Arm = FMS_IN_Manual;
    if (FMS_B.target_mode == PilotMode_Manual) {
      FMS_DW.is_Manual = FMS_IN_Manual_g;
      FMS_B.state = VehicleState_Manual;
    } else {
      FMS_DW.is_Manual = FMS_IN_InValidManualMode;
    }
  } else {
    FMS_DW.is_Arm = FMS_IN_InvalidArmMode;
  }
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_SubMode(void)
{
  boolean_T b_sf_internal_predicateOutput;
  real32_T y;
  real32_T scale;
  real32_T absxk;
  real32_T t;
  real_T tmp;
  FMS_B.stick_val[0] = FMS_DW.stick_val[0];
  FMS_B.stick_val[1] = FMS_DW.stick_val[1];
  FMS_B.stick_val[2] = FMS_DW.stick_val[2];
  FMS_B.stick_val[3] = FMS_DW.stick_val[3];
  FMS_B.pilot_cmd = FMS_B.BusConversion_InsertedFor_FMS_f;

  /* Outputs for Function Call SubSystem: '<S6>/Vehicle.StickMoved' */
  /* RelationalOperator: '<S518>/Compare' incorporates:
   *  Abs: '<S506>/Abs'
   *  Constant: '<S518>/Constant'
   *  MinMax: '<S506>/Max'
   *  Sum: '<S506>/Sum'
   */
  FMS_B.Compare_k = (fmax(fmax(fmax(fabs(FMS_B.stick_val[0] -
    FMS_B.pilot_cmd.stick_yaw), fabs(FMS_B.stick_val[1] -
    FMS_B.pilot_cmd.stick_throttle)), fabs(FMS_B.stick_val[2] -
    FMS_B.pilot_cmd.stick_roll)), fabs(FMS_B.stick_val[3] -
    FMS_B.pilot_cmd.stick_pitch)) >= 0.1);

  /* End of Outputs for SubSystem: '<S6>/Vehicle.StickMoved' */
  if ((FMS_B.Compare_k || ((FMS_B.BusConversion_InsertedFor_FMSSt.flag & 212U)
        != 212U)) && (FMS_B.target_mode != PilotMode_None)) {
    if (FMS_getArmMode(FMS_B.target_mode) == 3.0) {
      FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
      FMS_DW.is_Arm = FMS_IN_Auto;
      FMS_enter_internal_Auto();
    } else if (FMS_getArmMode(FMS_B.target_mode) == 2.0) {
      FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
      FMS_DW.is_Arm = FMS_IN_Assist;
      switch (FMS_B.target_mode) {
       case PilotMode_Acro:
        FMS_DW.is_Assist = FMS_IN_Acro;
        FMS_B.state = VehicleState_Acro;
        break;

       case PilotMode_Stabilize:
        FMS_DW.is_Assist = FMS_IN_Stabilize;
        FMS_B.state = VehicleState_Stabilize;
        break;

       case PilotMode_Altitude:
        FMS_DW.is_Assist = FMS_IN_Altitude;
        FMS_B.state = VehicleState_Altitude;
        break;

       case PilotMode_Position:
        FMS_DW.is_Assist = FMS_IN_Position;
        FMS_B.state = VehicleState_Position;
        break;

       default:
        FMS_DW.is_Assist = FMS_IN_InvalidAssistMode;
        break;
      }
    } else if (FMS_getArmMode(FMS_B.target_mode) == 1.0) {
      FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
      FMS_DW.is_Arm = FMS_IN_Manual;
      if (FMS_B.target_mode == PilotMode_Manual) {
        FMS_DW.is_Manual = FMS_IN_Manual_g;
        FMS_B.state = VehicleState_Manual;
      } else {
        FMS_DW.is_Manual = FMS_IN_InValidManualMode;
      }
    } else {
      FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
      FMS_DW.is_Arm = FMS_IN_InvalidArmMode;
    }
  } else {
    switch (FMS_DW.is_SubMode) {
     case FMS_IN_Hold_h:
      if (FMS_sf_msg_pop_M()) {
        b_sf_internal_predicateOutput = ((FMS_DW.M_msgReservedData ==
          FMS_Cmd_Continue) && (FMS_B.target_mode != PilotMode_None));
      } else {
        b_sf_internal_predicateOutput = false;
      }

      if (b_sf_internal_predicateOutput) {
        FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
        FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
        FMS_enter_internal_Arm();
      }
      break;

     case FMS_IN_Land:
      if ((!FMS_B.on_ground) || (!FMS_DW.condWasTrueAtLastTimeStep_1_k)) {
        FMS_DW.durationLastReferenceTick_1_k = FMS_DW.chartAbsoluteTimeCounter;
      }

      FMS_DW.condWasTrueAtLastTimeStep_1_k = FMS_B.on_ground;
      if (FMS_DW.chartAbsoluteTimeCounter - FMS_DW.durationLastReferenceTick_1_k
          >= 500) {
        FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
        FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
        FMS_DW.is_Vehicle = FMS_IN_Disarm;
        FMS_B.state = VehicleState_Disarm;
      }
      break;

     case FMS_IN_Return:
      scale = 1.29246971E-26F;
      absxk = fabsf(FMS_B.BusConversion_InsertedFor_FMSSt.x_R - FMS_DW.home[0]);
      if (absxk > 1.29246971E-26F) {
        y = 1.0F;
        scale = absxk;
      } else {
        t = absxk / 1.29246971E-26F;
        y = t * t;
      }

      absxk = fabsf(FMS_B.BusConversion_InsertedFor_FMSSt.y_R - FMS_DW.home[1]);
      if (absxk > scale) {
        t = scale / absxk;
        y = y * t * t + 1.0F;
        scale = absxk;
      } else {
        t = absxk / scale;
        y += t * t;
      }

      y = scale * sqrtf(y);

      /* Constant: '<Root>/ACCEPT_R' */
      if (y <= FMS_PARAM.MC_ACCEPT_R) {
        FMS_B.Cmd_In.sp_waypoint[0] = FMS_DW.home[0];
        FMS_B.Cmd_In.sp_waypoint[1] = FMS_DW.home[1];
        FMS_B.Cmd_In.sp_waypoint[2] = 0.0F;
        FMS_DW.durationLastReferenceTick_1_k = FMS_DW.chartAbsoluteTimeCounter;
        FMS_DW.is_SubMode = FMS_IN_Land;
        FMS_B.state = VehicleState_Land;
        FMS_DW.condWasTrueAtLastTimeStep_1_k = FMS_B.on_ground;
      }

      /* End of Constant: '<Root>/ACCEPT_R' */
      break;

     case FMS_IN_Takeoff:
      if (FMS_B.BusConversion_InsertedFor_FMSSt.h_R >= FMS_B.Cmd_In.sp_waypoint
          [2]) {
        if (FMS_B.target_mode != PilotMode_None) {
          tmp = FMS_getArmMode(FMS_B.target_mode);
          if (tmp == 3.0) {
            FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
            FMS_DW.is_Arm = FMS_IN_Auto;
            FMS_enter_internal_Auto();
          } else if (tmp == 2.0) {
            FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
            FMS_DW.is_Arm = FMS_IN_Assist;
            switch (FMS_B.target_mode) {
             case PilotMode_Acro:
              FMS_DW.is_Assist = FMS_IN_Acro;
              FMS_B.state = VehicleState_Acro;
              break;

             case PilotMode_Stabilize:
              FMS_DW.is_Assist = FMS_IN_Stabilize;
              FMS_B.state = VehicleState_Stabilize;
              break;

             case PilotMode_Altitude:
              FMS_DW.is_Assist = FMS_IN_Altitude;
              FMS_B.state = VehicleState_Altitude;
              break;

             case PilotMode_Position:
              FMS_DW.is_Assist = FMS_IN_Position;
              FMS_B.state = VehicleState_Position;
              break;

             default:
              FMS_DW.is_Assist = FMS_IN_InvalidAssistMode;
              break;
            }
          } else if (tmp == 1.0) {
            FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
            FMS_DW.is_Arm = FMS_IN_Manual;
            if (FMS_B.target_mode == PilotMode_Manual) {
              FMS_DW.is_Manual = FMS_IN_Manual_g;
              FMS_B.state = VehicleState_Manual;
            } else {
              FMS_DW.is_Manual = FMS_IN_InValidManualMode;
            }
          } else {
            FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
            FMS_DW.is_Arm = FMS_IN_InvalidArmMode;
          }
        } else {
          FMS_DW.is_SubMode = FMS_IN_Hold_h;
          FMS_B.state = VehicleState_Hold;
        }
      }
      break;
    }
  }
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_exit_internal_Arm(void)
{
  if (FMS_DW.is_Arm == FMS_IN_Auto) {
    if (FMS_DW.is_Auto == FMS_IN_Mission) {
      FMS_exit_internal_Mission();
      FMS_DW.is_Auto = FMS_IN_NO_ACTIVE_CHILD_h;
    } else {
      FMS_DW.is_Offboard = FMS_IN_NO_ACTIVE_CHILD_h;
      FMS_DW.is_Auto = FMS_IN_NO_ACTIVE_CHILD_h;
    }

    FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
  } else {
    FMS_DW.is_Assist = FMS_IN_NO_ACTIVE_CHILD_h;
    FMS_DW.is_Manual = FMS_IN_NO_ACTIVE_CHILD_h;
    FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
    FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
  }
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_Arm(void)
{
  boolean_T b_sf_internal_predicateOutput;
  real_T tmp;
  if ((!FMS_B.on_ground) || (!FMS_DW.condWasTrueAtLastTimeStep_1_h)) {
    FMS_DW.durationLastReferenceTick_1_n5 = FMS_DW.chartAbsoluteTimeCounter;
  }

  FMS_DW.condWasTrueAtLastTimeStep_1_h = FMS_B.on_ground;
  if ((FMS_DW.chartAbsoluteTimeCounter - FMS_DW.durationLastReferenceTick_1_n5 >=
       500) && (FMS_B.target_mode != PilotMode_Mission)) {
    FMS_exit_internal_Arm();
    FMS_DW.is_Vehicle = FMS_IN_Disarm;
    FMS_B.state = VehicleState_Disarm;
  } else {
    if (FMS_sf_msg_pop_M()) {
      b_sf_internal_predicateOutput = (FMS_DW.M_msgReservedData == FMS_Cmd_Pause);
    } else {
      b_sf_internal_predicateOutput = false;
    }

    if (b_sf_internal_predicateOutput) {
      FMS_exit_internal_Arm();
      FMS_DW.is_Arm = FMS_IN_SubMode;
      FMS_DW.stick_val[0] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_yaw;
      FMS_DW.stick_val[1] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle;
      FMS_DW.stick_val[2] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_roll;
      FMS_DW.stick_val[3] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_pitch;
      FMS_DW.is_SubMode = FMS_IN_Hold_h;
      FMS_B.state = VehicleState_Hold;
    } else if ((FMS_DW.mode_prev_n != FMS_DW.mode_start_a) && (FMS_B.target_mode
                != PilotMode_None)) {
      tmp = FMS_getArmMode(FMS_B.target_mode);
      if (tmp == 3.0) {
        FMS_exit_internal_Arm();
        FMS_DW.is_Arm = FMS_IN_Auto;
        FMS_enter_internal_Auto();
      } else if (tmp == 2.0) {
        FMS_exit_internal_Arm();
        FMS_DW.is_Arm = FMS_IN_Assist;
        switch (FMS_B.target_mode) {
         case PilotMode_Acro:
          FMS_DW.is_Assist = FMS_IN_Acro;
          FMS_B.state = VehicleState_Acro;
          break;

         case PilotMode_Stabilize:
          FMS_DW.is_Assist = FMS_IN_Stabilize;
          FMS_B.state = VehicleState_Stabilize;
          break;

         case PilotMode_Altitude:
          FMS_DW.is_Assist = FMS_IN_Altitude;
          FMS_B.state = VehicleState_Altitude;
          break;

         case PilotMode_Position:
          FMS_DW.is_Assist = FMS_IN_Position;
          FMS_B.state = VehicleState_Position;
          break;

         default:
          FMS_DW.is_Assist = FMS_IN_InvalidAssistMode;
          break;
        }
      } else if (tmp == 1.0) {
        FMS_exit_internal_Arm();
        FMS_DW.is_Arm = FMS_IN_Manual;
        if (FMS_B.target_mode == PilotMode_Manual) {
          FMS_DW.is_Manual = FMS_IN_Manual_g;
          FMS_B.state = VehicleState_Manual;
        } else {
          FMS_DW.is_Manual = FMS_IN_InValidManualMode;
        }
      } else {
        FMS_exit_internal_Arm();
        FMS_DW.is_Arm = FMS_IN_InvalidArmMode;
      }
    } else {
      if (FMS_sf_msg_pop_M()) {
        b_sf_internal_predicateOutput = (FMS_DW.M_msgReservedData ==
          FMS_Cmd_Land);
      } else {
        b_sf_internal_predicateOutput = false;
      }

      if (b_sf_internal_predicateOutput) {
        FMS_B.Cmd_In.sp_waypoint[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
        FMS_B.Cmd_In.sp_waypoint[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R;
        FMS_B.Cmd_In.sp_waypoint[2] = 0.0F;
        FMS_exit_internal_Arm();
        FMS_DW.is_Arm = FMS_IN_SubMode;
        FMS_DW.stick_val[0] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_yaw;
        FMS_DW.stick_val[1] =
          FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle;
        FMS_DW.stick_val[2] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_roll;
        FMS_DW.stick_val[3] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_pitch;
        FMS_DW.durationLastReferenceTick_1_k = FMS_DW.chartAbsoluteTimeCounter;
        FMS_DW.is_SubMode = FMS_IN_Land;
        FMS_B.state = VehicleState_Land;
        FMS_DW.condWasTrueAtLastTimeStep_1_k = FMS_B.on_ground;
      } else {
        if (FMS_sf_msg_pop_M()) {
          b_sf_internal_predicateOutput = (FMS_DW.M_msgReservedData ==
            FMS_Cmd_Return);
        } else {
          b_sf_internal_predicateOutput = false;
        }

        if (b_sf_internal_predicateOutput) {
          FMS_B.Cmd_In.cur_waypoint[0] =
            FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
          FMS_B.Cmd_In.cur_waypoint[1] =
            FMS_B.BusConversion_InsertedFor_FMSSt.y_R;
          FMS_B.Cmd_In.cur_waypoint[2] =
            FMS_B.BusConversion_InsertedFor_FMSSt.h_R;
          FMS_B.Cmd_In.sp_waypoint[0] = FMS_DW.home[0];
          FMS_B.Cmd_In.sp_waypoint[1] = FMS_DW.home[1];
          FMS_B.Cmd_In.sp_waypoint[2] =
            FMS_B.BusConversion_InsertedFor_FMSSt.h_R;
          FMS_exit_internal_Arm();
          FMS_DW.is_Arm = FMS_IN_SubMode;
          FMS_DW.stick_val[0] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_yaw;
          FMS_DW.stick_val[1] =
            FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle;
          FMS_DW.stick_val[2] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_roll;
          FMS_DW.stick_val[3] =
            FMS_B.BusConversion_InsertedFor_FMS_f.stick_pitch;
          FMS_DW.is_SubMode = FMS_IN_Return;
          FMS_B.state = VehicleState_Return;
        } else {
          switch (FMS_DW.is_Arm) {
           case FMS_IN_Assist:
            if (FMS_B.Compare && ((int32_T)
                                  (FMS_B.BusConversion_InsertedFor_FMSSt.flag &
                                   212U) == 212)) {
              FMS_DW.is_Assist = FMS_IN_NO_ACTIVE_CHILD_h;
              FMS_DW.durationLastReferenceTick_1_n5 =
                FMS_DW.chartAbsoluteTimeCounter;
              FMS_DW.is_Vehicle = FMS_IN_Arm;
              FMS_DW.is_Arm = FMS_IN_SubMode;
              FMS_DW.stick_val[0] =
                FMS_B.BusConversion_InsertedFor_FMS_f.stick_yaw;
              FMS_DW.stick_val[1] =
                FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle;
              FMS_DW.stick_val[2] =
                FMS_B.BusConversion_InsertedFor_FMS_f.stick_roll;
              FMS_DW.stick_val[3] =
                FMS_B.BusConversion_InsertedFor_FMS_f.stick_pitch;
              FMS_DW.is_SubMode = FMS_IN_Hold_h;
              FMS_B.state = VehicleState_Hold;
            } else {
              if (FMS_DW.is_Assist == FMS_IN_InvalidAssistMode) {
                FMS_DW.is_Assist = FMS_IN_NO_ACTIVE_CHILD_h;
                FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
                FMS_DW.is_Vehicle = FMS_IN_Disarm;
                FMS_B.state = VehicleState_Disarm;
              }
            }
            break;

           case FMS_IN_Auto:
            switch (FMS_DW.is_Auto) {
             case FMS_IN_InvalidAutoMode:
              FMS_DW.is_Auto = FMS_IN_NO_ACTIVE_CHILD_h;
              FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
              FMS_DW.is_Vehicle = FMS_IN_Disarm;
              FMS_B.state = VehicleState_Disarm;
              break;

             case FMS_IN_Mission:
              FMS_Mission();
              break;

             case FMS_IN_Offboard:
              switch (FMS_DW.is_Offboard) {
               case FMS_IN_Loiter:
                if (FMS_B.LogicalOperator) {
                  FMS_DW.is_Offboard = FMS_IN_Run;
                  FMS_B.state = VehicleState_Offboard;
                }
                break;

               case FMS_IN_Run:
                if (!FMS_B.LogicalOperator) {
                  FMS_DW.is_Offboard = FMS_IN_Loiter;
                  FMS_B.state = VehicleState_Hold;
                }
                break;
              }
              break;
            }
            break;

           case FMS_IN_InvalidArmMode:
            FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
            FMS_DW.is_Vehicle = FMS_IN_Disarm;
            FMS_B.state = VehicleState_Disarm;
            break;

           case FMS_IN_Manual:
            if (FMS_DW.is_Manual == FMS_IN_InValidManualMode) {
              FMS_DW.is_Manual = FMS_IN_NO_ACTIVE_CHILD_h;
              FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
              FMS_DW.is_Vehicle = FMS_IN_Disarm;
              FMS_B.state = VehicleState_Disarm;
            }
            break;

           case FMS_IN_SubMode:
            FMS_SubMode();
            break;
          }
        }
      }
    }
  }
}

/* Function for Chart: '<Root>/FMS State Machine' */
static real_T FMS_ManualArmEvent(real32_T pilot_cmd_stick_throttle, uint32_T
  pilot_cmd_mode)
{
  real_T trigger;
  trigger = 0.0;
  switch (pilot_cmd_mode) {
   case PilotMode_Manual:
   case PilotMode_Acro:
   case PilotMode_Stabilize:
    if (pilot_cmd_stick_throttle > -0.7) {
      trigger = 1.0;
    }
    break;

   case PilotMode_Altitude:
   case PilotMode_Position:
    if (pilot_cmd_stick_throttle > 0.1) {
      trigger = 1.0;
    }
    break;
  }

  return trigger;
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_Vehicle(void)
{
  boolean_T sf_internal_predicateOutput;
  int32_T b_previousEvent;
  int32_T tmp;
  boolean_T guard1 = false;
  boolean_T guard2 = false;
  boolean_T guard3 = false;
  boolean_T guard4 = false;
  boolean_T guard5 = false;
  if (FMS_DW.mission_timestamp_prev != FMS_DW.mission_timestamp_start) {
    FMS_B.wp_consume = 0U;
    FMS_B.wp_index = 1U;
  }

  if (FMS_sf_msg_pop_M()) {
    sf_internal_predicateOutput = (FMS_DW.M_msgReservedData == FMS_Cmd_Disarm);
  } else {
    sf_internal_predicateOutput = false;
  }

  if (sf_internal_predicateOutput) {
    switch (FMS_DW.is_Vehicle) {
     case FMS_IN_Arm:
      FMS_exit_internal_Arm();
      FMS_DW.is_Vehicle = FMS_IN_NO_ACTIVE_CHILD_h;
      break;

     case FMS_IN_Standby:
      FMS_DW.prep_takeoff = 0.0;
      sf_internal_predicateOutput = (FMS_DW.prep_takeoff == 1.0);
      if ((!sf_internal_predicateOutput) ||
          (!FMS_DW.condWasTrueAtLastTimeStep_1_b)) {
        FMS_DW.durationLastReferenceTick_1_n = FMS_DW.chartAbsoluteTimeCounter;
      }

      FMS_DW.condWasTrueAtLastTimeStep_1_b = sf_internal_predicateOutput;
      FMS_DW.prep_mission_takeoff = 0.0;
      sf_internal_predicateOutput = (FMS_DW.prep_mission_takeoff == 1.0);
      if ((!sf_internal_predicateOutput) || (!FMS_DW.condWasTrueAtLastTimeStep_2))
      {
        FMS_DW.durationLastReferenceTick_2 = FMS_DW.chartAbsoluteTimeCounter;
      }

      FMS_DW.condWasTrueAtLastTimeStep_2 = sf_internal_predicateOutput;
      FMS_DW.is_Vehicle = FMS_IN_NO_ACTIVE_CHILD_h;
      break;

     default:
      FMS_DW.is_Vehicle = FMS_IN_NO_ACTIVE_CHILD_h;
      break;
    }

    FMS_DW.is_Vehicle = FMS_IN_Disarm;
    FMS_B.state = VehicleState_Disarm;
  } else {
    guard1 = false;
    guard2 = false;
    switch (FMS_DW.is_Vehicle) {
     case FMS_IN_Arm:
      FMS_Arm();
      break;

     case FMS_IN_Disarm:
      if (FMS_sf_msg_pop_M()) {
        sf_internal_predicateOutput = (FMS_DW.M_msgReservedData ==
          FMS_Cmd_PreArm);
      } else {
        sf_internal_predicateOutput = false;
      }

      if (sf_internal_predicateOutput) {
        guard1 = true;
      } else {
        if (FMS_sf_msg_pop_M()) {
          sf_internal_predicateOutput = (FMS_DW.M_msgReservedData ==
            FMS_Cmd_Takeoff);
        } else {
          sf_internal_predicateOutput = false;
        }

        if (sf_internal_predicateOutput) {
          FMS_DW.prep_takeoff = 1.0;
          sf_internal_predicateOutput = (FMS_DW.prep_takeoff == 1.0);
          if ((!sf_internal_predicateOutput) ||
              (!FMS_DW.condWasTrueAtLastTimeStep_1_b)) {
            FMS_DW.durationLastReferenceTick_1_n =
              FMS_DW.chartAbsoluteTimeCounter;
          }

          FMS_DW.condWasTrueAtLastTimeStep_1_b = sf_internal_predicateOutput;
          guard1 = true;
        }
      }
      break;

     case FMS_IN_Standby:
      sf_internal_predicateOutput = (FMS_DW.prep_takeoff == 1.0);
      if ((!sf_internal_predicateOutput) ||
          (!FMS_DW.condWasTrueAtLastTimeStep_1_b)) {
        FMS_DW.durationLastReferenceTick_1_n = FMS_DW.chartAbsoluteTimeCounter;
      }

      FMS_DW.condWasTrueAtLastTimeStep_1_b = sf_internal_predicateOutput;
      if (FMS_DW.chartAbsoluteTimeCounter - FMS_DW.durationLastReferenceTick_1_n
          >= 500) {
        guard2 = true;
      } else {
        if (FMS_sf_msg_pop_M()) {
          sf_internal_predicateOutput = (FMS_DW.M_msgReservedData ==
            FMS_Cmd_Takeoff);
        } else {
          sf_internal_predicateOutput = false;
        }

        if (sf_internal_predicateOutput) {
          guard2 = true;
        } else if ((FMS_DW.temporalCounter_i1 >= 2500U) || (FMS_DW.sfEvent ==
                    FMS_event_DisarmEvent)) {
          FMS_DW.prep_takeoff = 0.0;
          sf_internal_predicateOutput = (FMS_DW.prep_takeoff == 1.0);
          if ((!sf_internal_predicateOutput) ||
              (!FMS_DW.condWasTrueAtLastTimeStep_1_b)) {
            FMS_DW.durationLastReferenceTick_1_n =
              FMS_DW.chartAbsoluteTimeCounter;
          }

          FMS_DW.condWasTrueAtLastTimeStep_1_b = sf_internal_predicateOutput;
          FMS_DW.prep_mission_takeoff = 0.0;
          sf_internal_predicateOutput = (FMS_DW.prep_mission_takeoff == 1.0);
          if ((!sf_internal_predicateOutput) ||
              (!FMS_DW.condWasTrueAtLastTimeStep_2)) {
            FMS_DW.durationLastReferenceTick_2 = FMS_DW.chartAbsoluteTimeCounter;
          }

          FMS_DW.condWasTrueAtLastTimeStep_2 = sf_internal_predicateOutput;
          FMS_DW.is_Vehicle = FMS_IN_Disarm;
          FMS_B.state = VehicleState_Disarm;
        } else {
          sf_internal_predicateOutput = (FMS_DW.prep_mission_takeoff == 1.0);
          if ((!sf_internal_predicateOutput) ||
              (!FMS_DW.condWasTrueAtLastTimeStep_2)) {
            FMS_DW.durationLastReferenceTick_2 = FMS_DW.chartAbsoluteTimeCounter;
          }

          FMS_DW.condWasTrueAtLastTimeStep_2 = sf_internal_predicateOutput;
          if ((FMS_DW.chartAbsoluteTimeCounter -
               FMS_DW.durationLastReferenceTick_2 >= 500) || ((FMS_B.target_mode
                == PilotMode_Offboard) && FMS_B.LogicalOperator &&
               (FMS_DW.prep_takeoff != 1.0)) || ((FMS_ManualArmEvent
                (FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle,
                 FMS_B.BusConversion_InsertedFor_FMS_f.mode) == 1.0) &&
               ((FMS_B.target_mode != PilotMode_None) && (FMS_DW.prep_takeoff !=
                 1.0)))) {
            FMS_DW.prep_takeoff = 0.0;
            sf_internal_predicateOutput = (FMS_DW.prep_takeoff == 1.0);
            if ((!sf_internal_predicateOutput) ||
                (!FMS_DW.condWasTrueAtLastTimeStep_1_b)) {
              FMS_DW.durationLastReferenceTick_1_n =
                FMS_DW.chartAbsoluteTimeCounter;
            }

            FMS_DW.condWasTrueAtLastTimeStep_1_b = sf_internal_predicateOutput;
            FMS_DW.prep_mission_takeoff = 0.0;
            sf_internal_predicateOutput = (FMS_DW.prep_mission_takeoff == 1.0);
            if ((!sf_internal_predicateOutput) ||
                (!FMS_DW.condWasTrueAtLastTimeStep_2)) {
              FMS_DW.durationLastReferenceTick_2 =
                FMS_DW.chartAbsoluteTimeCounter;
            }

            FMS_DW.condWasTrueAtLastTimeStep_2 = sf_internal_predicateOutput;
            FMS_DW.durationLastReferenceTick_1_n5 =
              FMS_DW.chartAbsoluteTimeCounter;
            FMS_DW.is_Vehicle = FMS_IN_Arm;
            FMS_DW.condWasTrueAtLastTimeStep_1_h = FMS_B.on_ground;
            FMS_enter_internal_Arm();
          }
        }
      }
      break;
    }

    if (guard2) {
      FMS_B.Cmd_In.cur_waypoint[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
      FMS_B.Cmd_In.cur_waypoint[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R;
      FMS_B.Cmd_In.cur_waypoint[2] = FMS_B.BusConversion_InsertedFor_FMSSt.h_R;
      FMS_B.xy_R[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
      FMS_B.xy_R[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R;

      /* Outputs for Function Call SubSystem: '<S6>/Vehicle.PrepTakeoff' */
      /* Reshape: '<S505>/Reshape' incorporates:
       *  Constant: '<S505>/Constant'
       */
      FMS_B.Reshape[0] = FMS_B.xy_R[0];
      FMS_B.Reshape[1] = FMS_B.xy_R[1];
      FMS_B.Reshape[2] = FMS_PARAM.MC_TAKEOFF_H;

      /* End of Outputs for SubSystem: '<S6>/Vehicle.PrepTakeoff' */
      FMS_B.Cmd_In.sp_waypoint[0] = FMS_B.Reshape[0];
      FMS_B.Cmd_In.sp_waypoint[1] = FMS_B.Reshape[1];
      FMS_B.Cmd_In.sp_waypoint[2] = FMS_B.Reshape[2];
      FMS_B.Cmd_In.sp_waypoint[2] += FMS_DW.home[2];
      FMS_DW.prep_takeoff = 0.0;
      sf_internal_predicateOutput = (FMS_DW.prep_takeoff == 1.0);
      if ((!sf_internal_predicateOutput) ||
          (!FMS_DW.condWasTrueAtLastTimeStep_1_b)) {
        FMS_DW.durationLastReferenceTick_1_n = FMS_DW.chartAbsoluteTimeCounter;
      }

      FMS_DW.condWasTrueAtLastTimeStep_1_b = sf_internal_predicateOutput;
      FMS_DW.prep_mission_takeoff = 0.0;
      sf_internal_predicateOutput = (FMS_DW.prep_mission_takeoff == 1.0);
      if ((!sf_internal_predicateOutput) || (!FMS_DW.condWasTrueAtLastTimeStep_2))
      {
        FMS_DW.durationLastReferenceTick_2 = FMS_DW.chartAbsoluteTimeCounter;
      }

      FMS_DW.condWasTrueAtLastTimeStep_2 = sf_internal_predicateOutput;
      FMS_DW.durationLastReferenceTick_1_n5 = FMS_DW.chartAbsoluteTimeCounter;
      FMS_DW.is_Vehicle = FMS_IN_Arm;
      FMS_DW.condWasTrueAtLastTimeStep_1_h = FMS_B.on_ground;
      FMS_DW.is_Arm = FMS_IN_SubMode;
      FMS_DW.stick_val[0] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_yaw;
      FMS_DW.stick_val[1] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle;
      FMS_DW.stick_val[2] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_roll;
      FMS_DW.stick_val[3] = FMS_B.BusConversion_InsertedFor_FMS_f.stick_pitch;
      FMS_DW.is_SubMode = FMS_IN_Takeoff;
      FMS_B.state = VehicleState_Takeoff;
    }

    if (guard1) {
      FMS_DW.condWasTrueAtLastTimeStep_2 = false;
      FMS_DW.durationLastReferenceTick_2 = FMS_DW.chartAbsoluteTimeCounter;
      FMS_DW.condWasTrueAtLastTimeStep_1_b = false;
      FMS_DW.durationLastReferenceTick_1_n = FMS_DW.chartAbsoluteTimeCounter;
      FMS_DW.is_Vehicle = FMS_IN_Standby;
      FMS_DW.temporalCounter_i1 = 0U;
      guard3 = false;
      guard4 = false;
      guard5 = false;
      if (FMS_B.target_mode == PilotMode_Mission) {
        if ((FMS_B.wp_index <= FMS_U.Mission_Data.valid_items) &&
            (FMS_U.Mission_Data.command[FMS_B.wp_index - 1] == (int32_T)
             NAV_Cmd_Takeoff)) {
          guard5 = true;
        } else {
          b_previousEvent = (int32_T)(FMS_B.wp_index + 1U);
          tmp = b_previousEvent;
          if ((uint32_T)b_previousEvent > 255U) {
            tmp = 255;
          }

          if ((tmp <= FMS_U.Mission_Data.valid_items) &&
              (FMS_U.Mission_Data.command[FMS_B.wp_index - 1] == (int32_T)
               NAV_Cmd_SetSpeed)) {
            if ((uint32_T)b_previousEvent > 255U) {
              b_previousEvent = 255;
            }

            if (FMS_U.Mission_Data.command[b_previousEvent - 1] == (int32_T)
                NAV_Cmd_Takeoff) {
              guard5 = true;
            } else {
              guard4 = true;
            }
          } else {
            guard4 = true;
          }
        }
      } else {
        guard3 = true;
      }

      if (guard5) {
        FMS_DW.prep_mission_takeoff = 1.0;
        FMS_DW.condWasTrueAtLastTimeStep_2 = (FMS_DW.prep_mission_takeoff == 1.0);
        FMS_DW.prep_takeoff = 0.0;
        FMS_DW.condWasTrueAtLastTimeStep_1_b = (FMS_DW.prep_takeoff == 1.0);
        guard3 = true;
      }

      if (guard4) {
        b_previousEvent = FMS_DW.sfEvent;
        FMS_DW.sfEvent = FMS_event_DisarmEvent;

        /* Chart: '<Root>/FMS State Machine' */
        FMS_c11_FMS();
        FMS_DW.sfEvent = b_previousEvent;
        if (FMS_DW.is_Vehicle != FMS_IN_Standby) {
        } else {
          guard3 = true;
        }
      }

      if (guard3) {
        FMS_DW.home[0] = FMS_B.BusConversion_InsertedFor_FMSSt.x_R;
        FMS_DW.home[1] = FMS_B.BusConversion_InsertedFor_FMSSt.y_R;
        FMS_DW.home[2] = FMS_B.BusConversion_InsertedFor_FMSSt.h_R;
        FMS_DW.home[3] = FMS_B.BusConversion_InsertedFor_FMSSt.psi;
        FMS_B.state = VehicleState_Standby;
      }

      if (FMS_DW.is_Vehicle == FMS_IN_Standby) {
        sf_internal_predicateOutput = (FMS_DW.prep_takeoff == 1.0);
        if ((!sf_internal_predicateOutput) ||
            (!FMS_DW.condWasTrueAtLastTimeStep_1_b)) {
          FMS_DW.durationLastReferenceTick_1_n = FMS_DW.chartAbsoluteTimeCounter;
        }

        FMS_DW.condWasTrueAtLastTimeStep_1_b = sf_internal_predicateOutput;
        sf_internal_predicateOutput = (FMS_DW.prep_mission_takeoff == 1.0);
        if ((!sf_internal_predicateOutput) ||
            (!FMS_DW.condWasTrueAtLastTimeStep_2)) {
          FMS_DW.durationLastReferenceTick_2 = FMS_DW.chartAbsoluteTimeCounter;
        }

        FMS_DW.condWasTrueAtLastTimeStep_2 = sf_internal_predicateOutput;
      }
    }
  }
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_c11_FMS(void)
{
  int32_T b_previousEvent;

  /* Chart: '<Root>/FMS State Machine' incorporates:
   *  Inport: '<Root>/Mission_Data'
   */
  if (FMS_DW.is_active_c11_FMS == 0U) {
    FMS_DW.mission_timestamp_prev = FMS_U.Mission_Data.timestamp;
    FMS_DW.mission_timestamp_start = FMS_U.Mission_Data.timestamp;
    FMS_DW.cmd_prev = FMS_B.Switch1_c;
    FMS_DW.cmd_start = FMS_B.Switch1_c;
    FMS_DW.mode_prev_n = FMS_B.target_mode;
    FMS_DW.mode_start_a = FMS_B.target_mode;
    FMS_DW.chartAbsoluteTimeCounter = 0;
    FMS_DW.is_active_c11_FMS = 1U;
    FMS_DW.is_active_Command_Listener = 1U;
    FMS_DW.is_Command_Listener = FMS_IN_Listen;
    FMS_DW.is_active_Combo_Stick = 1U;
    FMS_DW.durationLastReferenceTick_2_n = FMS_DW.chartAbsoluteTimeCounter;
    FMS_DW.durationLastReferenceTick_1_b = FMS_DW.chartAbsoluteTimeCounter;
    FMS_DW.is_Combo_Stick = FMS_IN_Idle;
    FMS_DW.condWasTrueAtLastTimeStep_1_h0 = FMS_DW.br;
    FMS_DW.condWasTrueAtLastTimeStep_2_b = FMS_DW.bl;
    FMS_DW.is_active_Lost_Return = 1U;
    FMS_DW.is_Lost_Return = FMS_IN_Connect;
    FMS_DW.is_active_Vehicle = 1U;
    FMS_DW.is_Vehicle = FMS_IN_Disarm;
    FMS_B.state = VehicleState_Disarm;
  } else {
    if (FMS_DW.is_active_Command_Listener != 0U) {
      switch (FMS_DW.is_Command_Listener) {
       case FMS_IN_Check:
        if (FMS_DW.valid_cmd) {
          FMS_DW.is_Command_Listener = FMS_IN_Send;
          FMS_DW.M_msgReservedData = FMS_DW.save_cmd;
          FMS_sf_msg_send_M();
        } else {
          FMS_DW.is_Command_Listener = FMS_IN_Listen;
        }
        break;

       case FMS_IN_Listen:
        if ((FMS_DW.cmd_prev != FMS_DW.cmd_start) && (FMS_B.Switch1_c !=
             FMS_Cmd_None)) {
          FMS_DW.save_cmd = FMS_B.Switch1_c;
          FMS_DW.is_Command_Listener = FMS_IN_Check;
          FMS_DW.valid_cmd = FMS_CheckCmdValid(FMS_DW.save_cmd,
            FMS_B.target_mode, FMS_B.BusConversion_InsertedFor_FMSSt.flag,
            FMS_B.Add);
        }
        break;

       case FMS_IN_Send:
        FMS_DW.is_Command_Listener = FMS_IN_Listen;
        break;
      }
    }

    if (FMS_DW.is_active_Combo_Stick != 0U) {
      switch (FMS_DW.is_Combo_Stick) {
       case FMS_IN_Arm:
        if (!FMS_BottomRight(FMS_B.BusConversion_InsertedFor_FMS_f.stick_yaw,
                             FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle))
        {
          FMS_DW.durationLastReferenceTick_2_n = FMS_DW.chartAbsoluteTimeCounter;
          FMS_DW.durationLastReferenceTick_1_b = FMS_DW.chartAbsoluteTimeCounter;
          FMS_DW.is_Combo_Stick = FMS_IN_Idle;
          FMS_DW.condWasTrueAtLastTimeStep_1_h0 = FMS_DW.br;
          FMS_DW.condWasTrueAtLastTimeStep_2_b = FMS_DW.bl;
        }
        break;

       case FMS_IN_Disarm:
        if (!FMS_BottomLeft(FMS_B.BusConversion_InsertedFor_FMS_f.stick_yaw,
                            FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle))
        {
          FMS_DW.durationLastReferenceTick_2_n = FMS_DW.chartAbsoluteTimeCounter;
          FMS_DW.durationLastReferenceTick_1_b = FMS_DW.chartAbsoluteTimeCounter;
          FMS_DW.is_Combo_Stick = FMS_IN_Idle;
          FMS_DW.condWasTrueAtLastTimeStep_1_h0 = FMS_DW.br;
          FMS_DW.condWasTrueAtLastTimeStep_2_b = FMS_DW.bl;
        }
        break;

       case FMS_IN_Idle:
        if ((!FMS_DW.br) || (!FMS_DW.condWasTrueAtLastTimeStep_1_h0)) {
          FMS_DW.durationLastReferenceTick_1_b = FMS_DW.chartAbsoluteTimeCounter;
        }

        FMS_DW.condWasTrueAtLastTimeStep_1_h0 = FMS_DW.br;
        if (FMS_DW.chartAbsoluteTimeCounter -
            FMS_DW.durationLastReferenceTick_1_b > 375) {
          FMS_DW.is_Combo_Stick = FMS_IN_Arm;
          FMS_DW.M_msgReservedData = FMS_Cmd_PreArm;
          FMS_sf_msg_send_M();
        } else {
          if ((!FMS_DW.bl) || (!FMS_DW.condWasTrueAtLastTimeStep_2_b)) {
            FMS_DW.durationLastReferenceTick_2_n =
              FMS_DW.chartAbsoluteTimeCounter;
          }

          FMS_DW.condWasTrueAtLastTimeStep_2_b = FMS_DW.bl;
          if (FMS_DW.chartAbsoluteTimeCounter -
              FMS_DW.durationLastReferenceTick_2_n > 375) {
            FMS_DW.is_Combo_Stick = FMS_IN_Disarm;
            b_previousEvent = FMS_DW.sfEvent;
            FMS_DW.sfEvent = FMS_event_DisarmEvent;
            if (FMS_DW.is_active_Vehicle != 0U) {
              FMS_Vehicle();
            }

            FMS_DW.sfEvent = b_previousEvent;
          } else {
            FMS_DW.bl = FMS_BottomLeft
              (FMS_B.BusConversion_InsertedFor_FMS_f.stick_yaw,
               FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle);
            if ((!FMS_DW.bl) || (!FMS_DW.condWasTrueAtLastTimeStep_2_b)) {
              FMS_DW.durationLastReferenceTick_2_n =
                FMS_DW.chartAbsoluteTimeCounter;
            }

            FMS_DW.condWasTrueAtLastTimeStep_2_b = FMS_DW.bl;
            FMS_DW.br = FMS_BottomRight
              (FMS_B.BusConversion_InsertedFor_FMS_f.stick_yaw,
               FMS_B.BusConversion_InsertedFor_FMS_f.stick_throttle);
            if ((!FMS_DW.br) || (!FMS_DW.condWasTrueAtLastTimeStep_1_h0)) {
              FMS_DW.durationLastReferenceTick_1_b =
                FMS_DW.chartAbsoluteTimeCounter;
            }

            FMS_DW.condWasTrueAtLastTimeStep_1_h0 = FMS_DW.br;
          }
        }
        break;
      }
    }

    if (FMS_DW.is_active_Lost_Return != 0U) {
      switch (FMS_DW.is_Lost_Return) {
       case FMS_IN_Connect:
        if (FMS_B.LogicalOperator2) {
          FMS_DW.is_Lost_Return = FMS_IN_Lost;
          if ((FMS_B.BusConversion_InsertedFor_FMSSt.flag & 221U) != 0U) {
            FMS_DW.M_msgReservedData = FMS_Cmd_Return;
            FMS_sf_msg_send_M();
          }
        }
        break;

       case FMS_IN_Lost:
        if (!FMS_B.LogicalOperator2) {
          FMS_DW.is_Lost_Return = FMS_IN_Connect;
        }
        break;
      }
    }

    if (FMS_DW.is_active_Vehicle != 0U) {
      FMS_Vehicle();
    }
  }

  /* End of Chart: '<Root>/FMS State Machine' */
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void FMS_sf_msg_discard_M(void)
{
  if (FMS_DW.M_isValid) {
    FMS_DW.M_isValid = false;
  }
}

real32_T rt_remf(real32_T u0, real32_T u1)
{
  real32_T y;
  real32_T q;
  if ((u1 != 0.0F) && (u1 != truncf(u1))) {
    q = fabsf(u0 / u1);
    if (fabsf(q - floorf(q + 0.5F)) <= FLT_EPSILON * q) {
      y = 0.0F;
    } else {
      y = fmodf(u0, u1);
    }
  } else {
    y = fmodf(u0, u1);
  }

  return y;
}

void FMS_initQueue(Queue_FMS_Cmd *q, QueuePolicy_T policy, int32_T capacity,
                   Msg_FMS_Cmd *qPool)
{
  q->fPolicy = policy;
  q->fCapacity = capacity;
  q->fHead = -1;
  q->fTail = -1;
  q->fArray = qPool;
}

/* Function for Chart: '<Root>/FMS State Machine' */
static void initialize_msg_local_queues_for(void)
{
  FMS_initQueue((Queue_FMS_Cmd *)&FMS_DW.Queue_FMS_Cmd_b, MSG_FIFO_QUEUE, 10,
                (Msg_FMS_Cmd *)&FMS_DW.Msg_FMS_Cmd_i[1]);
}

/* Model step function */
void FMS_step(void)
{
  real32_T B;
  real32_T D;
  FMS_Cmd rtb_DataTypeConversion1_m;
  boolean_T rtb_FixPtRelationalOperator_me;
  real32_T rtb_Saturation_n;
  real32_T rtb_Transpose[9];
  real32_T rtb_MatrixConcatenate3[3];
  real32_T rtb_Multiply_ft[3];
  uint16_T rtb_Divide_dr;
  uint8_T rtb_Switch_ga;
  int8_T rtPrevAction;
  real32_T rtb_Add3_f;
  real32_T rtb_Subtract3_bq;
  real32_T rtb_Add4_d;
  boolean_T rtb_Compare_on;
  boolean_T rtb_LogicalOperator_aa;
  real32_T rtb_Switch2_m;
  real32_T rtb_Integrator1_a;
  MotionState rtb_state_c;
  MotionState rtb_state_l;
  MotionState rtb_state_ki;
  real_T rtb_Switch1_p;
  real_T rtb_Gain;
  real_T rtb_Sum3;
  uint16_T rtb_y_md;
  uint16_T rtb_y_c1;
  real32_T rtb_VectorConcatenate_e[9];
  real32_T rtb_Gain_hc;
  boolean_T rtb_LogicalOperator_a4;
  real32_T rtb_Sum_ff[2];
  real32_T rtb_TmpSignalConversionAtMath_c[3];
  real32_T rtb_Transpose_0[3];
  boolean_T tmp[3];
  real32_T tmp_0[3];
  boolean_T tmp_1[3];
  boolean_T tmp_2[3];
  int32_T rtb_Compare_bv_0;
  real32_T rtb_MathFunction_p_idx_1;
  real32_T rtb_MathFunction_p_idx_0;
  real32_T rtb_MathFunction_h_idx_1;
  real32_T rtb_MathFunction_h_idx_0;
  real32_T rtb_Switch_mp_idx_2;
  real32_T rtb_Switch_mp_idx_1;
  real32_T rtb_Switch_f3_idx_2;
  real32_T rtb_Switch_f3_idx_1;
  real32_T rtb_MathFunction_f_idx_2;
  real32_T rtb_MathFunction_f_idx_1;
  real32_T rtb_Switch_mp_idx_0;
  real32_T rtb_Switch_f3_idx_0;
  real32_T rtb_Divide_l_idx_2;
  real_T rtb_Multiply_l5_idx_0;
  FMS_Error tmp_3;
  FMS_Error tmp_4;
  real32_T u1_tmp;
  real32_T rtb_Sum_k_tmp;
  boolean_T guard1 = false;

  /* DataTypeConversion: '<S14>/Data Type Conversion1' incorporates:
   *  Inport: '<Root>/GCS_Cmd'
   */
  rtb_DataTypeConversion1_m = (FMS_Cmd)FMS_U.GCS_Cmd.cmd_1;

  /* Switch: '<S14>/Switch1' incorporates:
   *  Constant: '<S14>/Constant1'
   *  DataTypeConversion: '<S14>/Data Type Conversion2'
   *  Inport: '<Root>/GCS_Cmd'
   *  Inport: '<Root>/Pilot_Cmd'
   *  RelationalOperator: '<S19>/FixPt Relational Operator'
   *  RelationalOperator: '<S20>/FixPt Relational Operator'
   *  Switch: '<S14>/Switch2'
   *  UnitDelay: '<S19>/Delay Input1'
   *  UnitDelay: '<S20>/Delay Input1'
   *
   * Block description for '<S19>/Delay Input1':
   *
   *  Store in Global RAM
   *
   * Block description for '<S20>/Delay Input1':
   *
   *  Store in Global RAM
   */
  if (FMS_U.Pilot_Cmd.cmd_1 != FMS_DW.DelayInput1_DSTATE) {
    FMS_B.Switch1_c = (FMS_Cmd)FMS_U.Pilot_Cmd.cmd_1;
  } else if (FMS_U.GCS_Cmd.cmd_1 != FMS_DW.DelayInput1_DSTATE_p) {
    /* Switch: '<S14>/Switch2' */
    FMS_B.Switch1_c = rtb_DataTypeConversion1_m;
  } else {
    FMS_B.Switch1_c = FMS_Cmd_None;
  }

  /* End of Switch: '<S14>/Switch1' */

  /* DiscreteIntegrator: '<S13>/Discrete-Time Integrator1' incorporates:
   *  Inport: '<Root>/Pilot_Cmd'
   *  RelationalOperator: '<S17>/FixPt Relational Operator'
   *  UnitDelay: '<S17>/Delay Input1'
   *
   * Block description for '<S17>/Delay Input1':
   *
   *  Store in Global RAM
   */
  if (FMS_U.Pilot_Cmd.timestamp != FMS_DW.DelayInput1_DSTATE_a) {
    FMS_DW.DiscreteTimeIntegrator1_DSTAT_b = 0U;
  }

  /* Switch: '<S15>/Switch' incorporates:
   *  Constant: '<S16>/Constant'
   *  Constant: '<S22>/Constant'
   *  Constant: '<S23>/Constant'
   *  DataTypeConversion: '<S15>/Data Type Conversion2'
   *  Delay: '<S15>/Delay'
   *  DiscreteIntegrator: '<S13>/Discrete-Time Integrator1'
   *  Inport: '<Root>/GCS_Cmd'
   *  Inport: '<Root>/Pilot_Cmd'
   *  Logic: '<S15>/Logical Operator'
   *  Logic: '<S15>/Logical Operator1'
   *  RelationalOperator: '<S16>/Compare'
   *  RelationalOperator: '<S22>/Compare'
   *  RelationalOperator: '<S23>/Compare'
   *  RelationalOperator: '<S24>/FixPt Relational Operator'
   *  Switch: '<S15>/Switch1'
   *  UnitDelay: '<S24>/Delay Input1'
   *
   * Block description for '<S24>/Delay Input1':
   *
   *  Store in Global RAM
   */
  if ((FMS_U.Pilot_Cmd.mode != 0U) && (FMS_DW.DiscreteTimeIntegrator1_DSTAT_b <
       500U)) {
    FMS_DW.Delay_DSTATE_cn = (PilotMode)FMS_U.Pilot_Cmd.mode;
  } else {
    if ((FMS_U.GCS_Cmd.mode != FMS_DW.DelayInput1_DSTATE_f) &&
        (FMS_U.GCS_Cmd.mode != 0U)) {
      /* Switch: '<S15>/Switch1' incorporates:
       *  DataTypeConversion: '<S15>/Data Type Conversion1'
       *  Delay: '<S15>/Delay'
       *  Inport: '<Root>/GCS_Cmd'
       */
      FMS_DW.Delay_DSTATE_cn = (PilotMode)FMS_U.GCS_Cmd.mode;
    }
  }

  /* End of Switch: '<S15>/Switch' */

  /* Chart: '<Root>/SafeMode' incorporates:
   *  Delay: '<S15>/Delay'
   *  Inport: '<Root>/INS_Out'
   */
  FMS_DW.mode_prev = FMS_DW.mode_start;
  FMS_DW.mode_start = FMS_DW.Delay_DSTATE_cn;
  FMS_DW.flag_prev = FMS_DW.flag_start;
  FMS_DW.flag_start = FMS_U.INS_Out.flag;
  if (FMS_DW.is_active_c1_FMS == 0U) {
    FMS_DW.mode_prev = FMS_DW.Delay_DSTATE_cn;
    FMS_DW.flag_prev = FMS_U.INS_Out.flag;
    FMS_DW.is_active_c1_FMS = 1U;
    FMS_enter_internal_c1_FMS();
  } else {
    FMS_Mode();
  }

  /* End of Chart: '<Root>/SafeMode' */

  /* BusCreator: '<Root>/BusConversion_InsertedFor_FMS State Machine_at_inport_2' incorporates:
   *  Inport: '<Root>/Pilot_Cmd'
   */
  FMS_B.BusConversion_InsertedFor_FMS_f = FMS_U.Pilot_Cmd;

  /* RelationalOperator: '<S26>/FixPt Relational Operator' incorporates:
   *  Inport: '<Root>/Pilot_Cmd'
   *  UnitDelay: '<S26>/Delay Input1'
   *
   * Block description for '<S26>/Delay Input1':
   *
   *  Store in Global RAM
   */
  rtb_FixPtRelationalOperator_me = (FMS_U.Pilot_Cmd.timestamp !=
    FMS_DW.DelayInput1_DSTATE_h);

  /* DiscreteIntegrator: '<S3>/Discrete-Time Integrator' incorporates:
   *  Constant: '<S3>/Constant1'
   *  Inport: '<Root>/GCS_Cmd'
   *  Logic: '<S3>/Logical Operator'
   *  Logic: '<S3>/Logical Operator1'
   *  RelationalOperator: '<S25>/FixPt Relational Operator'
   *  UnitDelay: '<S25>/Delay Input1'
   *
   * Block description for '<S25>/Delay Input1':
   *
   *  Store in Global RAM
   */
  if ((FMS_U.GCS_Cmd.timestamp != FMS_DW.DelayInput1_DSTATE_d) ||
      rtb_FixPtRelationalOperator_me || (FMS_PARAM.MC_LOST_RETURN_EN == 0)) {
    FMS_DW.DiscreteTimeIntegrator_DSTATE = 0.0F;
  }

  if (FMS_DW.DiscreteTimeIntegrator_DSTATE >= 65535.0F) {
    FMS_DW.DiscreteTimeIntegrator_DSTATE = 65535.0F;
  } else {
    if (FMS_DW.DiscreteTimeIntegrator_DSTATE <= 0.0F) {
      FMS_DW.DiscreteTimeIntegrator_DSTATE = 0.0F;
    }
  }

  /* Logic: '<S3>/Logical Operator2' incorporates:
   *  Constant: '<S28>/Constant'
   *  Constant: '<S3>/Constant1'
   *  DiscreteIntegrator: '<S3>/Discrete-Time Integrator'
   *  RelationalOperator: '<S28>/Compare'
   */
  FMS_B.LogicalOperator2 = ((FMS_DW.DiscreteTimeIntegrator_DSTATE >=
    FMS_PARAM.MC_LOST_RETURN_TIME) && (FMS_PARAM.MC_LOST_RETURN_EN != 0));

  /* DiscreteIntegrator: '<S3>/Discrete-Time Integrator1' */
  if (rtb_FixPtRelationalOperator_me) {
    FMS_DW.DiscreteTimeIntegrator1_DSTATE = 0.0F;
  }

  if (FMS_DW.DiscreteTimeIntegrator1_DSTATE >= 65535.0F) {
    FMS_DW.DiscreteTimeIntegrator1_DSTATE = 65535.0F;
  } else {
    if (FMS_DW.DiscreteTimeIntegrator1_DSTATE <= 0.0F) {
      FMS_DW.DiscreteTimeIntegrator1_DSTATE = 0.0F;
    }
  }

  /* RelationalOperator: '<S29>/Compare' incorporates:
   *  Constant: '<S29>/Constant'
   *  DiscreteIntegrator: '<S3>/Discrete-Time Integrator1'
   */
  FMS_B.Compare = (FMS_DW.DiscreteTimeIntegrator1_DSTATE >= 1.0F);

  /* BusCreator: '<Root>/BusConversion_InsertedFor_FMS State Machine_at_inport_5' incorporates:
   *  Inport: '<Root>/INS_Out'
   */
  FMS_B.BusConversion_InsertedFor_FMSSt = FMS_U.INS_Out;

  /* Sqrt: '<S528>/Sqrt' incorporates:
   *  Inport: '<Root>/INS_Out'
   *  Math: '<S528>/Square'
   *  Sum: '<S528>/Sum of Elements'
   */
  rtb_Saturation_n = sqrtf(((FMS_U.INS_Out.quat[0] * FMS_U.INS_Out.quat[0] +
    FMS_U.INS_Out.quat[1] * FMS_U.INS_Out.quat[1]) + FMS_U.INS_Out.quat[2] *
    FMS_U.INS_Out.quat[2]) + FMS_U.INS_Out.quat[3] * FMS_U.INS_Out.quat[3]);

  /* Product: '<S524>/Divide' incorporates:
   *  Inport: '<Root>/INS_Out'
   */
  rtb_Add3_f = FMS_U.INS_Out.quat[0] / rtb_Saturation_n;
  rtb_MathFunction_f_idx_1 = FMS_U.INS_Out.quat[1] / rtb_Saturation_n;
  rtb_Divide_l_idx_2 = FMS_U.INS_Out.quat[2] / rtb_Saturation_n;
  rtb_MathFunction_p_idx_0 = FMS_U.INS_Out.quat[3] / rtb_Saturation_n;

  /* Math: '<S525>/Square' incorporates:
   *  Math: '<S526>/Square'
   *  Math: '<S527>/Square'
   */
  rtb_Gain_hc = rtb_Add3_f * rtb_Add3_f;

  /* Math: '<S525>/Square2' incorporates:
   *  Math: '<S526>/Square2'
   *  Math: '<S527>/Square2'
   */
  rtb_Sum_k_tmp = rtb_Divide_l_idx_2 * rtb_Divide_l_idx_2;

  /* Math: '<S525>/Square1' incorporates:
   *  Math: '<S526>/Square1'
   *  Math: '<S527>/Square1'
   */
  rtb_Saturation_n = rtb_MathFunction_f_idx_1 * rtb_MathFunction_f_idx_1;

  /* Math: '<S525>/Square3' incorporates:
   *  Math: '<S526>/Square3'
   *  Math: '<S527>/Square3'
   */
  rtb_Subtract3_bq = rtb_MathFunction_p_idx_0 * rtb_MathFunction_p_idx_0;

  /* Sum: '<S525>/Subtract' incorporates:
   *  Math: '<S525>/Square'
   *  Math: '<S525>/Square1'
   *  Math: '<S525>/Square2'
   *  Math: '<S525>/Square3'
   *  Sum: '<S525>/Add'
   *  Sum: '<S525>/Add1'
   */
  rtb_Transpose[0] = (rtb_Gain_hc + rtb_Saturation_n) - (rtb_Sum_k_tmp +
    rtb_Subtract3_bq);

  /* Product: '<S525>/Multiply' incorporates:
   *  Product: '<S526>/Multiply'
   */
  rtb_Add4_d = rtb_MathFunction_f_idx_1 * rtb_Divide_l_idx_2;

  /* Product: '<S525>/Multiply1' incorporates:
   *  Product: '<S526>/Multiply1'
   */
  rtb_Switch2_m = rtb_Add3_f * rtb_MathFunction_p_idx_0;

  /* Gain: '<S525>/Gain' incorporates:
   *  Product: '<S525>/Multiply'
   *  Product: '<S525>/Multiply1'
   *  Sum: '<S525>/Subtract1'
   */
  rtb_Transpose[1] = (rtb_Add4_d - rtb_Switch2_m) * 2.0F;

  /* Product: '<S525>/Multiply2' incorporates:
   *  Product: '<S527>/Multiply'
   */
  rtb_Integrator1_a = rtb_MathFunction_f_idx_1 * rtb_MathFunction_p_idx_0;

  /* Product: '<S525>/Multiply3' incorporates:
   *  Product: '<S527>/Multiply1'
   */
  rtb_MathFunction_p_idx_1 = rtb_Add3_f * rtb_Divide_l_idx_2;

  /* Gain: '<S525>/Gain1' incorporates:
   *  Product: '<S525>/Multiply2'
   *  Product: '<S525>/Multiply3'
   *  Sum: '<S525>/Add2'
   */
  rtb_Transpose[2] = (rtb_Integrator1_a + rtb_MathFunction_p_idx_1) * 2.0F;

  /* Gain: '<S526>/Gain' incorporates:
   *  Sum: '<S526>/Add3'
   */
  rtb_Transpose[3] = (rtb_Add4_d + rtb_Switch2_m) * 2.0F;

  /* Sum: '<S526>/Subtract' incorporates:
   *  Sum: '<S526>/Add'
   *  Sum: '<S526>/Add1'
   */
  rtb_Transpose[4] = (rtb_Gain_hc + rtb_Sum_k_tmp) - (rtb_Saturation_n +
    rtb_Subtract3_bq);

  /* Product: '<S526>/Multiply2' incorporates:
   *  Product: '<S527>/Multiply2'
   */
  rtb_Add4_d = rtb_Divide_l_idx_2 * rtb_MathFunction_p_idx_0;

  /* Product: '<S526>/Multiply3' incorporates:
   *  Product: '<S527>/Multiply3'
   */
  rtb_Switch2_m = rtb_Add3_f * rtb_MathFunction_f_idx_1;

  /* Gain: '<S526>/Gain1' incorporates:
   *  Product: '<S526>/Multiply2'
   *  Product: '<S526>/Multiply3'
   *  Sum: '<S526>/Subtract1'
   */
  rtb_Transpose[5] = (rtb_Add4_d - rtb_Switch2_m) * 2.0F;

  /* Gain: '<S527>/Gain' incorporates:
   *  Sum: '<S527>/Subtract2'
   */
  rtb_Transpose[6] = (rtb_Integrator1_a - rtb_MathFunction_p_idx_1) * 2.0F;

  /* Gain: '<S527>/Gain1' incorporates:
   *  Sum: '<S527>/Add2'
   */
  rtb_Transpose[7] = (rtb_Add4_d + rtb_Switch2_m) * 2.0F;

  /* Sum: '<S527>/Subtract' incorporates:
   *  Sum: '<S527>/Add'
   *  Sum: '<S527>/Add1'
   */
  rtb_Transpose[8] = (rtb_Gain_hc + rtb_Subtract3_bq) - (rtb_Saturation_n +
    rtb_Sum_k_tmp);

  /* Math: '<S7>/Transpose' */
  for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
    rtb_VectorConcatenate_e[3 * rtb_Compare_bv_0] =
      rtb_Transpose[rtb_Compare_bv_0];
    rtb_VectorConcatenate_e[1 + 3 * rtb_Compare_bv_0] =
      rtb_Transpose[rtb_Compare_bv_0 + 3];
    rtb_VectorConcatenate_e[2 + 3 * rtb_Compare_bv_0] =
      rtb_Transpose[rtb_Compare_bv_0 + 6];
  }

  for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 9; rtb_Compare_bv_0++) {
    rtb_Transpose[rtb_Compare_bv_0] = rtb_VectorConcatenate_e[rtb_Compare_bv_0];
  }

  /* End of Math: '<S7>/Transpose' */

  /* Product: '<S7>/Multiply' incorporates:
   *  Inport: '<Root>/INS_Out'
   *  SignalConversion: '<S7>/ConcatBufferAtMatrix Concatenate3In1'
   *  SignalConversion: '<S7>/ConcatBufferAtMatrix Concatenate3In2'
   *  SignalConversion: '<S7>/ConcatBufferAtMatrix Concatenate3In3'
   */
  for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
    rtb_Multiply_ft[rtb_Compare_bv_0] = rtb_Transpose[rtb_Compare_bv_0 + 6] *
      FMS_U.INS_Out.az + (rtb_Transpose[rtb_Compare_bv_0 + 3] * FMS_U.INS_Out.ay
                          + rtb_Transpose[rtb_Compare_bv_0] * FMS_U.INS_Out.ax);
  }

  /* End of Product: '<S7>/Multiply' */

  /* DiscreteIntegrator: '<S519>/Discrete-Time Integrator5' */
  if (FMS_DW.DiscreteTimeIntegrator5_IC_LOAD != 0) {
    FMS_DW.DiscreteTimeIntegrator5_DSTATE[0] = rtb_Multiply_ft[0];
    FMS_DW.DiscreteTimeIntegrator5_DSTATE[1] = rtb_Multiply_ft[1];
    FMS_DW.DiscreteTimeIntegrator5_DSTATE[2] = rtb_Multiply_ft[2];
  }

  /* Product: '<S7>/Divide' incorporates:
   *  Inport: '<Root>/Control_Out'
   *  Sum: '<S7>/Sum of Elements'
   */
  rtb_Divide_dr = (uint16_T)((uint32_T)(uint16_T)((((uint32_T)
    FMS_U.Control_Out.actuator_cmd[0] + FMS_U.Control_Out.actuator_cmd[1]) +
    FMS_U.Control_Out.actuator_cmd[2]) + FMS_U.Control_Out.actuator_cmd[3]) >> 2);

  /* DiscreteIntegrator: '<S521>/Discrete-Time Integrator5' incorporates:
   *  DataTypeConversion: '<S521>/Data Type Conversion'
   */
  if (FMS_DW.DiscreteTimeIntegrator5_IC_LO_a != 0) {
    FMS_DW.DiscreteTimeIntegrator5_DSTAT_d = rtb_Divide_dr;
  }

  /* Product: '<S7>/Multiply1' incorporates:
   *  Inport: '<Root>/INS_Out'
   *  Trigonometry: '<S7>/Cos'
   *  Trigonometry: '<S7>/Cos1'
   */
  rtb_Add3_f = arm_cos_f32(FMS_U.INS_Out.phi) * arm_cos_f32(FMS_U.INS_Out.theta);

  /* Saturate: '<S7>/Saturation' */
  if (rtb_Add3_f > 1.0F) {
    rtb_Add3_f = 1.0F;
  } else {
    if (rtb_Add3_f < 0.9F) {
      rtb_Add3_f = 0.9F;
    }
  }

  /* End of Saturate: '<S7>/Saturation' */

  /* Product: '<S7>/Divide1' incorporates:
   *  Constant: '<S7>/Land_Lock_Thro'
   */
  rtb_Divide_l_idx_2 = (real32_T)FMS_PARAM.MC_LAND_LOCK_THRO / rtb_Add3_f;

  /* DiscreteIntegrator: '<S520>/Discrete-Time Integrator5' */
  if (FMS_DW.DiscreteTimeIntegrator5_IC_LO_g != 0) {
    FMS_DW.DiscreteTimeIntegrator5_DSTAT_k = rtb_Divide_l_idx_2;
  }

  /* Logic: '<S7>/Logical Operator1' incorporates:
   *  DiscreteIntegrator: '<S519>/Discrete-Time Integrator5'
   *  DiscreteIntegrator: '<S520>/Discrete-Time Integrator5'
   *  DiscreteIntegrator: '<S521>/Discrete-Time Integrator5'
   *  Logic: '<S522>/AND'
   *  Logic: '<S7>/Logical Operator'
   *  RelationalOperator: '<S522>/Lower Test'
   *  RelationalOperator: '<S522>/Upper Test'
   *  RelationalOperator: '<S7>/Relational Operator'
   */
  FMS_B.on_ground = ((-0.5F <= FMS_DW.DiscreteTimeIntegrator5_DSTATE[0]) &&
                     (FMS_DW.DiscreteTimeIntegrator5_DSTATE[0] <= 0.5F) &&
                     ((-0.5F <= FMS_DW.DiscreteTimeIntegrator5_DSTATE[1]) &&
                      (FMS_DW.DiscreteTimeIntegrator5_DSTATE[1] <= 0.5F)) &&
                     ((-10.306F <= FMS_DW.DiscreteTimeIntegrator5_DSTATE[2]) &&
                      (FMS_DW.DiscreteTimeIntegrator5_DSTATE[2] <= -9.306F)) &&
                     (FMS_DW.DiscreteTimeIntegrator5_DSTAT_d <
                      FMS_DW.DiscreteTimeIntegrator5_DSTAT_k));

  /* DiscreteIntegrator: '<S1>/Discrete-Time Integrator' incorporates:
   *  Constant: '<S11>/Constant1'
   *  Delay: '<S11>/Delay'
   *  Inport: '<Root>/Auto_Cmd'
   *  RelationalOperator: '<S10>/FixPt Relational Operator'
   *  Switch: '<S11>/Switch'
   *  UnitDelay: '<S10>/Delay Input1'
   *
   * Block description for '<S10>/Delay Input1':
   *
   *  Store in Global RAM
   */
  if (FMS_U.Auto_Cmd.timestamp != FMS_DW.DelayInput1_DSTATE_c) {
    FMS_DW.DiscreteTimeIntegrator_DSTATE_b = 0U;
    rtb_Switch_ga = 1U;
  } else {
    rtb_Switch_ga = FMS_DW.Delay_DSTATE_o;
  }

  /* Logic: '<S1>/Logical Operator' incorporates:
   *  Constant: '<S12>/Upper Limit'
   *  Constant: '<S9>/Constant'
   *  DiscreteIntegrator: '<S1>/Discrete-Time Integrator'
   *  Inport: '<Root>/Auto_Cmd'
   *  RelationalOperator: '<S12>/Upper Test'
   *  RelationalOperator: '<S9>/Compare'
   */
  FMS_B.LogicalOperator = ((FMS_DW.DiscreteTimeIntegrator_DSTATE_b < 1000U) &&
    (rtb_Switch_ga != 0) && (FMS_U.Auto_Cmd.frame <= 3));

  /* Switch: '<S4>/Switch' incorporates:
   *  Constant: '<S4>/Constant'
   *  Constant: '<S4>/Constant1'
   */
  if (FMS_B.degrade > 0.0) {
    tmp_3 = FMS_Error_ModeDegradation;
  } else {
    tmp_3 = FMS_Error_None;
  }

  /* End of Switch: '<S4>/Switch' */

  /* Switch: '<S27>/Switch' incorporates:
   *  Constant: '<S27>/Constant'
   *  Constant: '<S27>/Constant1'
   */
  if (FMS_B.LogicalOperator2) {
    tmp_4 = FMS_Error_LostLink;
  } else {
    tmp_4 = FMS_Error_None;
  }

  /* End of Switch: '<S27>/Switch' */

  /* Sum: '<S501>/Add' incorporates:
   *  DataTypeConversion: '<S27>/Data Type Conversion'
   *  DataTypeConversion: '<S4>/Data Type Conversion'
   */
  FMS_B.Add = (uint32_T)tmp_3 + (uint32_T)tmp_4;

  /* Chart: '<Root>/FMS State Machine' incorporates:
   *  Inport: '<Root>/Mission_Data'
   */
  FMS_DW.chartAbsoluteTimeCounter++;
  if ((!FMS_B.on_ground) || (!FMS_DW.condWasTrueAtLastTimeStep_1)) {
    FMS_DW.durationLastReferenceTick_1 = FMS_DW.chartAbsoluteTimeCounter;
  }

  FMS_DW.condWasTrueAtLastTimeStep_1 = FMS_B.on_ground;
  if ((!FMS_B.on_ground) || (!FMS_DW.condWasTrueAtLastTimeStep_1_k)) {
    FMS_DW.durationLastReferenceTick_1_k = FMS_DW.chartAbsoluteTimeCounter;
  }

  FMS_DW.condWasTrueAtLastTimeStep_1_k = FMS_B.on_ground;
  rtb_FixPtRelationalOperator_me = (FMS_DW.prep_takeoff == 1.0);
  if ((!rtb_FixPtRelationalOperator_me) ||
      (!FMS_DW.condWasTrueAtLastTimeStep_1_b)) {
    FMS_DW.durationLastReferenceTick_1_n = FMS_DW.chartAbsoluteTimeCounter;
  }

  FMS_DW.condWasTrueAtLastTimeStep_1_b = rtb_FixPtRelationalOperator_me;
  rtb_FixPtRelationalOperator_me = (FMS_DW.prep_mission_takeoff == 1.0);
  if ((!rtb_FixPtRelationalOperator_me) || (!FMS_DW.condWasTrueAtLastTimeStep_2))
  {
    FMS_DW.durationLastReferenceTick_2 = FMS_DW.chartAbsoluteTimeCounter;
  }

  FMS_DW.condWasTrueAtLastTimeStep_2 = rtb_FixPtRelationalOperator_me;
  if ((!FMS_B.on_ground) || (!FMS_DW.condWasTrueAtLastTimeStep_1_h)) {
    FMS_DW.durationLastReferenceTick_1_n5 = FMS_DW.chartAbsoluteTimeCounter;
  }

  FMS_DW.condWasTrueAtLastTimeStep_1_h = FMS_B.on_ground;
  if ((!FMS_DW.br) || (!FMS_DW.condWasTrueAtLastTimeStep_1_h0)) {
    FMS_DW.durationLastReferenceTick_1_b = FMS_DW.chartAbsoluteTimeCounter;
  }

  FMS_DW.condWasTrueAtLastTimeStep_1_h0 = FMS_DW.br;
  if ((!FMS_DW.bl) || (!FMS_DW.condWasTrueAtLastTimeStep_2_b)) {
    FMS_DW.durationLastReferenceTick_2_n = FMS_DW.chartAbsoluteTimeCounter;
  }

  FMS_DW.condWasTrueAtLastTimeStep_2_b = FMS_DW.bl;
  if (FMS_DW.temporalCounter_i1 < MAX_uint32_T) {
    FMS_DW.temporalCounter_i1++;
  }

  FMS_DW.sfEvent = -1;
  FMS_DW.mission_timestamp_prev = FMS_DW.mission_timestamp_start;
  FMS_DW.mission_timestamp_start = FMS_U.Mission_Data.timestamp;
  FMS_DW.cmd_prev = FMS_DW.cmd_start;
  FMS_DW.cmd_start = FMS_B.Switch1_c;
  FMS_DW.mode_prev_n = FMS_DW.mode_start_a;
  FMS_DW.mode_start_a = FMS_B.target_mode;
  FMS_DW.M_isValid = false;
  FMS_c11_FMS();
  FMS_sf_msg_discard_M();

  /* End of Chart: '<Root>/FMS State Machine' */

  /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
  /* SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1' */
  rtb_MatrixConcatenate3[0] = FMS_B.Cmd_In.sp_waypoint[0];
  rtb_MatrixConcatenate3[1] = FMS_B.Cmd_In.sp_waypoint[1];
  rtb_MatrixConcatenate3[2] = FMS_B.Cmd_In.sp_waypoint[2];

  /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

  /* SwitchCase: '<S30>/Switch Case' incorporates:
   *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy6Inport1'
   */
  rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem;

  /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
  switch (FMS_B.state) {
   case VehicleState_Disarm:
   case VehicleState_None:
    FMS_DW.SwitchCase_ActiveSubsystem = 0;
    break;

   case VehicleState_Standby:
    FMS_DW.SwitchCase_ActiveSubsystem = 1;
    break;

   default:
    FMS_DW.SwitchCase_ActiveSubsystem = 2;
    break;
  }

  /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
  if ((rtPrevAction != FMS_DW.SwitchCase_ActiveSubsystem) && (rtPrevAction == 2))
  {
    /* Disable for SwitchCase: '<S32>/Switch Case' */
    switch (FMS_DW.SwitchCase_ActiveSubsystem_b) {
     case 0:
      /* Disable for SwitchCase: '<S39>/Switch Case' */
      switch (FMS_DW.SwitchCase_ActiveSubsystem_at) {
       case 0:
       case 1:
       case 4:
        break;

       case 2:
        /* Disable for SwitchCase: '<S450>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_g = -1;

        /* Disable for SwitchCase: '<S440>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_ld = -1;
        break;

       case 3:
        /* Disable for SwitchCase: '<S384>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_p = -1;

        /* Disable for SwitchCase: '<S362>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_pp = -1;

        /* Disable for SwitchCase: '<S372>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_bn = -1;
        break;
      }

      FMS_DW.SwitchCase_ActiveSubsystem_at = -1;
      break;

     case 1:
      /* Disable for SwitchCase: '<S37>/Switch Case' */
      if (FMS_DW.SwitchCase_ActiveSubsystem_i == 1) {
        /* Disable for Resettable SubSystem: '<S152>/Mission_SubSystem' */
        /* Disable for SwitchCase: '<S203>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_ai = -1;

        /* Disable for SwitchCase: '<S193>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_e = -1;

        /* End of Disable for SubSystem: '<S152>/Mission_SubSystem' */
      }

      FMS_DW.SwitchCase_ActiveSubsystem_i = -1;
      break;

     case 2:
      /* Disable for SwitchCase: '<S36>/Switch Case' */
      switch (FMS_DW.SwitchCase_ActiveSubsystem_f) {
       case 0:
       case 4:
        break;

       case 1:
        /* Disable for SwitchCase: '<S140>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_fs = -1;
        break;

       case 2:
        /* Disable for SwitchCase: '<S51>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_m = -1;

        /* Disable for SwitchCase: '<S71>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_mn = -1;
        break;

       case 3:
        /* Disable for SwitchCase: '<S86>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_a = -1;

        /* Disable for SwitchCase: '<S109>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_l = -1;

        /* Disable for SwitchCase: '<S97>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_bu = -1;
        break;
      }

      FMS_DW.SwitchCase_ActiveSubsystem_f = -1;
      break;

     case 3:
     case 4:
      break;
    }

    FMS_DW.SwitchCase_ActiveSubsystem_b = -1;

    /* End of Disable for SwitchCase: '<S32>/Switch Case' */
  }

  switch (FMS_DW.SwitchCase_ActiveSubsystem) {
   case 0:
    /* Outputs for IfAction SubSystem: '<S30>/Disarm' incorporates:
     *  ActionPort: '<S34>/Action Port'
     */
    /* Outport: '<Root>/FMS_Out' incorporates:
     *  BusAssignment: '<S34>/Bus Assignment'
     *  Constant: '<S34>/Constant'
     */
    FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

    /* BusAssignment: '<S34>/Bus Assignment' incorporates:
     *  Constant: '<S34>/Constant2'
     *  Outport: '<Root>/FMS_Out'
     */
    FMS_Y.FMS_Out.reset = 1U;
    FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_m;
    FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_a;

    /* End of Outputs for SubSystem: '<S30>/Disarm' */
    break;

   case 1:
    /* Outputs for IfAction SubSystem: '<S30>/Standby' incorporates:
     *  ActionPort: '<S35>/Action Port'
     */
    /* Outport: '<Root>/FMS_Out' incorporates:
     *  BusAssignment: '<S35>/Bus Assignment'
     *  Constant: '<S35>/Constant'
     */
    FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

    /* BusAssignment: '<S35>/Bus Assignment' incorporates:
     *  Constant: '<S35>/Constant2'
     *  Outport: '<Root>/FMS_Out'
     */
    FMS_Y.FMS_Out.reset = 1U;
    FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion2_h;
    FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_f;

    /* End of Outputs for SubSystem: '<S30>/Standby' */
    break;

   case 2:
    /* Outputs for IfAction SubSystem: '<S30>/Arm' incorporates:
     *  ActionPort: '<S32>/Action Port'
     */
    /* SwitchCase: '<S32>/Switch Case' */
    rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_b;

    /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
    switch (FMS_B.state) {
     case VehicleState_Land:
     case VehicleState_Return:
     case VehicleState_Takeoff:
     case VehicleState_Hold:
      FMS_DW.SwitchCase_ActiveSubsystem_b = 0;
      break;

     case VehicleState_Offboard:
     case VehicleState_Mission:
      FMS_DW.SwitchCase_ActiveSubsystem_b = 1;
      break;

     case VehicleState_Acro:
     case VehicleState_Stabilize:
     case VehicleState_Altitude:
     case VehicleState_Position:
      FMS_DW.SwitchCase_ActiveSubsystem_b = 2;
      break;

     case VehicleState_Manual:
      FMS_DW.SwitchCase_ActiveSubsystem_b = 3;
      break;

     default:
      FMS_DW.SwitchCase_ActiveSubsystem_b = 4;
      break;
    }

    /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
    if (rtPrevAction != FMS_DW.SwitchCase_ActiveSubsystem_b) {
      switch (rtPrevAction) {
       case 0:
        /* Disable for SwitchCase: '<S39>/Switch Case' */
        switch (FMS_DW.SwitchCase_ActiveSubsystem_at) {
         case 0:
         case 1:
         case 4:
          break;

         case 2:
          /* Disable for SwitchCase: '<S450>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_g = -1;

          /* Disable for SwitchCase: '<S440>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_ld = -1;
          break;

         case 3:
          /* Disable for SwitchCase: '<S384>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_p = -1;

          /* Disable for SwitchCase: '<S362>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_pp = -1;

          /* Disable for SwitchCase: '<S372>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_bn = -1;
          break;
        }

        FMS_DW.SwitchCase_ActiveSubsystem_at = -1;
        break;

       case 1:
        /* Disable for SwitchCase: '<S37>/Switch Case' */
        if (FMS_DW.SwitchCase_ActiveSubsystem_i == 1) {
          /* Disable for Resettable SubSystem: '<S152>/Mission_SubSystem' */
          /* Disable for SwitchCase: '<S203>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_ai = -1;

          /* Disable for SwitchCase: '<S193>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_e = -1;

          /* End of Disable for SubSystem: '<S152>/Mission_SubSystem' */
        }

        FMS_DW.SwitchCase_ActiveSubsystem_i = -1;
        break;

       case 2:
        /* Disable for SwitchCase: '<S36>/Switch Case' */
        switch (FMS_DW.SwitchCase_ActiveSubsystem_f) {
         case 0:
         case 4:
          break;

         case 1:
          /* Disable for SwitchCase: '<S140>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_fs = -1;
          break;

         case 2:
          /* Disable for SwitchCase: '<S51>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_m = -1;

          /* Disable for SwitchCase: '<S71>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_mn = -1;
          break;

         case 3:
          /* Disable for SwitchCase: '<S86>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_a = -1;

          /* Disable for SwitchCase: '<S109>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_l = -1;

          /* Disable for SwitchCase: '<S97>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_bu = -1;
          break;
        }

        FMS_DW.SwitchCase_ActiveSubsystem_f = -1;
        break;

       case 3:
       case 4:
        break;
      }
    }

    switch (FMS_DW.SwitchCase_ActiveSubsystem_b) {
     case 0:
      /* Outputs for IfAction SubSystem: '<S32>/SubMode' incorporates:
       *  ActionPort: '<S39>/Action Port'
       */
      /* SwitchCase: '<S39>/Switch Case' incorporates:
       *  Math: '<S472>/Math Function'
       *  Product: '<S474>/Divide'
       *  Sum: '<S430>/Subtract'
       */
      rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_at;

      /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
      switch (FMS_B.state) {
       case VehicleState_Takeoff:
        FMS_DW.SwitchCase_ActiveSubsystem_at = 0;
        break;

       case VehicleState_Land:
        FMS_DW.SwitchCase_ActiveSubsystem_at = 1;
        break;

       case VehicleState_Return:
        FMS_DW.SwitchCase_ActiveSubsystem_at = 2;
        break;

       case VehicleState_Hold:
        FMS_DW.SwitchCase_ActiveSubsystem_at = 3;
        break;

       default:
        FMS_DW.SwitchCase_ActiveSubsystem_at = 4;
        break;
      }

      /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
      if (rtPrevAction != FMS_DW.SwitchCase_ActiveSubsystem_at) {
        switch (rtPrevAction) {
         case 0:
         case 1:
         case 4:
          break;

         case 2:
          /* Disable for SwitchCase: '<S450>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_g = -1;

          /* Disable for SwitchCase: '<S440>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_ld = -1;
          break;

         case 3:
          /* Disable for SwitchCase: '<S384>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_p = -1;

          /* Disable for SwitchCase: '<S362>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_pp = -1;

          /* Disable for SwitchCase: '<S372>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_bn = -1;
          break;
        }
      }

      switch (FMS_DW.SwitchCase_ActiveSubsystem_at) {
       case 0:
        if (FMS_DW.SwitchCase_ActiveSubsystem_at != rtPrevAction) {
          /* InitializeConditions for IfAction SubSystem: '<S39>/Takeoff' incorporates:
           *  ActionPort: '<S357>/Action Port'
           */
          /* InitializeConditions for SwitchCase: '<S39>/Switch Case' incorporates:
           *  Delay: '<S499>/cur_waypoint'
           *  DiscreteIntegrator: '<S495>/Integrator'
           *  DiscreteIntegrator: '<S495>/Integrator1'
           */
          FMS_DW.icLoad_j1 = 1U;
          FMS_DW.Integrator1_DSTATE_a = 0.0F;
          FMS_DW.Integrator_DSTATE_m = 0.0F;

          /* End of InitializeConditions for SubSystem: '<S39>/Takeoff' */
        }

        /* Outputs for IfAction SubSystem: '<S39>/Takeoff' incorporates:
         *  ActionPort: '<S357>/Action Port'
         */
        /* Delay: '<S499>/cur_waypoint' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if (FMS_DW.icLoad_j1 != 0) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_DW.cur_waypoint_DSTATE[0] = FMS_U.INS_Out.x_R;
          FMS_DW.cur_waypoint_DSTATE[1] = FMS_U.INS_Out.y_R;
          FMS_DW.cur_waypoint_DSTATE[2] = FMS_U.INS_Out.h_R;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Product: '<S499>/Divide' incorporates:
         *  Delay: '<S499>/cur_waypoint'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         *  Sum: '<S499>/Sum1'
         *  Sum: '<S499>/Sum2'
         */
        rtb_Add3_f = 1.0F / (FMS_B.Cmd_In.sp_waypoint[2] -
                             FMS_DW.cur_waypoint_DSTATE[2]) * (FMS_U.INS_Out.h_R
          - FMS_DW.cur_waypoint_DSTATE[2]);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Saturate: '<S499>/Saturation' */
        if (rtb_Add3_f > 1.0F) {
          rtb_Add3_f = 1.0F;
        } else {
          if (rtb_Add3_f < 0.0F) {
            rtb_Add3_f = 0.0F;
          }
        }

        /* End of Saturate: '<S499>/Saturation' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Trigonometry: '<S500>/Trigonometric Function1' incorporates:
         *  Gain: '<S498>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Trigonometry: '<S500>/Trigonometric Function3'
         */
        rtb_Gain_hc = arm_cos_f32(-FMS_U.INS_Out.psi);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_Transpose[0] = rtb_Gain_hc;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Trigonometry: '<S500>/Trigonometric Function' incorporates:
         *  Gain: '<S498>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Trigonometry: '<S500>/Trigonometric Function2'
         */
        rtb_Sum_k_tmp = arm_sin_f32(-FMS_U.INS_Out.psi);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_Transpose[1] = rtb_Sum_k_tmp;

        /* SignalConversion: '<S500>/ConcatBufferAtVector Concatenate1In3' incorporates:
         *  Constant: '<S500>/Constant3'
         */
        rtb_Transpose[2] = 0.0F;

        /* Gain: '<S500>/Gain' */
        rtb_Transpose[3] = -rtb_Sum_k_tmp;

        /* Trigonometry: '<S500>/Trigonometric Function3' */
        rtb_Transpose[4] = rtb_Gain_hc;

        /* SignalConversion: '<S500>/ConcatBufferAtVector Concatenate2In3' incorporates:
         *  Constant: '<S500>/Constant4'
         */
        rtb_Transpose[5] = 0.0F;

        /* SignalConversion: '<S500>/ConcatBufferAtVector ConcatenateIn3' */
        rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_fb[0];
        rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_fb[1];
        rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_fb[2];

        /* Saturate: '<S492>/Saturation1' */
        rtb_Saturation_n = FMS_PARAM.MC_VEL_XY_LIM / 5.0F;
        rtb_Subtract3_bq = -FMS_PARAM.MC_VEL_XY_LIM / 5.0F;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* SignalConversion: '<S492>/TmpSignal ConversionAtMultiplyInport2' incorporates:
         *  Delay: '<S499>/cur_waypoint'
         *  Inport: '<Root>/INS_Out'
         *  Product: '<S499>/Multiply'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         *  Sum: '<S492>/Sum'
         *  Sum: '<S499>/Sum3'
         *  Sum: '<S499>/Sum4'
         */
        rtb_Switch2_m = ((FMS_B.Cmd_In.sp_waypoint[0] -
                          FMS_DW.cur_waypoint_DSTATE[0]) * rtb_Add3_f +
                         FMS_DW.cur_waypoint_DSTATE[0]) - FMS_U.INS_Out.x_R;
        rtb_Gain_hc = ((FMS_B.Cmd_In.sp_waypoint[1] -
                        FMS_DW.cur_waypoint_DSTATE[1]) * rtb_Add3_f +
                       FMS_DW.cur_waypoint_DSTATE[1]) - FMS_U.INS_Out.y_R;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Product: '<S492>/Multiply' */
        for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
          rtb_Transpose_0[rtb_Compare_bv_0] = rtb_Transpose[rtb_Compare_bv_0 + 3]
            * rtb_Gain_hc + rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m;
        }

        /* Saturate: '<S492>/Saturation1' incorporates:
         *  Gain: '<S492>/Gain2'
         *  Product: '<S492>/Multiply'
         */
        rtb_Add3_f = FMS_PARAM.MC_XY_P * rtb_Transpose_0[0];
        rtb_Add4_d = FMS_PARAM.MC_XY_P * rtb_Transpose_0[1];

        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S357>/Bus Assignment1'
         *  Constant: '<S357>/Constant1'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S357>/Bus Assignment1' incorporates:
         *  Constant: '<S357>/Constant'
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_ld;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_dh;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion2_d;
        FMS_Y.FMS_Out.psi_rate_cmd = 0.0F;

        /* Saturate: '<S492>/Saturation1' */
        if (rtb_Add3_f > rtb_Saturation_n) {
          /* BusAssignment: '<S357>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = rtb_Saturation_n;
        } else if (rtb_Add3_f < rtb_Subtract3_bq) {
          /* BusAssignment: '<S357>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = rtb_Subtract3_bq;
        } else {
          /* BusAssignment: '<S357>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = rtb_Add3_f;
        }

        if (rtb_Add4_d > rtb_Saturation_n) {
          /* BusAssignment: '<S357>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = rtb_Saturation_n;
        } else if (rtb_Add4_d < rtb_Subtract3_bq) {
          /* BusAssignment: '<S357>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = rtb_Subtract3_bq;
        } else {
          /* BusAssignment: '<S357>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = rtb_Add4_d;
        }

        /* BusAssignment: '<S357>/Bus Assignment1' incorporates:
         *  DiscreteIntegrator: '<S495>/Integrator1'
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.w_cmd = FMS_DW.Integrator1_DSTATE_a;

        /* Product: '<S496>/Multiply1' incorporates:
         *  Constant: '<S496>/const1'
         *  DiscreteIntegrator: '<S495>/Integrator'
         */
        rtb_Add3_f = FMS_DW.Integrator_DSTATE_m * 0.35F;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Switch: '<S491>/Switch' incorporates:
         *  Abs: '<S491>/Abs'
         *  Abs: '<S491>/Abs1'
         *  Constant: '<S491>/Takeoff_Speed'
         *  Constant: '<S493>/Constant'
         *  Constant: '<S494>/Constant'
         *  Gain: '<S491>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  Logic: '<S491>/Logical Operator'
         *  RelationalOperator: '<S493>/Compare'
         *  RelationalOperator: '<S494>/Compare'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         *  Sum: '<S491>/Sum'
         *  Sum: '<S491>/Sum1'
         */
        if ((fabsf(FMS_B.Cmd_In.sp_waypoint[2] - FMS_U.INS_Out.h_R) > 2.0F) &&
            (fabsf(FMS_U.INS_Out.h_R - FMS_B.Cmd_In.cur_waypoint[2]) > 2.0F)) {
          rtb_Saturation_n = -FMS_PARAM.MC_TAKEOFF_SPEED;
        } else {
          rtb_Saturation_n = 0.5F * -FMS_PARAM.MC_TAKEOFF_SPEED;
        }

        /* End of Switch: '<S491>/Switch' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Sum: '<S496>/Add' incorporates:
         *  DiscreteIntegrator: '<S495>/Integrator1'
         *  Sum: '<S495>/Subtract'
         */
        rtb_Subtract3_bq = (FMS_DW.Integrator1_DSTATE_a - rtb_Saturation_n) +
          rtb_Add3_f;

        /* Signum: '<S496>/Sign' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Saturation_n = -1.0F;
        } else if (rtb_Subtract3_bq > 0.0F) {
          rtb_Saturation_n = 1.0F;
        } else {
          rtb_Saturation_n = rtb_Subtract3_bq;
        }

        /* End of Signum: '<S496>/Sign' */

        /* Sum: '<S496>/Add2' incorporates:
         *  Abs: '<S496>/Abs'
         *  Gain: '<S496>/Gain'
         *  Gain: '<S496>/Gain1'
         *  Product: '<S496>/Multiply2'
         *  Product: '<S496>/Multiply3'
         *  Sqrt: '<S496>/Sqrt'
         *  Sum: '<S496>/Add1'
         *  Sum: '<S496>/Subtract'
         */
        rtb_Saturation_n = (sqrtf((8.0F * fabsf(rtb_Subtract3_bq) +
          FMS_ConstB.d_m) * FMS_ConstB.d_m) - FMS_ConstB.d_m) * 0.5F *
          rtb_Saturation_n + rtb_Add3_f;

        /* Sum: '<S496>/Add4' */
        rtb_Add4_d = (rtb_Subtract3_bq - rtb_Saturation_n) + rtb_Add3_f;

        /* Sum: '<S496>/Add3' */
        rtb_Add3_f = rtb_Subtract3_bq + FMS_ConstB.d_m;

        /* Sum: '<S496>/Subtract1' */
        rtb_Subtract3_bq -= FMS_ConstB.d_m;

        /* Signum: '<S496>/Sign1' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S496>/Sign1' */

        /* Signum: '<S496>/Sign2' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S496>/Sign2' */

        /* Sum: '<S496>/Add5' incorporates:
         *  Gain: '<S496>/Gain2'
         *  Product: '<S496>/Multiply4'
         *  Sum: '<S496>/Subtract2'
         */
        rtb_Saturation_n += (rtb_Add3_f - rtb_Subtract3_bq) * 0.5F * rtb_Add4_d;

        /* Update for Delay: '<S499>/cur_waypoint' */
        FMS_DW.icLoad_j1 = 0U;

        /* Update for DiscreteIntegrator: '<S495>/Integrator1' incorporates:
         *  DiscreteIntegrator: '<S495>/Integrator'
         */
        FMS_DW.Integrator1_DSTATE_a += 0.004F * FMS_DW.Integrator_DSTATE_m;

        /* Sum: '<S496>/Subtract3' */
        rtb_Add3_f = rtb_Saturation_n - FMS_ConstB.d_m;

        /* Sum: '<S496>/Add6' */
        rtb_Subtract3_bq = rtb_Saturation_n + FMS_ConstB.d_m;

        /* Signum: '<S496>/Sign5' incorporates:
         *  Signum: '<S496>/Sign6'
         */
        if (rtb_Saturation_n < 0.0F) {
          rtb_Sum_k_tmp = -1.0F;

          /* Signum: '<S496>/Sign6' */
          rtb_MathFunction_p_idx_0 = -1.0F;
        } else if (rtb_Saturation_n > 0.0F) {
          rtb_Sum_k_tmp = 1.0F;

          /* Signum: '<S496>/Sign6' */
          rtb_MathFunction_p_idx_0 = 1.0F;
        } else {
          rtb_Sum_k_tmp = rtb_Saturation_n;

          /* Signum: '<S496>/Sign6' */
          rtb_MathFunction_p_idx_0 = rtb_Saturation_n;
        }

        /* End of Signum: '<S496>/Sign5' */

        /* Signum: '<S496>/Sign3' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S496>/Sign3' */

        /* Signum: '<S496>/Sign4' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S496>/Sign4' */

        /* Update for DiscreteIntegrator: '<S495>/Integrator' incorporates:
         *  Constant: '<S496>/const'
         *  Gain: '<S496>/Gain3'
         *  Product: '<S496>/Divide'
         *  Product: '<S496>/Multiply5'
         *  Product: '<S496>/Multiply6'
         *  Sum: '<S496>/Subtract4'
         *  Sum: '<S496>/Subtract5'
         *  Sum: '<S496>/Subtract6'
         */
        FMS_DW.Integrator_DSTATE_m += ((rtb_Saturation_n / FMS_ConstB.d_m -
          rtb_Sum_k_tmp) * FMS_ConstB.Gain4_a * ((rtb_Subtract3_bq - rtb_Add3_f)
          * 0.5F) - rtb_MathFunction_p_idx_0 * 9.806F) * 0.004F;

        /* End of Outputs for SubSystem: '<S39>/Takeoff' */
        break;

       case 1:
        if (FMS_DW.SwitchCase_ActiveSubsystem_at != rtPrevAction) {
          /* InitializeConditions for IfAction SubSystem: '<S39>/Land' incorporates:
           *  ActionPort: '<S355>/Action Port'
           */
          /* InitializeConditions for SwitchCase: '<S39>/Switch Case' incorporates:
           *  DiscreteIntegrator: '<S400>/Integrator'
           *  DiscreteIntegrator: '<S400>/Integrator1'
           */
          FMS_DW.Integrator1_DSTATE_j = 0.0F;
          FMS_DW.Integrator_DSTATE_d = 0.0F;

          /* End of InitializeConditions for SubSystem: '<S39>/Land' */
        }

        /* Outputs for IfAction SubSystem: '<S39>/Land' incorporates:
         *  ActionPort: '<S355>/Action Port'
         */
        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Trigonometry: '<S405>/Trigonometric Function1' incorporates:
         *  Gain: '<S404>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Transpose[0] = arm_cos_f32(-FMS_U.INS_Out.psi);

        /* Trigonometry: '<S405>/Trigonometric Function' incorporates:
         *  Gain: '<S404>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Transpose[1] = arm_sin_f32(-FMS_U.INS_Out.psi);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SignalConversion: '<S405>/ConcatBufferAtVector Concatenate1In3' incorporates:
         *  Constant: '<S405>/Constant3'
         */
        rtb_Transpose[2] = 0.0F;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Gain: '<S405>/Gain' incorporates:
         *  Gain: '<S404>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Trigonometry: '<S405>/Trigonometric Function2'
         */
        rtb_Transpose[3] = -arm_sin_f32(-FMS_U.INS_Out.psi);

        /* Trigonometry: '<S405>/Trigonometric Function3' incorporates:
         *  Gain: '<S404>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Transpose[4] = arm_cos_f32(-FMS_U.INS_Out.psi);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SignalConversion: '<S405>/ConcatBufferAtVector Concatenate2In3' incorporates:
         *  Constant: '<S405>/Constant4'
         */
        rtb_Transpose[5] = 0.0F;

        /* SignalConversion: '<S405>/ConcatBufferAtVector ConcatenateIn3' */
        rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_f[0];
        rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_f[1];
        rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_f[2];

        /* Saturate: '<S398>/Saturation1' */
        rtb_Sum_k_tmp = FMS_PARAM.MC_VEL_XY_LIM / 5.0F;
        rtb_MathFunction_p_idx_0 = -FMS_PARAM.MC_VEL_XY_LIM / 5.0F;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* SignalConversion: '<S402>/TmpSignal ConversionAtMultiplyInport2' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         *  Sum: '<S402>/Sum'
         */
        rtb_Add3_f = FMS_B.Cmd_In.sp_waypoint[0] - FMS_U.INS_Out.x_R;
        rtb_Saturation_n = FMS_B.Cmd_In.sp_waypoint[1] - FMS_U.INS_Out.y_R;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Product: '<S402>/Multiply' incorporates:
         *  SignalConversion: '<S402>/TmpSignal ConversionAtMultiplyInport2'
         *  Sum: '<S402>/Sum'
         */
        for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
          rtb_Transpose_0[rtb_Compare_bv_0] = rtb_Transpose[rtb_Compare_bv_0 + 3]
            * rtb_Saturation_n + rtb_Transpose[rtb_Compare_bv_0] * rtb_Add3_f;
        }

        /* End of Product: '<S402>/Multiply' */

        /* Saturate: '<S398>/Saturation1' incorporates:
         *  Gain: '<S402>/Gain2'
         */
        rtb_Add3_f = FMS_PARAM.MC_XY_P * rtb_Transpose_0[0];
        rtb_Add4_d = FMS_PARAM.MC_XY_P * rtb_Transpose_0[1];

        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S355>/Bus Assignment1'
         *  Constant: '<S355>/Constant1'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S355>/Bus Assignment1' incorporates:
         *  Constant: '<S355>/Constant'
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_c;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_h;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion2_m;
        FMS_Y.FMS_Out.psi_rate_cmd = 0.0F;

        /* Saturate: '<S398>/Saturation1' */
        if (rtb_Add3_f > rtb_Sum_k_tmp) {
          /* BusAssignment: '<S355>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = rtb_Sum_k_tmp;
        } else if (rtb_Add3_f < rtb_MathFunction_p_idx_0) {
          /* BusAssignment: '<S355>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = rtb_MathFunction_p_idx_0;
        } else {
          /* BusAssignment: '<S355>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = rtb_Add3_f;
        }

        if (rtb_Add4_d > rtb_Sum_k_tmp) {
          /* BusAssignment: '<S355>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = rtb_Sum_k_tmp;
        } else if (rtb_Add4_d < rtb_MathFunction_p_idx_0) {
          /* BusAssignment: '<S355>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = rtb_MathFunction_p_idx_0;
        } else {
          /* BusAssignment: '<S355>/Bus Assignment1' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = rtb_Add4_d;
        }

        /* BusAssignment: '<S355>/Bus Assignment1' incorporates:
         *  DiscreteIntegrator: '<S400>/Integrator1'
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.w_cmd = FMS_DW.Integrator1_DSTATE_j;

        /* Product: '<S401>/Multiply1' incorporates:
         *  Constant: '<S401>/const1'
         *  DiscreteIntegrator: '<S400>/Integrator'
         */
        rtb_Add3_f = FMS_DW.Integrator_DSTATE_d * 0.35F;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Switch: '<S397>/Switch' incorporates:
         *  Constant: '<S397>/Land_Speed'
         *  Constant: '<S399>/Constant'
         *  Gain: '<S397>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  Logic: '<S397>/Logical Operator'
         *  RelationalOperator: '<S399>/Compare'
         *  S-Function (sfix_bitop): '<S397>/cmd_p valid'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if (((FMS_U.INS_Out.flag & 256U) != 0U) && (FMS_U.INS_Out.h_AGL <=
             FMS_PARAM.MC_ASSIST_LAND_H)) {
          rtb_Saturation_n = 0.5F * FMS_PARAM.MC_LAND_SPEED;
        } else {
          rtb_Saturation_n = FMS_PARAM.MC_LAND_SPEED;
        }

        /* End of Switch: '<S397>/Switch' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Sum: '<S401>/Add' incorporates:
         *  DiscreteIntegrator: '<S400>/Integrator1'
         *  Sum: '<S400>/Subtract'
         */
        rtb_Subtract3_bq = (FMS_DW.Integrator1_DSTATE_j - rtb_Saturation_n) +
          rtb_Add3_f;

        /* Signum: '<S401>/Sign' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Saturation_n = -1.0F;
        } else if (rtb_Subtract3_bq > 0.0F) {
          rtb_Saturation_n = 1.0F;
        } else {
          rtb_Saturation_n = rtb_Subtract3_bq;
        }

        /* End of Signum: '<S401>/Sign' */

        /* Sum: '<S401>/Add2' incorporates:
         *  Abs: '<S401>/Abs'
         *  Gain: '<S401>/Gain'
         *  Gain: '<S401>/Gain1'
         *  Product: '<S401>/Multiply2'
         *  Product: '<S401>/Multiply3'
         *  Sqrt: '<S401>/Sqrt'
         *  Sum: '<S401>/Add1'
         *  Sum: '<S401>/Subtract'
         */
        rtb_Saturation_n = (sqrtf((8.0F * fabsf(rtb_Subtract3_bq) +
          FMS_ConstB.d_p) * FMS_ConstB.d_p) - FMS_ConstB.d_p) * 0.5F *
          rtb_Saturation_n + rtb_Add3_f;

        /* Sum: '<S401>/Add4' */
        rtb_Add4_d = (rtb_Subtract3_bq - rtb_Saturation_n) + rtb_Add3_f;

        /* Sum: '<S401>/Add3' */
        rtb_Add3_f = rtb_Subtract3_bq + FMS_ConstB.d_p;

        /* Sum: '<S401>/Subtract1' */
        rtb_Subtract3_bq -= FMS_ConstB.d_p;

        /* Signum: '<S401>/Sign1' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S401>/Sign1' */

        /* Signum: '<S401>/Sign2' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S401>/Sign2' */

        /* Sum: '<S401>/Add5' incorporates:
         *  Gain: '<S401>/Gain2'
         *  Product: '<S401>/Multiply4'
         *  Sum: '<S401>/Subtract2'
         */
        rtb_Saturation_n += (rtb_Add3_f - rtb_Subtract3_bq) * 0.5F * rtb_Add4_d;

        /* Update for DiscreteIntegrator: '<S400>/Integrator1' incorporates:
         *  DiscreteIntegrator: '<S400>/Integrator'
         */
        FMS_DW.Integrator1_DSTATE_j += 0.004F * FMS_DW.Integrator_DSTATE_d;

        /* Sum: '<S401>/Subtract3' */
        rtb_Add3_f = rtb_Saturation_n - FMS_ConstB.d_p;

        /* Sum: '<S401>/Add6' */
        rtb_Subtract3_bq = rtb_Saturation_n + FMS_ConstB.d_p;

        /* Signum: '<S401>/Sign5' incorporates:
         *  Signum: '<S401>/Sign6'
         */
        if (rtb_Saturation_n < 0.0F) {
          rtb_Sum_k_tmp = -1.0F;

          /* Signum: '<S401>/Sign6' */
          rtb_MathFunction_p_idx_0 = -1.0F;
        } else if (rtb_Saturation_n > 0.0F) {
          rtb_Sum_k_tmp = 1.0F;

          /* Signum: '<S401>/Sign6' */
          rtb_MathFunction_p_idx_0 = 1.0F;
        } else {
          rtb_Sum_k_tmp = rtb_Saturation_n;

          /* Signum: '<S401>/Sign6' */
          rtb_MathFunction_p_idx_0 = rtb_Saturation_n;
        }

        /* End of Signum: '<S401>/Sign5' */

        /* Signum: '<S401>/Sign3' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S401>/Sign3' */

        /* Signum: '<S401>/Sign4' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S401>/Sign4' */

        /* Update for DiscreteIntegrator: '<S400>/Integrator' incorporates:
         *  Constant: '<S401>/const'
         *  Gain: '<S401>/Gain3'
         *  Product: '<S401>/Divide'
         *  Product: '<S401>/Multiply5'
         *  Product: '<S401>/Multiply6'
         *  Sum: '<S401>/Subtract4'
         *  Sum: '<S401>/Subtract5'
         *  Sum: '<S401>/Subtract6'
         */
        FMS_DW.Integrator_DSTATE_d += ((rtb_Saturation_n / FMS_ConstB.d_p -
          rtb_Sum_k_tmp) * FMS_ConstB.Gain4_e * ((rtb_Subtract3_bq - rtb_Add3_f)
          * 0.5F) - rtb_MathFunction_p_idx_0 * 9.806F) * 0.004F;

        /* End of Outputs for SubSystem: '<S39>/Land' */
        break;

       case 2:
        if (FMS_DW.SwitchCase_ActiveSubsystem_at != rtPrevAction) {
          /* InitializeConditions for IfAction SubSystem: '<S39>/Return' incorporates:
           *  ActionPort: '<S356>/Action Port'
           */
          /* InitializeConditions for SwitchCase: '<S39>/Switch Case' incorporates:
           *  Delay: '<S408>/Delay'
           *  Delay: '<S409>/Delay'
           *  Delay: '<S431>/Delay'
           *  Delay: '<S431>/Delay1'
           *  DiscreteIntegrator: '<S412>/Integrator'
           *  DiscreteIntegrator: '<S412>/Integrator1'
           *  DiscreteIntegrator: '<S432>/Acceleration_Speed'
           *  DiscreteIntegrator: '<S433>/Discrete-Time Integrator'
           *  DiscreteIntegrator: '<S479>/Discrete-Time Integrator'
           */
          FMS_DW.DiscreteTimeIntegrator_DSTATE_m = 0U;
          FMS_DW.Delay1_DSTATE_b = false;
          FMS_DW.icLoad_l = 1U;
          FMS_DW.Acceleration_Speed_DSTATE_j = 0.0F;
          FMS_DW.Acceleration_Speed_PrevResetS_j = 0;
          FMS_DW.l1_heading_e = 0.0F;
          FMS_DW.DiscreteTimeIntegrator_PrevRe_e = 0;
          FMS_DW.icLoad_j = 1U;
          FMS_DW.Integrator1_IC_LOADING_j = 1U;
          FMS_DW.icLoad_c = 1U;
          FMS_DW.Integrator_DSTATE_b = 0.0F;

          /* End of InitializeConditions for SubSystem: '<S39>/Return' */

          /* SystemReset for IfAction SubSystem: '<S39>/Return' incorporates:
           *  ActionPort: '<S356>/Action Port'
           */
          /* SystemReset for SwitchCase: '<S39>/Switch Case' incorporates:
           *  Chart: '<S441>/Motion Status'
           *  Chart: '<S451>/Motion State'
           */
          FMS_MotionState_Reset(&FMS_DW.sf_MotionState);
          FMS_MotionStatus_Reset(&FMS_DW.sf_MotionStatus);

          /* End of SystemReset for SubSystem: '<S39>/Return' */
        }

        /* Outputs for IfAction SubSystem: '<S39>/Return' incorporates:
         *  ActionPort: '<S356>/Action Port'
         */
        /* RelationalOperator: '<S426>/Compare' incorporates:
         *  Constant: '<S490>/Constant'
         *  DiscreteIntegrator: '<S433>/Discrete-Time Integrator'
         *  RelationalOperator: '<S490>/Compare'
         */
        rtb_Compare_on = (FMS_DW.DiscreteTimeIntegrator_DSTATE_m <= 3);

        /* Logic: '<S431>/Logical Operator' incorporates:
         *  Delay: '<S431>/Delay1'
         */
        rtb_LogicalOperator_aa = (rtb_Compare_on || FMS_DW.Delay1_DSTATE_b);

        /* Delay: '<S431>/Delay' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if ((((FMS_PrevZCX.Delay_Reset_ZCE_l == POS_ZCSIG) != (int32_T)
              rtb_LogicalOperator_aa) && (FMS_PrevZCX.Delay_Reset_ZCE_l !=
              UNINITIALIZED_ZCSIG)) || rtb_LogicalOperator_aa) {
          FMS_DW.icLoad_l = 1U;
        }

        FMS_PrevZCX.Delay_Reset_ZCE_l = rtb_LogicalOperator_aa;
        if (FMS_DW.icLoad_l != 0) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_DW.Delay_DSTATE_e[0] = FMS_U.INS_Out.x_R;
          FMS_DW.Delay_DSTATE_e[1] = FMS_U.INS_Out.y_R;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* RelationalOperator: '<S437>/Compare' incorporates:
         *  Constant: '<S437>/Constant'
         *  Delay: '<S431>/Delay1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        FMS_DW.Delay1_DSTATE_b = (FMS_B.Cmd_In.set_speed > 0.0F);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Switch: '<S427>/Switch2' incorporates:
         *  Constant: '<S427>/vel'
         *  Delay: '<S431>/Delay1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        if (FMS_DW.Delay1_DSTATE_b) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          rtb_Switch2_m = FMS_B.Cmd_In.set_speed;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        } else {
          rtb_Switch2_m = FMS_PARAM.MC_CRUISE_SPEED;
        }

        /* End of Switch: '<S427>/Switch2' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S431>/Sum' incorporates:
         *  Delay: '<S431>/Delay'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Subtract3_bq = FMS_B.Cmd_In.sp_waypoint[0] - FMS_DW.Delay_DSTATE_e[0];

        /* Sum: '<S432>/Sum' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_MathFunction_h_idx_1 = FMS_U.INS_Out.x_R - FMS_B.Cmd_In.sp_waypoint
          [0];

        /* Sum: '<S431>/Sum' incorporates:
         *  Delay: '<S431>/Delay'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Add4_d = FMS_B.Cmd_In.sp_waypoint[1] - FMS_DW.Delay_DSTATE_e[1];

        /* Sum: '<S432>/Sum' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Gain_hc = FMS_U.INS_Out.y_R - FMS_B.Cmd_In.sp_waypoint[1];

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Sqrt: '<S489>/Sqrt' incorporates:
         *  Math: '<S489>/Square'
         *  Sum: '<S432>/Sum'
         *  Sum: '<S489>/Sum of Elements'
         */
        rtb_Add3_f = sqrtf(rtb_MathFunction_h_idx_1 * rtb_MathFunction_h_idx_1 +
                           rtb_Gain_hc * rtb_Gain_hc);

        /* Gain: '<S432>/L1_GAIN' incorporates:
         *  Gain: '<S407>/Gain'
         */
        rtb_Saturation_n = FMS_PARAM.MC_L1_GAIN * rtb_Switch2_m;

        /* Switch: '<S432>/Switch' incorporates:
         *  Gain: '<S432>/L1_GAIN'
         *  Sum: '<S432>/Sum2'
         */
        if (rtb_Add3_f - rtb_Saturation_n >= 0.0F) {
          B = rtb_Switch2_m;
        } else {
          /* Gain: '<S432>/Gain' */
          B = 0.5F * rtb_Add3_f;

          /* Switch: '<S487>/Switch2' incorporates:
           *  Constant: '<S432>/Constant1'
           *  RelationalOperator: '<S487>/LowerRelop1'
           *  RelationalOperator: '<S487>/UpperRelop'
           *  Switch: '<S487>/Switch'
           */
          if (B > rtb_Switch2_m) {
            B = rtb_Switch2_m;
          } else {
            if (B < 0.5F) {
              /* Switch: '<S487>/Switch' incorporates:
               *  Constant: '<S432>/Constant1'
               */
              B = 0.5F;
            }
          }

          /* End of Switch: '<S487>/Switch2' */
        }

        /* End of Switch: '<S432>/Switch' */

        /* DiscreteIntegrator: '<S432>/Acceleration_Speed' */
        if (rtb_Compare_on || (FMS_DW.Acceleration_Speed_PrevResetS_j != 0)) {
          FMS_DW.Acceleration_Speed_DSTATE_j = 0.0F;
        }

        /* Switch: '<S488>/Switch2' incorporates:
         *  Constant: '<S432>/Constant2'
         *  DiscreteIntegrator: '<S432>/Acceleration_Speed'
         *  RelationalOperator: '<S488>/LowerRelop1'
         *  RelationalOperator: '<S488>/UpperRelop'
         *  Switch: '<S488>/Switch'
         */
        if (FMS_DW.Acceleration_Speed_DSTATE_j > rtb_Switch2_m) {
          rtb_Integrator1_a = rtb_Switch2_m;
        } else if (FMS_DW.Acceleration_Speed_DSTATE_j < 0.0F) {
          /* Switch: '<S488>/Switch' incorporates:
           *  Constant: '<S432>/Constant2'
           */
          rtb_Integrator1_a = 0.0F;
        } else {
          rtb_Integrator1_a = FMS_DW.Acceleration_Speed_DSTATE_j;
        }

        /* End of Switch: '<S488>/Switch2' */

        /* Switch: '<S432>/Switch1' incorporates:
         *  Sum: '<S432>/Sum1'
         */
        if (rtb_Integrator1_a - B >= 0.0F) {
          rtb_Integrator1_a = B;
        }

        /* End of Switch: '<S432>/Switch1' */

        /* DiscreteIntegrator: '<S479>/Discrete-Time Integrator' */
        if (rtb_LogicalOperator_aa || (FMS_DW.DiscreteTimeIntegrator_PrevRe_e !=
             0)) {
          FMS_DW.l1_heading_e = 0.0F;
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S451>/Motion State' incorporates:
         *  Constant: '<S451>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S451>/Square'
         *  Math: '<S451>/Square1'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sqrt: '<S451>/Sqrt'
         *  Sum: '<S451>/Add'
         */
        FMS_MotionState(0.0F, sqrtf(FMS_U.INS_Out.vn * FMS_U.INS_Out.vn +
          FMS_U.INS_Out.ve * FMS_U.INS_Out.ve), &rtb_state_c,
                        &FMS_DW.sf_MotionState);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S450>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_g;
        FMS_DW.SwitchCase_ActiveSubsystem_g = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_g = 0;
          break;

         case MotionState_Brake:
          FMS_DW.SwitchCase_ActiveSubsystem_g = 1;
          break;

         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_g = 2;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_g) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_g != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S450>/Hold Control' incorporates:
             *  ActionPort: '<S453>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S450>/Switch Case' */
            FMS_HoldControl_k_Reset(&FMS_DW.HoldControl_m);

            /* End of SystemReset for SubSystem: '<S450>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S450>/Hold Control' incorporates:
           *  ActionPort: '<S453>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl_m(FMS_U.INS_Out.x_R, FMS_U.INS_Out.y_R,
                            FMS_U.INS_Out.psi, FMS_B.Merge_a,
                            &FMS_ConstB.HoldControl_m, &FMS_DW.HoldControl_m);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S450>/Hold Control' */
          break;

         case 1:
          /* Outputs for IfAction SubSystem: '<S450>/Brake Control' incorporates:
           *  ActionPort: '<S452>/Action Port'
           */
          FMS_BrakeControl_h(FMS_B.Merge_a);

          /* End of Outputs for SubSystem: '<S450>/Brake Control' */
          break;

         case 2:
          if (FMS_DW.SwitchCase_ActiveSubsystem_g != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S450>/Move Control' incorporates:
             *  ActionPort: '<S454>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S450>/Switch Case' */
            FMS_MoveControl_i_Reset(&FMS_DW.MoveControl_j);

            /* End of SystemReset for SubSystem: '<S450>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S450>/Move Control' incorporates:
           *  ActionPort: '<S454>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl_j(FMS_U.Pilot_Cmd.stick_pitch,
                            FMS_U.Pilot_Cmd.stick_roll, FMS_B.Merge_a,
                            &FMS_ConstB.MoveControl_j, &FMS_DW.MoveControl_j);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S450>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S450>/Switch Case' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S441>/Motion Status' incorporates:
         *  Abs: '<S441>/Abs'
         *  Constant: '<S441>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        FMS_MotionStatus(0.0F, fabsf(FMS_U.INS_Out.vd), &rtb_state_c,
                         &FMS_DW.sf_MotionStatus);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S440>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_ld;
        FMS_DW.SwitchCase_ActiveSubsystem_ld = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_ld = 0;
          break;

         case MotionState_Brake:
          FMS_DW.SwitchCase_ActiveSubsystem_ld = 1;
          break;

         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_ld = 2;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_ld) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_ld != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S440>/Hold Control' incorporates:
             *  ActionPort: '<S443>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S440>/Switch Case' */
            FMS_HoldControl_Reset(&FMS_DW.HoldControl);

            /* End of SystemReset for SubSystem: '<S440>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S440>/Hold Control' incorporates:
           *  ActionPort: '<S443>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl(FMS_U.INS_Out.h_R, &FMS_B.Merge_jj,
                          &FMS_DW.HoldControl);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S440>/Hold Control' */
          break;

         case 1:
          /* Outputs for IfAction SubSystem: '<S440>/Brake Control' incorporates:
           *  ActionPort: '<S442>/Action Port'
           */
          FMS_BrakeControl(&FMS_B.Merge_jj);

          /* End of Outputs for SubSystem: '<S440>/Brake Control' */
          break;

         case 2:
          if (FMS_DW.SwitchCase_ActiveSubsystem_ld != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S440>/Move Control' incorporates:
             *  ActionPort: '<S444>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S440>/Switch Case' */
            FMS_MoveControl_Reset(&FMS_DW.MoveControl);

            /* End of SystemReset for SubSystem: '<S440>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S440>/Move Control' incorporates:
           *  ActionPort: '<S444>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl(FMS_U.Pilot_Cmd.stick_throttle, &FMS_B.Merge_jj,
                          &FMS_ConstB.MoveControl, &FMS_DW.MoveControl);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S440>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S440>/Switch Case' */

        /* Switch: '<S407>/Switch' incorporates:
         *  Product: '<S431>/Multiply'
         */
        if (rtb_Compare_on) {
          /* Saturate: '<S450>/Saturation1' */
          if (FMS_B.Merge_a[0] > FMS_PARAM.MC_VEL_XY_LIM) {
            rtb_TmpSignalConversionAtMath_c[0] = FMS_PARAM.MC_VEL_XY_LIM;
          } else if (FMS_B.Merge_a[0] < -FMS_PARAM.MC_VEL_XY_LIM) {
            rtb_TmpSignalConversionAtMath_c[0] = -FMS_PARAM.MC_VEL_XY_LIM;
          } else {
            rtb_TmpSignalConversionAtMath_c[0] = FMS_B.Merge_a[0];
          }

          if (FMS_B.Merge_a[1] > FMS_PARAM.MC_VEL_XY_LIM) {
            rtb_TmpSignalConversionAtMath_c[1] = FMS_PARAM.MC_VEL_XY_LIM;
          } else if (FMS_B.Merge_a[1] < -FMS_PARAM.MC_VEL_XY_LIM) {
            rtb_TmpSignalConversionAtMath_c[1] = -FMS_PARAM.MC_VEL_XY_LIM;
          } else {
            rtb_TmpSignalConversionAtMath_c[1] = FMS_B.Merge_a[1];
          }

          /* End of Saturate: '<S450>/Saturation1' */

          /* Saturate: '<S440>/Saturation1' */
          if (FMS_B.Merge_jj > FMS_PARAM.MC_VEL_Z_LIM) {
            rtb_TmpSignalConversionAtMath_c[2] = FMS_PARAM.MC_VEL_Z_LIM;
          } else if (FMS_B.Merge_jj < -FMS_PARAM.MC_VEL_Z_LIM) {
            rtb_TmpSignalConversionAtMath_c[2] = -FMS_PARAM.MC_VEL_Z_LIM;
          } else {
            rtb_TmpSignalConversionAtMath_c[2] = FMS_B.Merge_jj;
          }

          /* End of Saturate: '<S440>/Saturation1' */
        } else {
          /* SignalConversion: '<S486>/ConcatBufferAtVector Concatenate2In3' incorporates:
           *  Constant: '<S486>/Constant4'
           */
          rtb_Transpose[5] = 0.0F;

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* Gain: '<S485>/Gain' incorporates:
           *  DiscreteIntegrator: '<S479>/Discrete-Time Integrator'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S479>/Add'
           */
          rtb_MathFunction_p_idx_0 = -(FMS_U.INS_Out.psi - FMS_DW.l1_heading_e);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* Trigonometry: '<S486>/Trigonometric Function3' incorporates:
           *  Trigonometry: '<S486>/Trigonometric Function1'
           */
          rtb_Gain_hc = arm_cos_f32(rtb_MathFunction_p_idx_0);
          rtb_Transpose[4] = rtb_Gain_hc;

          /* Trigonometry: '<S486>/Trigonometric Function2' incorporates:
           *  Trigonometry: '<S486>/Trigonometric Function'
           */
          rtb_Sum_k_tmp = arm_sin_f32(rtb_MathFunction_p_idx_0);

          /* Gain: '<S486>/Gain' incorporates:
           *  Trigonometry: '<S486>/Trigonometric Function2'
           */
          rtb_Transpose[3] = -rtb_Sum_k_tmp;

          /* SignalConversion: '<S486>/ConcatBufferAtVector Concatenate1In3' incorporates:
           *  Constant: '<S486>/Constant3'
           */
          rtb_Transpose[2] = 0.0F;

          /* Trigonometry: '<S486>/Trigonometric Function' */
          rtb_Transpose[1] = rtb_Sum_k_tmp;

          /* Trigonometry: '<S486>/Trigonometric Function1' */
          rtb_Transpose[0] = rtb_Gain_hc;

          /* SignalConversion: '<S486>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_c[0];
          rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_c[1];
          rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_c[2];

          /* Sum: '<S481>/Sum of Elements' incorporates:
           *  Math: '<S481>/Math Function'
           *  SignalConversion: '<S481>/TmpSignal ConversionAtMath FunctionInport1'
           */
          rtb_Sum_k_tmp = rtb_Subtract3_bq * rtb_Subtract3_bq + rtb_Add4_d *
            rtb_Add4_d;

          /* Math: '<S481>/Math Function1' incorporates:
           *  Sum: '<S481>/Sum of Elements'
           *
           * About '<S481>/Math Function1':
           *  Operator: sqrt
           */
          if (rtb_Sum_k_tmp < 0.0F) {
            rtb_MathFunction_p_idx_0 = -sqrtf(fabsf(rtb_Sum_k_tmp));
          } else {
            rtb_MathFunction_p_idx_0 = sqrtf(rtb_Sum_k_tmp);
          }

          /* End of Math: '<S481>/Math Function1' */

          /* Switch: '<S481>/Switch' incorporates:
           *  Constant: '<S481>/Constant'
           *  Product: '<S481>/Product'
           */
          if (rtb_MathFunction_p_idx_0 > 0.0F) {
            rtb_Add3_f = rtb_Subtract3_bq;
            rtb_MathFunction_f_idx_1 = rtb_Add4_d;
          } else {
            rtb_Add3_f = 0.0F;
            rtb_MathFunction_f_idx_1 = 0.0F;
            rtb_MathFunction_p_idx_0 = 1.0F;
          }

          /* End of Switch: '<S481>/Switch' */

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* Sum: '<S434>/Sum1' incorporates:
           *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
           */
          rtb_MathFunction_h_idx_1 = FMS_B.Cmd_In.sp_waypoint[0] -
            FMS_B.Cmd_In.cur_waypoint[0];
          rtb_Gain_hc = FMS_B.Cmd_In.sp_waypoint[1] - FMS_B.Cmd_In.cur_waypoint
            [1];

          /* Sum: '<S434>/Sum' incorporates:
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
           */
          rtb_Sum_k_tmp = FMS_U.INS_Out.x_R - FMS_B.Cmd_In.cur_waypoint[0];
          rtb_MathFunction_p_idx_1 = FMS_U.INS_Out.y_R -
            FMS_B.Cmd_In.cur_waypoint[1];

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* Product: '<S434>/Divide' incorporates:
           *  Math: '<S435>/Square'
           *  Math: '<S436>/Square'
           *  Sqrt: '<S435>/Sqrt'
           *  Sqrt: '<S436>/Sqrt'
           *  Sum: '<S434>/Sum'
           *  Sum: '<S434>/Sum1'
           *  Sum: '<S435>/Sum of Elements'
           *  Sum: '<S436>/Sum of Elements'
           */
          rtb_Gain_hc = sqrtf(rtb_Sum_k_tmp * rtb_Sum_k_tmp +
                              rtb_MathFunction_p_idx_1 *
                              rtb_MathFunction_p_idx_1) / sqrtf
            (rtb_MathFunction_h_idx_1 * rtb_MathFunction_h_idx_1 + rtb_Gain_hc *
             rtb_Gain_hc);

          /* Saturate: '<S434>/Saturation' */
          if (rtb_Gain_hc > 1.0F) {
            rtb_Gain_hc = 1.0F;
          } else {
            if (rtb_Gain_hc < 0.0F) {
              rtb_Gain_hc = 0.0F;
            }
          }

          /* End of Saturate: '<S434>/Saturation' */

          /* Product: '<S477>/Multiply2' incorporates:
           *  Product: '<S481>/Divide'
           */
          rtb_Add3_f = rtb_Add3_f / rtb_MathFunction_p_idx_0 * rtb_Integrator1_a;
          rtb_MathFunction_f_idx_1 = rtb_MathFunction_f_idx_1 /
            rtb_MathFunction_p_idx_0 * rtb_Integrator1_a;

          /* Product: '<S431>/Multiply' */
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_Transpose_0[rtb_Compare_bv_0] = rtb_Transpose[rtb_Compare_bv_0 +
              3] * rtb_MathFunction_f_idx_1 + rtb_Transpose[rtb_Compare_bv_0] *
              rtb_Add3_f;
          }

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* Gain: '<S424>/Gain' incorporates:
           *  Inport: '<Root>/INS_Out'
           *  Product: '<S434>/Multiply'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
           *  Sum: '<S424>/Sum2'
           *  Sum: '<S434>/Add'
           *  Sum: '<S434>/Subtract'
           */
          rtb_Add3_f = (FMS_U.INS_Out.h_R - ((FMS_B.Cmd_In.sp_waypoint[2] -
            FMS_B.Cmd_In.cur_waypoint[2]) * rtb_Gain_hc +
            FMS_B.Cmd_In.cur_waypoint[2])) * FMS_PARAM.MC_Z_P;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          rtb_TmpSignalConversionAtMath_c[0] = rtb_Transpose_0[0];
          rtb_TmpSignalConversionAtMath_c[1] = rtb_Transpose_0[1];

          /* Saturate: '<S424>/Saturation1' incorporates:
           *  Product: '<S431>/Multiply'
           */
          if (rtb_Add3_f > FMS_PARAM.MC_VEL_Z_LIM) {
            rtb_TmpSignalConversionAtMath_c[2] = FMS_PARAM.MC_VEL_Z_LIM;
          } else if (rtb_Add3_f < -FMS_PARAM.MC_VEL_Z_LIM) {
            rtb_TmpSignalConversionAtMath_c[2] = -FMS_PARAM.MC_VEL_Z_LIM;
          } else {
            rtb_TmpSignalConversionAtMath_c[2] = rtb_Add3_f;
          }

          /* End of Saturate: '<S424>/Saturation1' */
        }

        /* End of Switch: '<S407>/Switch' */

        /* Delay: '<S409>/Delay' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if (FMS_DW.icLoad_j != 0) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_DW.Delay_DSTATE_a = FMS_U.INS_Out.psi;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        }

        /* DiscreteIntegrator: '<S412>/Integrator1' incorporates:
         *  Delay: '<S409>/Delay'
         */
        if (FMS_DW.Integrator1_IC_LOADING_j != 0) {
          FMS_DW.Integrator1_DSTATE_e = FMS_DW.Delay_DSTATE_a;
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Math: '<S416>/Rem' incorporates:
         *  Constant: '<S416>/Constant1'
         *  DiscreteIntegrator: '<S412>/Integrator1'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sum: '<S411>/Sum'
         */
        B = rt_remf(FMS_DW.Integrator1_DSTATE_e - FMS_U.INS_Out.psi, 6.28318548F);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Switch: '<S416>/Switch' incorporates:
         *  Abs: '<S416>/Abs'
         *  Constant: '<S416>/Constant'
         *  Constant: '<S417>/Constant'
         *  Product: '<S416>/Multiply'
         *  RelationalOperator: '<S417>/Compare'
         *  Sum: '<S416>/Add'
         */
        if (fabsf(B) > 3.14159274F) {
          /* Signum: '<S416>/Sign' */
          if (B < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else if (B > 0.0F) {
            rtb_Add3_f = 1.0F;
          } else {
            rtb_Add3_f = B;
          }

          /* End of Signum: '<S416>/Sign' */
          B -= 6.28318548F * rtb_Add3_f;
        }

        /* End of Switch: '<S416>/Switch' */

        /* Gain: '<S411>/Gain2' */
        B *= FMS_PARAM.MC_YAW_P;

        /* Saturate: '<S411>/Saturation' */
        if (B > FMS_PARAM.MC_YAWRATE_LIM) {
          B = FMS_PARAM.MC_YAWRATE_LIM;
        } else {
          if (B < -FMS_PARAM.MC_YAWRATE_LIM) {
            B = -FMS_PARAM.MC_YAWRATE_LIM;
          }
        }

        /* End of Saturate: '<S411>/Saturation' */

        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S356>/Bus Assignment1'
         *  Constant: '<S356>/Constant2'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S356>/Bus Assignment1' incorporates:
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_o;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_m;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion2_p;
        FMS_Y.FMS_Out.u_cmd = rtb_TmpSignalConversionAtMath_c[0];
        FMS_Y.FMS_Out.v_cmd = rtb_TmpSignalConversionAtMath_c[1];
        FMS_Y.FMS_Out.w_cmd = rtb_TmpSignalConversionAtMath_c[2];
        FMS_Y.FMS_Out.psi_rate_cmd = B;

        /* Sum: '<S483>/Sum of Elements' incorporates:
         *  Math: '<S483>/Math Function'
         *  SignalConversion: '<S483>/TmpSignal ConversionAtMath FunctionInport1'
         */
        rtb_Sum_k_tmp = rtb_Add4_d * rtb_Add4_d + rtb_Subtract3_bq *
          rtb_Subtract3_bq;

        /* Math: '<S483>/Math Function1' incorporates:
         *  Sum: '<S483>/Sum of Elements'
         *
         * About '<S483>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Sum_k_tmp < 0.0F) {
          B = -sqrtf(fabsf(rtb_Sum_k_tmp));
        } else {
          B = sqrtf(rtb_Sum_k_tmp);
        }

        /* End of Math: '<S483>/Math Function1' */

        /* Switch: '<S483>/Switch' incorporates:
         *  Constant: '<S483>/Constant'
         *  Product: '<S483>/Product'
         */
        if (B > 0.0F) {
          rtb_TmpSignalConversionAtMath_c[0] = rtb_Add4_d;
          rtb_TmpSignalConversionAtMath_c[1] = rtb_Subtract3_bq;
          rtb_TmpSignalConversionAtMath_c[2] = B;
        } else {
          rtb_TmpSignalConversionAtMath_c[0] = 0.0F;
          rtb_TmpSignalConversionAtMath_c[1] = 0.0F;
          rtb_TmpSignalConversionAtMath_c[2] = 1.0F;
        }

        /* End of Switch: '<S483>/Switch' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S471>/Sum of Elements' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S471>/Math Function'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sum: '<S469>/Sum of Elements'
         */
        rtb_Sum_k_tmp = FMS_U.INS_Out.vn * FMS_U.INS_Out.vn + FMS_U.INS_Out.ve *
          FMS_U.INS_Out.ve;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Math: '<S471>/Math Function1' incorporates:
         *  Sum: '<S471>/Sum of Elements'
         *
         * About '<S471>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Sum_k_tmp < 0.0F) {
          B = -sqrtf(fabsf(rtb_Sum_k_tmp));
        } else {
          B = sqrtf(rtb_Sum_k_tmp);
        }

        /* End of Math: '<S471>/Math Function1' */

        /* Switch: '<S471>/Switch' incorporates:
         *  Constant: '<S471>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Product: '<S471>/Product'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if (B > 0.0F) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          rtb_Add4_d = FMS_U.INS_Out.vn;
          rtb_MathFunction_f_idx_1 = FMS_U.INS_Out.ve;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          rtb_MathFunction_f_idx_2 = B;
        } else {
          rtb_Add4_d = 0.0F;
          rtb_MathFunction_f_idx_1 = 0.0F;
          rtb_MathFunction_f_idx_2 = 1.0F;
        }

        /* End of Switch: '<S471>/Switch' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S431>/Sum1' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Switch_mp_idx_1 = FMS_B.Cmd_In.sp_waypoint[0] - FMS_U.INS_Out.x_R;
        rtb_Switch_mp_idx_0 = FMS_B.Cmd_In.sp_waypoint[1] - FMS_U.INS_Out.y_R;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Sum: '<S484>/Sum of Elements' incorporates:
         *  Math: '<S484>/Math Function'
         *  Sum: '<S431>/Sum1'
         */
        rtb_Subtract3_bq = rtb_Switch_mp_idx_0 * rtb_Switch_mp_idx_0 +
          rtb_Switch_mp_idx_1 * rtb_Switch_mp_idx_1;

        /* Math: '<S484>/Math Function1' incorporates:
         *  Sum: '<S484>/Sum of Elements'
         *
         * About '<S484>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Subtract3_bq < 0.0F) {
          B = -sqrtf(fabsf(rtb_Subtract3_bq));
        } else {
          B = sqrtf(rtb_Subtract3_bq);
        }

        /* End of Math: '<S484>/Math Function1' */

        /* Switch: '<S484>/Switch' incorporates:
         *  Constant: '<S484>/Constant'
         *  Product: '<S484>/Product'
         */
        if (B > 0.0F) {
          rtb_Switch_mp_idx_2 = B;
        } else {
          rtb_Switch_mp_idx_0 = 0.0F;
          rtb_Switch_mp_idx_1 = 0.0F;
          rtb_Switch_mp_idx_2 = 1.0F;
        }

        /* End of Switch: '<S484>/Switch' */

        /* Delay: '<S408>/Delay' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if (FMS_DW.icLoad_c != 0) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_DW.Delay_DSTATE_p[0] = FMS_U.INS_Out.x_R;
          FMS_DW.Delay_DSTATE_p[1] = FMS_U.INS_Out.y_R;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S356>/Sum' incorporates:
         *  Delay: '<S408>/Delay'
         *  MATLAB Function: '<S429>/OutRegionRegWP'
         *  MATLAB Function: '<S429>/SearchL1RefWP'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_MathFunction_h_idx_1 = FMS_B.Cmd_In.sp_waypoint[0] -
          FMS_DW.Delay_DSTATE_p[0];
        rtb_Gain_hc = FMS_B.Cmd_In.sp_waypoint[1] - FMS_DW.Delay_DSTATE_p[1];

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Sum: '<S423>/Sum of Elements' incorporates:
         *  Math: '<S423>/Math Function'
         *  Sum: '<S356>/Sum'
         */
        rtb_Subtract3_bq = rtb_Gain_hc * rtb_Gain_hc + rtb_MathFunction_h_idx_1 *
          rtb_MathFunction_h_idx_1;

        /* Math: '<S423>/Math Function1' incorporates:
         *  Sum: '<S423>/Sum of Elements'
         *
         * About '<S423>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Subtract3_bq < 0.0F) {
          B = -sqrtf(fabsf(rtb_Subtract3_bq));
        } else {
          B = sqrtf(rtb_Subtract3_bq);
        }

        /* End of Math: '<S423>/Math Function1' */

        /* Switch: '<S423>/Switch' incorporates:
         *  Constant: '<S423>/Constant'
         *  Product: '<S423>/Product'
         *  Sum: '<S356>/Sum'
         */
        if (B > 0.0F) {
          rtb_Switch_f3_idx_0 = rtb_Gain_hc;
          rtb_Switch_f3_idx_1 = rtb_MathFunction_h_idx_1;
          rtb_Switch_f3_idx_2 = B;
        } else {
          rtb_Switch_f3_idx_0 = 0.0F;
          rtb_Switch_f3_idx_1 = 0.0F;
          rtb_Switch_f3_idx_2 = 1.0F;
        }

        /* End of Switch: '<S423>/Switch' */

        /* Product: '<S471>/Divide' */
        rtb_Sum_ff[0] = rtb_Add4_d / rtb_MathFunction_f_idx_2;
        rtb_Sum_ff[1] = rtb_MathFunction_f_idx_1 / rtb_MathFunction_f_idx_2;

        /* Sum: '<S474>/Sum of Elements' incorporates:
         *  Math: '<S474>/Math Function'
         *  SignalConversion: '<S474>/TmpSignal ConversionAtMath FunctionInport1'
         */
        rtb_Subtract3_bq = rtb_Sum_ff[1] * rtb_Sum_ff[1] + rtb_Sum_ff[0] *
          rtb_Sum_ff[0];

        /* Math: '<S474>/Math Function1' incorporates:
         *  Sum: '<S474>/Sum of Elements'
         *
         * About '<S474>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Subtract3_bq < 0.0F) {
          B = -sqrtf(fabsf(rtb_Subtract3_bq));
        } else {
          B = sqrtf(rtb_Subtract3_bq);
        }

        /* End of Math: '<S474>/Math Function1' */

        /* Switch: '<S474>/Switch' incorporates:
         *  Constant: '<S474>/Constant'
         *  Product: '<S474>/Product'
         */
        if (B > 0.0F) {
          rtb_Add4_d = rtb_Sum_ff[1];
          rtb_MathFunction_f_idx_1 = rtb_Sum_ff[0];
          rtb_MathFunction_f_idx_2 = B;
        } else {
          rtb_Add4_d = 0.0F;
          rtb_MathFunction_f_idx_1 = 0.0F;
          rtb_MathFunction_f_idx_2 = 1.0F;
        }

        /* End of Switch: '<S474>/Switch' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* MATLAB Function: '<S429>/NearbyRefWP' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        FMS_NearbyRefWP(&rtb_MatrixConcatenate3[0], FMS_U.INS_Out.x_R,
                        FMS_U.INS_Out.y_R, rtb_Saturation_n, rtb_Sum_ff,
                        &rtb_MathFunction_h_idx_0);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* MATLAB Function: '<S429>/SearchL1RefWP' incorporates:
         *  Delay: '<S408>/Delay'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Subtract3_bq = rtb_MathFunction_h_idx_1 * rtb_MathFunction_h_idx_1 +
          rtb_Gain_hc * rtb_Gain_hc;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        B = (rtb_MathFunction_h_idx_1 * (FMS_DW.Delay_DSTATE_p[0] -
              FMS_U.INS_Out.x_R) + rtb_Gain_hc * (FMS_DW.Delay_DSTATE_p[1] -
              FMS_U.INS_Out.y_R)) * 2.0F;
        D = B * B - (((((FMS_U.INS_Out.x_R * FMS_U.INS_Out.x_R +
                         FMS_U.INS_Out.y_R * FMS_U.INS_Out.y_R) +
                        FMS_DW.Delay_DSTATE_p[0] * FMS_DW.Delay_DSTATE_p[0]) +
                       FMS_DW.Delay_DSTATE_p[1] * FMS_DW.Delay_DSTATE_p[1]) -
                      (FMS_U.INS_Out.x_R * FMS_DW.Delay_DSTATE_p[0] +
                       FMS_U.INS_Out.y_R * FMS_DW.Delay_DSTATE_p[1]) * 2.0F) -
                     rtb_Saturation_n * rtb_Saturation_n) * (4.0F *
          rtb_Subtract3_bq);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_Add3_f = -1.0F;
        rtb_MathFunction_p_idx_0 = 0.0F;
        rtb_MathFunction_p_idx_1 = 0.0F;
        guard1 = false;
        if (D > 0.0F) {
          u1_tmp = sqrtf(D);
          D = (-B + u1_tmp) / (2.0F * rtb_Subtract3_bq);
          rtb_Subtract3_bq = (-B - u1_tmp) / (2.0F * rtb_Subtract3_bq);
          if ((D >= 0.0F) && (D <= 1.0F) && (rtb_Subtract3_bq >= 0.0F) &&
              (rtb_Subtract3_bq <= 1.0F)) {
            rtb_Add3_f = fmaxf(D, rtb_Subtract3_bq);
            guard1 = true;
          } else if ((D >= 0.0F) && (D <= 1.0F)) {
            rtb_Add3_f = D;
            guard1 = true;
          } else {
            if ((rtb_Subtract3_bq >= 0.0F) && (rtb_Subtract3_bq <= 1.0F)) {
              rtb_Add3_f = rtb_Subtract3_bq;
              guard1 = true;
            }
          }
        } else {
          if (D == 0.0F) {
            D = -B / (2.0F * rtb_Subtract3_bq);
            if ((D >= 0.0F) && (D <= 1.0F)) {
              rtb_Add3_f = D;
              guard1 = true;
            }
          }
        }

        if (guard1) {
          rtb_MathFunction_p_idx_0 = rtb_MathFunction_h_idx_1 * rtb_Add3_f +
            FMS_DW.Delay_DSTATE_p[0];
          rtb_MathFunction_p_idx_1 = rtb_Gain_hc * rtb_Add3_f +
            FMS_DW.Delay_DSTATE_p[1];
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* MATLAB Function: '<S429>/OutRegionRegWP' incorporates:
         *  Delay: '<S408>/Delay'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Subtract3_bq = ((FMS_U.INS_Out.y_R - FMS_DW.Delay_DSTATE_p[1]) *
                            rtb_Gain_hc + (FMS_U.INS_Out.x_R -
          FMS_DW.Delay_DSTATE_p[0]) * rtb_MathFunction_h_idx_1) /
          (rtb_MathFunction_h_idx_1 * rtb_MathFunction_h_idx_1 + rtb_Gain_hc *
           rtb_Gain_hc);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_FixPtRelationalOperator_me = (rtb_Subtract3_bq <= 0.0F);
        rtb_LogicalOperator_a4 = (rtb_Subtract3_bq >= 1.0F);
        if (rtb_FixPtRelationalOperator_me) {
          D = FMS_DW.Delay_DSTATE_p[0];
        } else if (rtb_LogicalOperator_a4) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          D = FMS_B.Cmd_In.sp_waypoint[0];

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        } else {
          D = rtb_Subtract3_bq * rtb_MathFunction_h_idx_1 +
            FMS_DW.Delay_DSTATE_p[0];
        }

        /* Switch: '<S429>/Switch1' incorporates:
         *  Constant: '<S464>/Constant'
         *  RelationalOperator: '<S464>/Compare'
         */
        if (rtb_MathFunction_h_idx_0 <= 0.0F) {
          /* Switch: '<S429>/Switch' incorporates:
           *  Constant: '<S463>/Constant'
           *  MATLAB Function: '<S429>/SearchL1RefWP'
           *  RelationalOperator: '<S463>/Compare'
           */
          if (rtb_Add3_f >= 0.0F) {
            rtb_Sum_ff[0] = rtb_MathFunction_p_idx_0;
            rtb_Sum_ff[1] = rtb_MathFunction_p_idx_1;
          } else {
            rtb_Sum_ff[0] = D;

            /* MATLAB Function: '<S429>/OutRegionRegWP' incorporates:
             *  Delay: '<S408>/Delay'
             *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
             */
            if (rtb_FixPtRelationalOperator_me) {
              rtb_Sum_ff[1] = FMS_DW.Delay_DSTATE_p[1];
            } else if (rtb_LogicalOperator_a4) {
              /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
              rtb_Sum_ff[1] = FMS_B.Cmd_In.sp_waypoint[1];

              /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
            } else {
              rtb_Sum_ff[1] = rtb_Subtract3_bq * rtb_Gain_hc +
                FMS_DW.Delay_DSTATE_p[1];
            }
          }

          /* End of Switch: '<S429>/Switch' */
        }

        /* End of Switch: '<S429>/Switch1' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S430>/Subtract' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Gain_hc = rtb_Sum_ff[0] - FMS_U.INS_Out.x_R;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_Sum_ff[0] = rtb_Gain_hc;
        rtb_Add3_f = rtb_Gain_hc * rtb_Gain_hc;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S430>/Subtract' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S472>/Math Function'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Gain_hc = rtb_Sum_ff[1] - FMS_U.INS_Out.y_R;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Math: '<S472>/Math Function' incorporates:
         *  Math: '<S470>/Square'
         */
        rtb_Subtract3_bq = rtb_Gain_hc * rtb_Gain_hc;

        /* Sum: '<S472>/Sum of Elements' incorporates:
         *  Math: '<S472>/Math Function'
         */
        rtb_MathFunction_p_idx_0 = rtb_Subtract3_bq + rtb_Add3_f;

        /* Math: '<S472>/Math Function1' incorporates:
         *  Sum: '<S472>/Sum of Elements'
         *
         * About '<S472>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_MathFunction_p_idx_0 < 0.0F) {
          B = -sqrtf(fabsf(rtb_MathFunction_p_idx_0));
        } else {
          B = sqrtf(rtb_MathFunction_p_idx_0);
        }

        /* End of Math: '<S472>/Math Function1' */

        /* Switch: '<S472>/Switch' incorporates:
         *  Constant: '<S472>/Constant'
         *  Product: '<S472>/Product'
         */
        if (B > 0.0F) {
          rtb_MatrixConcatenate3[0] = rtb_Sum_ff[0];
          rtb_MatrixConcatenate3[1] = rtb_Gain_hc;
          rtb_MatrixConcatenate3[2] = B;
        } else {
          rtb_MatrixConcatenate3[0] = 0.0F;
          rtb_MatrixConcatenate3[1] = 0.0F;
          rtb_MatrixConcatenate3[2] = 1.0F;
        }

        /* End of Switch: '<S472>/Switch' */

        /* Product: '<S472>/Divide' */
        rtb_MathFunction_h_idx_0 = rtb_MatrixConcatenate3[0] /
          rtb_MatrixConcatenate3[2];
        rtb_MathFunction_h_idx_1 = rtb_MatrixConcatenate3[1] /
          rtb_MatrixConcatenate3[2];

        /* Sum: '<S475>/Sum of Elements' incorporates:
         *  Math: '<S475>/Math Function'
         *  SignalConversion: '<S475>/TmpSignal ConversionAtMath FunctionInport1'
         */
        rtb_MathFunction_p_idx_0 = rtb_MathFunction_h_idx_1 *
          rtb_MathFunction_h_idx_1 + rtb_MathFunction_h_idx_0 *
          rtb_MathFunction_h_idx_0;

        /* Math: '<S475>/Math Function1' incorporates:
         *  Sum: '<S475>/Sum of Elements'
         *
         * About '<S475>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_MathFunction_p_idx_0 < 0.0F) {
          B = -sqrtf(fabsf(rtb_MathFunction_p_idx_0));
        } else {
          B = sqrtf(rtb_MathFunction_p_idx_0);
        }

        /* End of Math: '<S475>/Math Function1' */

        /* Switch: '<S475>/Switch' incorporates:
         *  Constant: '<S475>/Constant'
         *  Product: '<S475>/Product'
         */
        if (B > 0.0F) {
          rtb_MatrixConcatenate3[0] = rtb_MathFunction_h_idx_1;
          rtb_MatrixConcatenate3[1] = rtb_MathFunction_h_idx_0;
          rtb_MatrixConcatenate3[2] = B;
        } else {
          rtb_MatrixConcatenate3[0] = 0.0F;
          rtb_MatrixConcatenate3[1] = 0.0F;
          rtb_MatrixConcatenate3[2] = 1.0F;
        }

        /* End of Switch: '<S475>/Switch' */

        /* Product: '<S475>/Divide' */
        rtb_MathFunction_h_idx_0 = rtb_MatrixConcatenate3[0] /
          rtb_MatrixConcatenate3[2];

        /* Math: '<S470>/Square' */
        rtb_Add3_f = rtb_Sum_ff[0] * rtb_Sum_ff[0];

        /* Product: '<S423>/Divide' */
        rtb_MathFunction_p_idx_0 = rtb_Switch_f3_idx_0 / rtb_Switch_f3_idx_2;

        /* Product: '<S484>/Divide' */
        D = rtb_Switch_mp_idx_0 / rtb_Switch_mp_idx_2;

        /* Product: '<S483>/Divide' */
        rtb_Switch_mp_idx_0 = rtb_TmpSignalConversionAtMath_c[0] /
          rtb_TmpSignalConversionAtMath_c[2];
        rtb_Sum_ff[0] = rtb_Add4_d / rtb_MathFunction_f_idx_2;

        /* Product: '<S475>/Divide' incorporates:
         *  Product: '<S474>/Divide'
         */
        rtb_MathFunction_h_idx_1 = rtb_MatrixConcatenate3[1] /
          rtb_MatrixConcatenate3[2];

        /* Product: '<S474>/Divide' */
        rtb_Gain_hc = rtb_MathFunction_f_idx_1 / rtb_MathFunction_f_idx_2;

        /* Product: '<S423>/Divide' */
        rtb_MathFunction_p_idx_1 = rtb_Switch_f3_idx_1 / rtb_Switch_f3_idx_2;

        /* Product: '<S484>/Divide' */
        rtb_Add4_d = rtb_Switch_mp_idx_1 / rtb_Switch_mp_idx_2;

        /* Product: '<S483>/Divide' */
        rtb_MathFunction_f_idx_1 = rtb_TmpSignalConversionAtMath_c[1] /
          rtb_TmpSignalConversionAtMath_c[2];

        /* Sum: '<S482>/Subtract' incorporates:
         *  Product: '<S482>/Multiply'
         *  Product: '<S482>/Multiply1'
         */
        B = D * rtb_MathFunction_f_idx_1 - rtb_Add4_d * rtb_Switch_mp_idx_0;

        /* Signum: '<S478>/Sign1' */
        if (B < 0.0F) {
          B = -1.0F;
        } else {
          if (B > 0.0F) {
            B = 1.0F;
          }
        }

        /* End of Signum: '<S478>/Sign1' */

        /* Switch: '<S478>/Switch2' incorporates:
         *  Constant: '<S478>/Constant4'
         */
        if (B == 0.0F) {
          B = 1.0F;
        }

        /* End of Switch: '<S478>/Switch2' */

        /* DotProduct: '<S478>/Dot Product' */
        rtb_Add4_d = rtb_Switch_mp_idx_0 * D + rtb_MathFunction_f_idx_1 *
          rtb_Add4_d;

        /* Trigonometry: '<S478>/Acos' incorporates:
         *  DotProduct: '<S478>/Dot Product'
         */
        if (rtb_Add4_d > 1.0F) {
          rtb_Add4_d = 1.0F;
        } else {
          if (rtb_Add4_d < -1.0F) {
            rtb_Add4_d = -1.0F;
          }
        }

        /* Product: '<S478>/Multiply' incorporates:
         *  Trigonometry: '<S478>/Acos'
         */
        B *= acosf(rtb_Add4_d);

        /* Abs: '<S431>/Abs' */
        B = fabsf(B);

        /* RelationalOperator: '<S476>/Compare' incorporates:
         *  Constant: '<S476>/Constant'
         *  Delay: '<S431>/Delay1'
         */
        FMS_DW.Delay1_DSTATE_b = (B > 1.57079637F);

        /* Sqrt: '<S469>/Sqrt' */
        rtb_Add4_d = sqrtf(rtb_Sum_k_tmp);

        /* Math: '<S430>/Square' */
        rtb_MathFunction_f_idx_1 = rtb_Add4_d * rtb_Add4_d;

        /* Sum: '<S473>/Subtract' incorporates:
         *  Product: '<S473>/Multiply'
         *  Product: '<S473>/Multiply1'
         */
        rtb_Add4_d = rtb_MathFunction_h_idx_0 * rtb_Gain_hc -
          rtb_MathFunction_h_idx_1 * rtb_Sum_ff[0];

        /* Signum: '<S468>/Sign1' */
        if (rtb_Add4_d < 0.0F) {
          rtb_Add4_d = -1.0F;
        } else {
          if (rtb_Add4_d > 0.0F) {
            rtb_Add4_d = 1.0F;
          }
        }

        /* End of Signum: '<S468>/Sign1' */

        /* Switch: '<S468>/Switch2' incorporates:
         *  Constant: '<S468>/Constant4'
         */
        if (rtb_Add4_d == 0.0F) {
          rtb_Add4_d = 1.0F;
        }

        /* End of Switch: '<S468>/Switch2' */

        /* DotProduct: '<S468>/Dot Product' */
        rtb_Gain_hc = rtb_Sum_ff[0] * rtb_MathFunction_h_idx_0 + rtb_Gain_hc *
          rtb_MathFunction_h_idx_1;

        /* Trigonometry: '<S468>/Acos' incorporates:
         *  DotProduct: '<S468>/Dot Product'
         */
        if (rtb_Gain_hc > 1.0F) {
          rtb_Gain_hc = 1.0F;
        } else {
          if (rtb_Gain_hc < -1.0F) {
            rtb_Gain_hc = -1.0F;
          }
        }

        /* Product: '<S468>/Multiply' incorporates:
         *  Trigonometry: '<S468>/Acos'
         */
        rtb_Add4_d *= acosf(rtb_Gain_hc);

        /* Saturate: '<S430>/Saturation' */
        if (rtb_Add4_d > 1.57079637F) {
          rtb_Add4_d = 1.57079637F;
        } else {
          if (rtb_Add4_d < -1.57079637F) {
            rtb_Add4_d = -1.57079637F;
          }
        }

        /* End of Saturate: '<S430>/Saturation' */

        /* Switch: '<S480>/Switch2' incorporates:
         *  Constant: '<S431>/Constant1'
         *  RelationalOperator: '<S480>/LowerRelop1'
         *  RelationalOperator: '<S480>/UpperRelop'
         *  Switch: '<S480>/Switch'
         */
        if (rtb_Integrator1_a > rtb_Switch2_m) {
          rtb_Integrator1_a = rtb_Switch2_m;
        } else {
          if (rtb_Integrator1_a < 0.5F) {
            /* Switch: '<S480>/Switch' incorporates:
             *  Constant: '<S431>/Constant1'
             */
            rtb_Integrator1_a = 0.5F;
          }
        }

        /* End of Switch: '<S480>/Switch2' */

        /* Product: '<S431>/Divide1' incorporates:
         *  Constant: '<S430>/Constant'
         *  Gain: '<S430>/Gain'
         *  MinMax: '<S430>/Max'
         *  MinMax: '<S430>/Min'
         *  Product: '<S430>/Divide'
         *  Product: '<S430>/Multiply1'
         *  Sqrt: '<S470>/Sqrt'
         *  Sum: '<S470>/Sum of Elements'
         *  Trigonometry: '<S430>/Sin'
         */
        rtb_Add4_d = 2.0F * rtb_MathFunction_f_idx_1 * arm_sin_f32(rtb_Add4_d) /
          fminf(rtb_Saturation_n, fmaxf(sqrtf(rtb_Subtract3_bq + rtb_Add3_f),
                 0.5F)) / rtb_Integrator1_a;

        /* Saturate: '<S431>/Saturation' */
        if (rtb_Add4_d > 0.314159274F) {
          rtb_Saturation_n = 0.314159274F;
        } else if (rtb_Add4_d < -0.314159274F) {
          rtb_Saturation_n = -0.314159274F;
        } else {
          rtb_Saturation_n = rtb_Add4_d;
        }

        /* End of Saturate: '<S431>/Saturation' */

        /* Sum: '<S421>/Subtract' incorporates:
         *  Product: '<S421>/Multiply'
         *  Product: '<S421>/Multiply1'
         */
        rtb_Add4_d = rtb_MathFunction_p_idx_0 * FMS_ConstB.Divide[1] -
          rtb_MathFunction_p_idx_1 * FMS_ConstB.Divide[0];

        /* Signum: '<S410>/Sign1' */
        if (rtb_Add4_d < 0.0F) {
          rtb_Add4_d = -1.0F;
        } else {
          if (rtb_Add4_d > 0.0F) {
            rtb_Add4_d = 1.0F;
          }
        }

        /* End of Signum: '<S410>/Sign1' */

        /* Switch: '<S410>/Switch2' incorporates:
         *  Constant: '<S410>/Constant4'
         */
        if (rtb_Add4_d == 0.0F) {
          rtb_Add4_d = 1.0F;
        }

        /* End of Switch: '<S410>/Switch2' */

        /* DotProduct: '<S410>/Dot Product' */
        rtb_Add3_f = FMS_ConstB.Divide[0] * rtb_MathFunction_p_idx_0 +
          FMS_ConstB.Divide[1] * rtb_MathFunction_p_idx_1;

        /* Trigonometry: '<S410>/Acos' incorporates:
         *  DotProduct: '<S410>/Dot Product'
         */
        if (rtb_Add3_f > 1.0F) {
          rtb_Add3_f = 1.0F;
        } else {
          if (rtb_Add3_f < -1.0F) {
            rtb_Add3_f = -1.0F;
          }
        }

        /* Product: '<S410>/Multiply' incorporates:
         *  Trigonometry: '<S410>/Acos'
         */
        rtb_Add4_d *= acosf(rtb_Add3_f);

        /* Math: '<S413>/Rem' incorporates:
         *  Constant: '<S413>/Constant1'
         *  Delay: '<S409>/Delay'
         *  Sum: '<S409>/Sum2'
         */
        B = rt_remf(rtb_Add4_d - FMS_DW.Delay_DSTATE_a, 6.28318548F);

        /* Switch: '<S413>/Switch' incorporates:
         *  Abs: '<S413>/Abs'
         *  Constant: '<S413>/Constant'
         *  Constant: '<S419>/Constant'
         *  Product: '<S413>/Multiply'
         *  RelationalOperator: '<S419>/Compare'
         *  Sum: '<S413>/Add'
         */
        if (fabsf(B) > 3.14159274F) {
          /* Signum: '<S413>/Sign' */
          if (B < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else if (B > 0.0F) {
            rtb_Add3_f = 1.0F;
          } else {
            rtb_Add3_f = B;
          }

          /* End of Signum: '<S413>/Sign' */
          B -= 6.28318548F * rtb_Add3_f;
        }

        /* End of Switch: '<S413>/Switch' */

        /* Sum: '<S409>/Sum' incorporates:
         *  Delay: '<S409>/Delay'
         */
        rtb_Add3_f = B + FMS_DW.Delay_DSTATE_a;

        /* Product: '<S418>/Multiply1' incorporates:
         *  Constant: '<S418>/const1'
         *  DiscreteIntegrator: '<S412>/Integrator'
         */
        B = FMS_DW.Integrator_DSTATE_b * 0.785398185F;

        /* Sum: '<S418>/Add' incorporates:
         *  DiscreteIntegrator: '<S412>/Integrator1'
         *  Sum: '<S412>/Subtract'
         */
        rtb_Subtract3_bq = (FMS_DW.Integrator1_DSTATE_e - rtb_Add3_f) + B;

        /* Signum: '<S418>/Sign' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else if (rtb_Subtract3_bq > 0.0F) {
          rtb_Add3_f = 1.0F;
        } else {
          rtb_Add3_f = rtb_Subtract3_bq;
        }

        /* End of Signum: '<S418>/Sign' */

        /* Sum: '<S418>/Add2' incorporates:
         *  Abs: '<S418>/Abs'
         *  Gain: '<S418>/Gain'
         *  Gain: '<S418>/Gain1'
         *  Product: '<S418>/Multiply2'
         *  Product: '<S418>/Multiply3'
         *  Sqrt: '<S418>/Sqrt'
         *  Sum: '<S418>/Add1'
         *  Sum: '<S418>/Subtract'
         */
        rtb_MathFunction_h_idx_0 = (sqrtf((8.0F * fabsf(rtb_Subtract3_bq) +
          FMS_ConstB.d_l) * FMS_ConstB.d_l) - FMS_ConstB.d_l) * 0.5F *
          rtb_Add3_f + B;

        /* Sum: '<S418>/Add4' */
        rtb_Switch2_m = (rtb_Subtract3_bq - rtb_MathFunction_h_idx_0) + B;

        /* Sum: '<S418>/Add3' */
        rtb_Add3_f = rtb_Subtract3_bq + FMS_ConstB.d_l;

        /* Sum: '<S418>/Subtract1' */
        rtb_Subtract3_bq -= FMS_ConstB.d_l;

        /* Signum: '<S418>/Sign1' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S418>/Sign1' */

        /* Signum: '<S418>/Sign2' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S418>/Sign2' */

        /* Sum: '<S418>/Add5' incorporates:
         *  Gain: '<S418>/Gain2'
         *  Product: '<S418>/Multiply4'
         *  Sum: '<S418>/Subtract2'
         */
        rtb_MathFunction_h_idx_0 += (rtb_Add3_f - rtb_Subtract3_bq) * 0.5F *
          rtb_Switch2_m;

        /* Sum: '<S418>/Add6' */
        rtb_Add3_f = rtb_MathFunction_h_idx_0 + FMS_ConstB.d_l;

        /* Sum: '<S418>/Subtract3' */
        rtb_Subtract3_bq = rtb_MathFunction_h_idx_0 - FMS_ConstB.d_l;

        /* Product: '<S418>/Divide' */
        rtb_Switch2_m = rtb_MathFunction_h_idx_0 / FMS_ConstB.d_l;

        /* Signum: '<S418>/Sign5' incorporates:
         *  Signum: '<S418>/Sign6'
         */
        if (rtb_MathFunction_h_idx_0 < 0.0F) {
          rtb_Gain_hc = -1.0F;

          /* Signum: '<S418>/Sign6' */
          rtb_Sum_k_tmp = -1.0F;
        } else if (rtb_MathFunction_h_idx_0 > 0.0F) {
          rtb_Gain_hc = 1.0F;

          /* Signum: '<S418>/Sign6' */
          rtb_Sum_k_tmp = 1.0F;
        } else {
          rtb_Gain_hc = rtb_MathFunction_h_idx_0;

          /* Signum: '<S418>/Sign6' */
          rtb_Sum_k_tmp = rtb_MathFunction_h_idx_0;
        }

        /* End of Signum: '<S418>/Sign5' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S409>/Sum1' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Add4_d -= FMS_U.INS_Out.psi;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Math: '<S414>/Rem' incorporates:
         *  Constant: '<S414>/Constant1'
         */
        rtb_MathFunction_h_idx_0 = rt_remf(rtb_Add4_d, 6.28318548F);

        /* Switch: '<S414>/Switch' incorporates:
         *  Abs: '<S414>/Abs'
         *  Constant: '<S414>/Constant'
         *  Constant: '<S420>/Constant'
         *  Product: '<S414>/Multiply'
         *  RelationalOperator: '<S420>/Compare'
         *  Sum: '<S414>/Add'
         */
        if (fabsf(rtb_MathFunction_h_idx_0) > 3.14159274F) {
          /* Signum: '<S414>/Sign' */
          if (rtb_MathFunction_h_idx_0 < 0.0F) {
            rtb_Add4_d = -1.0F;
          } else if (rtb_MathFunction_h_idx_0 > 0.0F) {
            rtb_Add4_d = 1.0F;
          } else {
            rtb_Add4_d = rtb_MathFunction_h_idx_0;
          }

          /* End of Signum: '<S414>/Sign' */
          rtb_MathFunction_h_idx_0 -= 6.28318548F * rtb_Add4_d;
        }

        /* End of Switch: '<S414>/Switch' */

        /* Abs: '<S407>/Abs' */
        rtb_MathFunction_h_idx_0 = fabsf(rtb_MathFunction_h_idx_0);

        /* Update for DiscreteIntegrator: '<S433>/Discrete-Time Integrator' incorporates:
         *  Constant: '<S425>/Constant'
         *  RelationalOperator: '<S425>/Compare'
         */
        FMS_DW.DiscreteTimeIntegrator_DSTATE_m = (uint8_T)((uint32_T)
          (rtb_MathFunction_h_idx_0 <= 0.17453292F) +
          FMS_DW.DiscreteTimeIntegrator_DSTATE_m);
        if (FMS_DW.DiscreteTimeIntegrator_DSTATE_m >= 100) {
          FMS_DW.DiscreteTimeIntegrator_DSTATE_m = 100U;
        } else {
          if (FMS_DW.DiscreteTimeIntegrator_DSTATE_m <= 0) {
            FMS_DW.DiscreteTimeIntegrator_DSTATE_m = 0U;
          }
        }

        /* End of Update for DiscreteIntegrator: '<S433>/Discrete-Time Integrator' */

        /* Update for Delay: '<S431>/Delay' */
        FMS_DW.icLoad_l = 0U;

        /* Update for DiscreteIntegrator: '<S432>/Acceleration_Speed' incorporates:
         *  Constant: '<S432>/Constant'
         */
        FMS_DW.Acceleration_Speed_DSTATE_j += 0.004F * FMS_PARAM.MC_CRUISE_ACC;
        FMS_DW.Acceleration_Speed_PrevResetS_j = (int8_T)rtb_Compare_on;

        /* Update for DiscreteIntegrator: '<S479>/Discrete-Time Integrator' */
        FMS_DW.l1_heading_e += 0.004F * rtb_Saturation_n;
        FMS_DW.DiscreteTimeIntegrator_PrevRe_e = (int8_T)rtb_LogicalOperator_aa;

        /* Update for Delay: '<S409>/Delay' */
        FMS_DW.icLoad_j = 0U;

        /* Update for DiscreteIntegrator: '<S412>/Integrator1' incorporates:
         *  DiscreteIntegrator: '<S412>/Integrator'
         */
        FMS_DW.Integrator1_IC_LOADING_j = 0U;
        FMS_DW.Integrator1_DSTATE_e += 0.004F * FMS_DW.Integrator_DSTATE_b;

        /* Update for Delay: '<S408>/Delay' */
        FMS_DW.icLoad_c = 0U;

        /* Signum: '<S418>/Sign3' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S418>/Sign3' */

        /* Signum: '<S418>/Sign4' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S418>/Sign4' */

        /* Update for DiscreteIntegrator: '<S412>/Integrator' incorporates:
         *  Constant: '<S418>/const'
         *  Gain: '<S418>/Gain3'
         *  Product: '<S418>/Multiply5'
         *  Product: '<S418>/Multiply6'
         *  Sum: '<S418>/Subtract4'
         *  Sum: '<S418>/Subtract5'
         *  Sum: '<S418>/Subtract6'
         */
        FMS_DW.Integrator_DSTATE_b += ((rtb_Switch2_m - rtb_Gain_hc) *
          FMS_ConstB.Gain4_n * ((rtb_Add3_f - rtb_Subtract3_bq) * 0.5F) -
          rtb_Sum_k_tmp * 1.04719758F) * 0.004F;
        if (FMS_DW.Integrator_DSTATE_b >= FMS_PARAM.MC_YAWRATE_LIM) {
          FMS_DW.Integrator_DSTATE_b = FMS_PARAM.MC_YAWRATE_LIM;
        } else {
          if (FMS_DW.Integrator_DSTATE_b <= -FMS_PARAM.MC_YAWRATE_LIM) {
            FMS_DW.Integrator_DSTATE_b = -FMS_PARAM.MC_YAWRATE_LIM;
          }
        }

        /* End of Update for DiscreteIntegrator: '<S412>/Integrator' */
        /* End of Outputs for SubSystem: '<S39>/Return' */
        break;

       case 3:
        if (FMS_DW.SwitchCase_ActiveSubsystem_at != rtPrevAction) {
          /* SystemReset for IfAction SubSystem: '<S39>/Hold' incorporates:
           *  ActionPort: '<S354>/Action Port'
           */
          /* SystemReset for SwitchCase: '<S39>/Switch Case' incorporates:
           *  Chart: '<S363>/Motion Status'
           *  Chart: '<S373>/Motion State'
           *  Chart: '<S385>/Motion State'
           */
          FMS_MotionStatus_Reset(&FMS_DW.sf_MotionStatus_j);
          FMS_DW.temporalCounter_i1_a = 0U;
          FMS_DW.is_active_c15_FMS = 0U;
          FMS_DW.is_c15_FMS = FMS_IN_NO_ACTIVE_CHILD_h;
          FMS_MotionState_Reset(&FMS_DW.sf_MotionState_g);

          /* End of SystemReset for SubSystem: '<S39>/Hold' */
        }

        /* Outputs for IfAction SubSystem: '<S39>/Hold' incorporates:
         *  ActionPort: '<S354>/Action Port'
         */
        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S363>/Motion Status' incorporates:
         *  Abs: '<S363>/Abs'
         *  Constant: '<S363>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        FMS_MotionStatus(0.0F, fabsf(FMS_U.INS_Out.vd), &rtb_state_c,
                         &FMS_DW.sf_MotionStatus_j);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Chart: '<S373>/Motion State' incorporates:
         *  Abs: '<S373>/Abs'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if (FMS_DW.temporalCounter_i1_a < 255U) {
          FMS_DW.temporalCounter_i1_a++;
        }

        if (FMS_DW.is_active_c15_FMS == 0U) {
          FMS_DW.is_active_c15_FMS = 1U;
          FMS_DW.is_c15_FMS = FMS_IN_Move_n;
          rtb_state_ki = MotionState_Move;
        } else {
          switch (FMS_DW.is_c15_FMS) {
           case FMS_IN_Brake_o:
            rtb_state_ki = MotionState_Brake;

            /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
            if ((fabsf(FMS_U.INS_Out.r) <= 0.1) || (FMS_DW.temporalCounter_i1_a >=
                 250U)) {
              FMS_DW.is_c15_FMS = FMS_IN_Hold_d;
              rtb_state_ki = MotionState_Hold;
            }

            /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
            break;

           case FMS_IN_Hold_d:
            rtb_state_ki = MotionState_Hold;
            break;

           default:
            FMS_DW.is_c15_FMS = FMS_IN_Brake_o;
            FMS_DW.temporalCounter_i1_a = 0U;
            rtb_state_ki = MotionState_Brake;
            break;
          }
        }

        /* End of Chart: '<S373>/Motion State' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S385>/Motion State' incorporates:
         *  Constant: '<S385>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S385>/Square'
         *  Math: '<S385>/Square1'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sqrt: '<S385>/Sqrt'
         *  Sum: '<S385>/Add'
         */
        FMS_MotionState(0.0F, sqrtf(FMS_U.INS_Out.vn * FMS_U.INS_Out.vn +
          FMS_U.INS_Out.ve * FMS_U.INS_Out.ve), &rtb_state_l,
                        &FMS_DW.sf_MotionState_g);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S384>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_p;
        FMS_DW.SwitchCase_ActiveSubsystem_p = -1;
        switch (rtb_state_l) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_p = 0;
          break;

         case MotionState_Brake:
          FMS_DW.SwitchCase_ActiveSubsystem_p = 1;
          break;

         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_p = 2;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_p) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_p != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S384>/Hold Control' incorporates:
             *  ActionPort: '<S387>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S384>/Switch Case' */
            FMS_HoldControl_k_Reset(&FMS_DW.HoldControl_f);

            /* End of SystemReset for SubSystem: '<S384>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S384>/Hold Control' incorporates:
           *  ActionPort: '<S387>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl_m(FMS_U.INS_Out.x_R, FMS_U.INS_Out.y_R,
                            FMS_U.INS_Out.psi, FMS_B.Merge_o,
                            &FMS_ConstB.HoldControl_f, &FMS_DW.HoldControl_f);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S384>/Hold Control' */
          break;

         case 1:
          /* Outputs for IfAction SubSystem: '<S384>/Brake Control' incorporates:
           *  ActionPort: '<S386>/Action Port'
           */
          FMS_BrakeControl_h(FMS_B.Merge_o);

          /* End of Outputs for SubSystem: '<S384>/Brake Control' */
          break;

         case 2:
          if (FMS_DW.SwitchCase_ActiveSubsystem_p != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S384>/Move Control' incorporates:
             *  ActionPort: '<S388>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S384>/Switch Case' */
            FMS_MoveControl_i_Reset(&FMS_DW.MoveControl_i);

            /* End of SystemReset for SubSystem: '<S384>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S384>/Move Control' incorporates:
           *  ActionPort: '<S388>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl_j(FMS_U.Pilot_Cmd.stick_pitch,
                            FMS_U.Pilot_Cmd.stick_roll, FMS_B.Merge_o,
                            &FMS_ConstB.MoveControl_i, &FMS_DW.MoveControl_i);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S384>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S384>/Switch Case' */

        /* SwitchCase: '<S362>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_pp;
        FMS_DW.SwitchCase_ActiveSubsystem_pp = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_pp = 0;
          break;

         case MotionState_Brake:
          FMS_DW.SwitchCase_ActiveSubsystem_pp = 1;
          break;

         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_pp = 2;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_pp) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_pp != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S362>/Hold Control' incorporates:
             *  ActionPort: '<S365>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S362>/Switch Case' */
            FMS_HoldControl_Reset(&FMS_DW.HoldControl_n);

            /* End of SystemReset for SubSystem: '<S362>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S362>/Hold Control' incorporates:
           *  ActionPort: '<S365>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl(FMS_U.INS_Out.h_R, &FMS_B.Merge_ey,
                          &FMS_DW.HoldControl_n);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S362>/Hold Control' */
          break;

         case 1:
          /* Outputs for IfAction SubSystem: '<S362>/Brake Control' incorporates:
           *  ActionPort: '<S364>/Action Port'
           */
          FMS_BrakeControl(&FMS_B.Merge_ey);

          /* End of Outputs for SubSystem: '<S362>/Brake Control' */
          break;

         case 2:
          if (FMS_DW.SwitchCase_ActiveSubsystem_pp != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S362>/Move Control' incorporates:
             *  ActionPort: '<S366>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S362>/Switch Case' */
            FMS_MoveControl_Reset(&FMS_DW.MoveControl_n);

            /* End of SystemReset for SubSystem: '<S362>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S362>/Move Control' incorporates:
           *  ActionPort: '<S366>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl(FMS_U.Pilot_Cmd.stick_throttle, &FMS_B.Merge_ey,
                          &FMS_ConstB.MoveControl_n, &FMS_DW.MoveControl_n);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S362>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S362>/Switch Case' */

        /* SwitchCase: '<S372>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_bn;
        FMS_DW.SwitchCase_ActiveSubsystem_bn = -1;
        switch (rtb_state_ki) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_bn = 0;
          break;

         case MotionState_Brake:
          FMS_DW.SwitchCase_ActiveSubsystem_bn = 1;
          break;

         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_bn = 2;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_bn) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_bn != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S372>/Hold Control' incorporates:
             *  ActionPort: '<S375>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S372>/Switch Case' */
            FMS_HoldControl_kp_Reset(&FMS_DW.HoldControl_k);

            /* End of SystemReset for SubSystem: '<S372>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S372>/Hold Control' incorporates:
           *  ActionPort: '<S375>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl_k(FMS_U.INS_Out.psi, &FMS_B.Merge_n1,
                            &FMS_DW.HoldControl_k);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S372>/Hold Control' */
          break;

         case 1:
          /* Outputs for IfAction SubSystem: '<S372>/Brake Control' incorporates:
           *  ActionPort: '<S374>/Action Port'
           */
          FMS_BrakeControl(&FMS_B.Merge_n1);

          /* End of Outputs for SubSystem: '<S372>/Brake Control' */
          break;

         case 2:
          if (FMS_DW.SwitchCase_ActiveSubsystem_bn != rtPrevAction) {
            /* InitializeConditions for IfAction SubSystem: '<S372>/Move Control' incorporates:
             *  ActionPort: '<S376>/Action Port'
             */
            /* InitializeConditions for SwitchCase: '<S372>/Switch Case' incorporates:
             *  DiscreteIntegrator: '<S381>/Integrator'
             *  DiscreteIntegrator: '<S381>/Integrator1'
             */
            FMS_DW.Integrator1_DSTATE_k = 0.0F;
            FMS_DW.Integrator_DSTATE_h = 0.0F;

            /* End of InitializeConditions for SubSystem: '<S372>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S372>/Move Control' incorporates:
           *  ActionPort: '<S376>/Action Port'
           */
          /* Product: '<S382>/Multiply1' incorporates:
           *  Constant: '<S382>/const1'
           *  DiscreteIntegrator: '<S381>/Integrator'
           */
          rtb_Add3_f = FMS_DW.Integrator_DSTATE_h * 0.02F;

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* DeadZone: '<S380>/Dead Zone' incorporates:
           *  Inport: '<Root>/Pilot_Cmd'
           *  SignalConversion: '<S31>/Signal Copy2'
           */
          if (FMS_U.Pilot_Cmd.stick_yaw > FMS_PARAM.MC_YAW_DZ) {
            rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_yaw - FMS_PARAM.MC_YAW_DZ;
          } else if (FMS_U.Pilot_Cmd.stick_yaw >= -FMS_PARAM.MC_YAW_DZ) {
            rtb_Saturation_n = 0.0F;
          } else {
            rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_yaw - (-FMS_PARAM.MC_YAW_DZ);
          }

          /* End of DeadZone: '<S380>/Dead Zone' */
          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* Sum: '<S382>/Add' incorporates:
           *  DiscreteIntegrator: '<S381>/Integrator1'
           *  Gain: '<S376>/Gain1'
           *  Gain: '<S380>/Gain'
           *  Sum: '<S381>/Subtract'
           */
          rtb_Subtract3_bq = (FMS_DW.Integrator1_DSTATE_k - 1.0F / (1.0F -
            FMS_PARAM.MC_YAW_DZ) * rtb_Saturation_n * FMS_PARAM.MC_YAWRATE_LIM)
            + rtb_Add3_f;

          /* Signum: '<S382>/Sign' */
          if (rtb_Subtract3_bq < 0.0F) {
            rtb_Saturation_n = -1.0F;
          } else if (rtb_Subtract3_bq > 0.0F) {
            rtb_Saturation_n = 1.0F;
          } else {
            rtb_Saturation_n = rtb_Subtract3_bq;
          }

          /* End of Signum: '<S382>/Sign' */

          /* Sum: '<S382>/Add2' incorporates:
           *  Abs: '<S382>/Abs'
           *  Gain: '<S382>/Gain'
           *  Gain: '<S382>/Gain1'
           *  Product: '<S382>/Multiply2'
           *  Product: '<S382>/Multiply3'
           *  Sqrt: '<S382>/Sqrt'
           *  Sum: '<S382>/Add1'
           *  Sum: '<S382>/Subtract'
           */
          rtb_Saturation_n = (sqrtf((8.0F * fabsf(rtb_Subtract3_bq) +
            FMS_ConstB.d_j) * FMS_ConstB.d_j) - FMS_ConstB.d_j) * 0.5F *
            rtb_Saturation_n + rtb_Add3_f;

          /* Sum: '<S382>/Add4' */
          rtb_Add4_d = (rtb_Subtract3_bq - rtb_Saturation_n) + rtb_Add3_f;

          /* Sum: '<S382>/Add3' */
          rtb_Add3_f = rtb_Subtract3_bq + FMS_ConstB.d_j;

          /* Sum: '<S382>/Subtract1' */
          rtb_Subtract3_bq -= FMS_ConstB.d_j;

          /* Signum: '<S382>/Sign1' */
          if (rtb_Add3_f < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else {
            if (rtb_Add3_f > 0.0F) {
              rtb_Add3_f = 1.0F;
            }
          }

          /* End of Signum: '<S382>/Sign1' */

          /* Signum: '<S382>/Sign2' */
          if (rtb_Subtract3_bq < 0.0F) {
            rtb_Subtract3_bq = -1.0F;
          } else {
            if (rtb_Subtract3_bq > 0.0F) {
              rtb_Subtract3_bq = 1.0F;
            }
          }

          /* End of Signum: '<S382>/Sign2' */

          /* Sum: '<S382>/Add5' incorporates:
           *  Gain: '<S382>/Gain2'
           *  Product: '<S382>/Multiply4'
           *  Sum: '<S382>/Subtract2'
           */
          rtb_Saturation_n += (rtb_Add3_f - rtb_Subtract3_bq) * 0.5F *
            rtb_Add4_d;

          /* SignalConversion: '<S376>/OutportBufferForpsi_rate_cmd_radPs' incorporates:
           *  DiscreteIntegrator: '<S381>/Integrator1'
           */
          FMS_B.Merge_n1 = FMS_DW.Integrator1_DSTATE_k;

          /* Update for DiscreteIntegrator: '<S381>/Integrator1' incorporates:
           *  DiscreteIntegrator: '<S381>/Integrator'
           */
          FMS_DW.Integrator1_DSTATE_k += 0.004F * FMS_DW.Integrator_DSTATE_h;

          /* Sum: '<S382>/Subtract3' */
          rtb_Add3_f = rtb_Saturation_n - FMS_ConstB.d_j;

          /* Sum: '<S382>/Add6' */
          rtb_Subtract3_bq = rtb_Saturation_n + FMS_ConstB.d_j;

          /* Signum: '<S382>/Sign5' incorporates:
           *  Signum: '<S382>/Sign6'
           */
          if (rtb_Saturation_n < 0.0F) {
            rtb_Sum_k_tmp = -1.0F;

            /* Signum: '<S382>/Sign6' */
            rtb_MathFunction_p_idx_0 = -1.0F;
          } else if (rtb_Saturation_n > 0.0F) {
            rtb_Sum_k_tmp = 1.0F;

            /* Signum: '<S382>/Sign6' */
            rtb_MathFunction_p_idx_0 = 1.0F;
          } else {
            rtb_Sum_k_tmp = rtb_Saturation_n;

            /* Signum: '<S382>/Sign6' */
            rtb_MathFunction_p_idx_0 = rtb_Saturation_n;
          }

          /* End of Signum: '<S382>/Sign5' */

          /* Signum: '<S382>/Sign3' */
          if (rtb_Subtract3_bq < 0.0F) {
            rtb_Subtract3_bq = -1.0F;
          } else {
            if (rtb_Subtract3_bq > 0.0F) {
              rtb_Subtract3_bq = 1.0F;
            }
          }

          /* End of Signum: '<S382>/Sign3' */

          /* Signum: '<S382>/Sign4' */
          if (rtb_Add3_f < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else {
            if (rtb_Add3_f > 0.0F) {
              rtb_Add3_f = 1.0F;
            }
          }

          /* End of Signum: '<S382>/Sign4' */

          /* Update for DiscreteIntegrator: '<S381>/Integrator' incorporates:
           *  Constant: '<S382>/const'
           *  Gain: '<S382>/Gain3'
           *  Product: '<S382>/Divide'
           *  Product: '<S382>/Multiply5'
           *  Product: '<S382>/Multiply6'
           *  Sum: '<S382>/Subtract4'
           *  Sum: '<S382>/Subtract5'
           *  Sum: '<S382>/Subtract6'
           */
          FMS_DW.Integrator_DSTATE_h += ((rtb_Saturation_n / FMS_ConstB.d_j -
            rtb_Sum_k_tmp) * FMS_ConstB.Gain4_c * ((rtb_Subtract3_bq -
            rtb_Add3_f) * 0.5F) - rtb_MathFunction_p_idx_0 * 15.707963F) *
            0.004F;

          /* End of Outputs for SubSystem: '<S372>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S372>/Switch Case' */

        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S354>/Bus Assignment'
         *  Constant: '<S354>/Constant'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S354>/Bus Assignment' incorporates:
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_g;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_i;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion2_j;

        /* Saturate: '<S372>/Saturation' */
        if (FMS_B.Merge_n1 > FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = FMS_PARAM.MC_YAWRATE_LIM;
        } else if (FMS_B.Merge_n1 < -FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = -FMS_PARAM.MC_YAWRATE_LIM;
        } else {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = FMS_B.Merge_n1;
        }

        /* End of Saturate: '<S372>/Saturation' */

        /* Saturate: '<S384>/Saturation1' */
        if (FMS_B.Merge_o[0] > FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = FMS_PARAM.MC_VEL_XY_LIM;
        } else if (FMS_B.Merge_o[0] < -FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = -FMS_PARAM.MC_VEL_XY_LIM;
        } else {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = FMS_B.Merge_o[0];
        }

        if (FMS_B.Merge_o[1] > FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = FMS_PARAM.MC_VEL_XY_LIM;
        } else if (FMS_B.Merge_o[1] < -FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = -FMS_PARAM.MC_VEL_XY_LIM;
        } else {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = FMS_B.Merge_o[1];
        }

        /* End of Saturate: '<S384>/Saturation1' */

        /* Saturate: '<S362>/Saturation1' */
        if (FMS_B.Merge_ey > FMS_PARAM.MC_VEL_Z_LIM) {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.w_cmd = FMS_PARAM.MC_VEL_Z_LIM;
        } else if (FMS_B.Merge_ey < -FMS_PARAM.MC_VEL_Z_LIM) {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.w_cmd = -FMS_PARAM.MC_VEL_Z_LIM;
        } else {
          /* BusAssignment: '<S354>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.w_cmd = FMS_B.Merge_ey;
        }

        /* End of Saturate: '<S362>/Saturation1' */
        /* End of Outputs for SubSystem: '<S39>/Hold' */
        break;

       case 4:
        /* Outputs for IfAction SubSystem: '<S39>/Unknown' incorporates:
         *  ActionPort: '<S358>/Action Port'
         */
        /* Outport: '<Root>/FMS_Out' */
        FMS_Unknown(&FMS_Y.FMS_Out, &FMS_ConstB.Unknown_g);

        /* End of Outputs for SubSystem: '<S39>/Unknown' */
        break;
      }

      /* End of SwitchCase: '<S39>/Switch Case' */
      /* End of Outputs for SubSystem: '<S32>/SubMode' */
      break;

     case 1:
      /* Outputs for IfAction SubSystem: '<S32>/Auto' incorporates:
       *  ActionPort: '<S37>/Action Port'
       */
      /* SwitchCase: '<S37>/Switch Case' incorporates:
       *  Math: '<S225>/Math Function'
       *  Product: '<S227>/Divide'
       *  Sum: '<S177>/Subtract'
       *  Sum: '<S247>/Sum1'
       */
      rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_i;

      /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
      switch (FMS_B.state) {
       case VehicleState_Offboard:
        FMS_DW.SwitchCase_ActiveSubsystem_i = 0;
        break;

       case VehicleState_Mission:
        FMS_DW.SwitchCase_ActiveSubsystem_i = 1;
        break;

       default:
        FMS_DW.SwitchCase_ActiveSubsystem_i = 2;
        break;
      }

      /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
      if ((rtPrevAction != FMS_DW.SwitchCase_ActiveSubsystem_i) && (rtPrevAction
           == 1)) {
        /* Disable for Resettable SubSystem: '<S152>/Mission_SubSystem' */
        /* Disable for SwitchCase: '<S203>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_ai = -1;

        /* Disable for SwitchCase: '<S193>/Switch Case' */
        FMS_DW.SwitchCase_ActiveSubsystem_e = -1;

        /* End of Disable for SubSystem: '<S152>/Mission_SubSystem' */
      }

      switch (FMS_DW.SwitchCase_ActiveSubsystem_i) {
       case 0:
        /* Outputs for IfAction SubSystem: '<S37>/Offboard' incorporates:
         *  ActionPort: '<S153>/Action Port'
         */
        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Gain: '<S331>/rad2deg' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Multiply_l5_idx_0 = 57.295779513082323 * FMS_U.INS_Out.lat_0;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Gain: '<S334>/deg2rad' */
        rtb_Switch1_p = 0.017453292519943295 * rtb_Multiply_l5_idx_0;

        /* Trigonometry: '<S335>/Sin' */
        rtb_Gain = sin(rtb_Switch1_p);

        /* Math: '<S335>/Square1' */
        rtb_Gain *= rtb_Gain;

        /* Product: '<S335>/Multiply1' incorporates:
         *  Product: '<S335>/Multiply'
         */
        rtb_Sum3 = FMS_ConstB.ff * rtb_Gain;

        /* Product: '<S335>/Divide' incorporates:
         *  Constant: '<S335>/Constant'
         *  Constant: '<S335>/R'
         *  Sqrt: '<S335>/Sqrt'
         *  Sum: '<S335>/Sum1'
         */
        rtb_Gain = 6.378137E+6 / sqrt(1.0 - rtb_Sum3);

        /* Product: '<S335>/Product3' incorporates:
         *  Constant: '<S335>/Constant1'
         *  Product: '<S335>/Multiply1'
         *  Sum: '<S335>/Sum2'
         */
        rtb_Sum3 = 1.0 / (1.0 - rtb_Sum3) * FMS_ConstB.Sum4 * rtb_Gain;

        /* Product: '<S335>/Multiply2' incorporates:
         *  Trigonometry: '<S335>/Cos'
         */
        rtb_Gain *= cos(rtb_Switch1_p);

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S334>/Sum' incorporates:
         *  Gain: '<S331>/Gain'
         *  Inport: '<Root>/Auto_Cmd'
         *  SignalConversion: '<S31>/Signal Copy'
         */
        rtb_Multiply_l5_idx_0 = 1.0000000000287557E-7 * (real_T)
          FMS_U.Auto_Cmd.lat_cmd - rtb_Multiply_l5_idx_0;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Abs: '<S339>/Abs' incorporates:
         *  Abs: '<S342>/Abs1'
         *  Switch: '<S339>/Switch1'
         */
        rtb_Switch1_p = fabs(rtb_Multiply_l5_idx_0);

        /* Switch: '<S339>/Switch1' incorporates:
         *  Abs: '<S339>/Abs'
         *  Bias: '<S339>/Bias2'
         *  Bias: '<S339>/Bias3'
         *  Constant: '<S336>/Constant'
         *  Constant: '<S336>/Constant1'
         *  Constant: '<S341>/Constant'
         *  Gain: '<S339>/Gain1'
         *  Product: '<S339>/Multiply'
         *  RelationalOperator: '<S341>/Compare'
         *  Switch: '<S336>/Switch'
         */
        if (rtb_Switch1_p > 90.0) {
          /* Switch: '<S342>/Switch1' incorporates:
           *  Bias: '<S342>/Bias2'
           *  Bias: '<S342>/Bias3'
           *  Constant: '<S342>/Constant'
           *  Constant: '<S343>/Constant'
           *  Math: '<S342>/Math Function'
           *  RelationalOperator: '<S343>/Compare'
           */
          if (rtb_Switch1_p > 180.0) {
            rtb_Multiply_l5_idx_0 = rt_modd(rtb_Multiply_l5_idx_0 + 180.0, 360.0)
              + -180.0;
          }

          /* End of Switch: '<S342>/Switch1' */

          /* Signum: '<S339>/Sign' */
          if (rtb_Multiply_l5_idx_0 < 0.0) {
            rtb_Multiply_l5_idx_0 = -1.0;
          } else {
            if (rtb_Multiply_l5_idx_0 > 0.0) {
              rtb_Multiply_l5_idx_0 = 1.0;
            }
          }

          /* End of Signum: '<S339>/Sign' */
          rtb_Multiply_l5_idx_0 *= -(rtb_Switch1_p + -90.0) + 90.0;
          rtb_Compare_bv_0 = 180;
        } else {
          rtb_Compare_bv_0 = 0;
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S336>/Sum' incorporates:
         *  Gain: '<S331>/Gain1'
         *  Gain: '<S331>/rad2deg'
         *  Inport: '<Root>/Auto_Cmd'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sum: '<S334>/Sum'
         */
        rtb_Switch1_p = (1.0000000000287557E-7 * (real_T)FMS_U.Auto_Cmd.lon_cmd
                         - 57.295779513082323 * FMS_U.INS_Out.lon_0) + (real_T)
          rtb_Compare_bv_0;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Product: '<S334>/Multiply' incorporates:
         *  Gain: '<S334>/deg2rad1'
         */
        rtb_Multiply_l5_idx_0 = 0.017453292519943295 * rtb_Multiply_l5_idx_0 *
          rtb_Sum3;

        /* Switch: '<S338>/Switch1' incorporates:
         *  Abs: '<S338>/Abs1'
         *  Bias: '<S338>/Bias2'
         *  Bias: '<S338>/Bias3'
         *  Constant: '<S338>/Constant'
         *  Constant: '<S340>/Constant'
         *  Math: '<S338>/Math Function'
         *  RelationalOperator: '<S340>/Compare'
         */
        if (fabs(rtb_Switch1_p) > 180.0) {
          rtb_Switch1_p = rt_modd(rtb_Switch1_p + 180.0, 360.0) + -180.0;
        }

        /* End of Switch: '<S338>/Switch1' */

        /* Product: '<S334>/Multiply' incorporates:
         *  Gain: '<S334>/deg2rad1'
         */
        rtb_Gain *= 0.017453292519943295 * rtb_Switch1_p;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* MultiPortSwitch: '<S309>/Index Vector' incorporates:
         *  Constant: '<S318>/Constant'
         *  Constant: '<S319>/Constant'
         *  Constant: '<S333>/Constant'
         *  DataTypeConversion: '<S331>/Data Type Conversion'
         *  DataTypeConversion: '<S331>/Data Type Conversion1'
         *  Gain: '<S331>/Gain2'
         *  Gain: '<S334>/Gain'
         *  Inport: '<Root>/Auto_Cmd'
         *  Inport: '<Root>/INS_Out'
         *  Logic: '<S312>/Logical Operator'
         *  Product: '<S311>/Multiply'
         *  Product: '<S313>/Multiply1'
         *  Product: '<S314>/Multiply3'
         *  Product: '<S315>/Multiply1'
         *  Product: '<S337>/Multiply1'
         *  Product: '<S337>/Multiply2'
         *  Product: '<S337>/Multiply3'
         *  Product: '<S337>/Multiply4'
         *  RelationalOperator: '<S318>/Compare'
         *  RelationalOperator: '<S319>/Compare'
         *  RelationalOperator: '<S333>/Compare'
         *  S-Function (sfix_bitop): '<S312>/alt_cmd valid'
         *  S-Function (sfix_bitop): '<S312>/lat_cmd valid'
         *  S-Function (sfix_bitop): '<S312>/lon_cmd valid'
         *  S-Function (sfix_bitop): '<S312>/x_cmd valid'
         *  S-Function (sfix_bitop): '<S312>/y_cmd valid'
         *  S-Function (sfix_bitop): '<S312>/z_cmd valid'
         *  S-Function (sfix_bitop): '<S330>/alt_cmd valid'
         *  S-Function (sfix_bitop): '<S330>/lat_cmd valid'
         *  S-Function (sfix_bitop): '<S330>/lon_cmd valid'
         *  SignalConversion: '<S31>/Signal Copy'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sum: '<S334>/Sum1'
         *  Sum: '<S337>/Sum2'
         *  Sum: '<S337>/Sum3'
         *  Switch: '<S316>/Switch'
         */
        switch (FMS_U.Auto_Cmd.frame) {
         case 0:
          /* SignalConversion: '<S321>/ConcatBufferAtVector Concatenate2In3' incorporates:
           *  Constant: '<S321>/Constant4'
           */
          rtb_Transpose[5] = 0.0F;

          /* Trigonometry: '<S321>/Trigonometric Function3' incorporates:
           *  Gain: '<S320>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Transpose[4] = arm_cos_f32(-FMS_U.INS_Out.psi);

          /* Gain: '<S321>/Gain' incorporates:
           *  Gain: '<S320>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Trigonometry: '<S321>/Trigonometric Function2'
           */
          rtb_Transpose[3] = -arm_sin_f32(-FMS_U.INS_Out.psi);

          /* SignalConversion: '<S321>/ConcatBufferAtVector Concatenate1In3' incorporates:
           *  Constant: '<S321>/Constant3'
           */
          rtb_Transpose[2] = 0.0F;

          /* Trigonometry: '<S321>/Trigonometric Function' incorporates:
           *  Gain: '<S320>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Transpose[1] = arm_sin_f32(-FMS_U.INS_Out.psi);

          /* Trigonometry: '<S321>/Trigonometric Function1' incorporates:
           *  Gain: '<S320>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Transpose[0] = arm_cos_f32(-FMS_U.INS_Out.psi);

          /* SignalConversion: '<S321>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_i[0];

          /* Switch: '<S316>/Switch' incorporates:
           *  Constant: '<S333>/Constant'
           *  DataTypeConversion: '<S331>/Data Type Conversion1'
           *  Product: '<S337>/Multiply1'
           *  Product: '<S337>/Multiply2'
           *  RelationalOperator: '<S333>/Compare'
           *  S-Function (sfix_bitop): '<S330>/lat_cmd valid'
           *  Sum: '<S337>/Sum2'
           */
          if ((FMS_U.Auto_Cmd.cmd_mask & 1024U) > 0U) {
            rtb_Saturation_n = (real32_T)(rtb_Multiply_l5_idx_0 *
              FMS_ConstB.SinCos_o2 + rtb_Gain * FMS_ConstB.SinCos_o1);
          } else {
            rtb_Saturation_n = FMS_U.Auto_Cmd.x_cmd;
          }

          /* Product: '<S313>/Multiply' incorporates:
           *  Constant: '<S318>/Constant'
           *  Constant: '<S319>/Constant'
           *  Inport: '<Root>/INS_Out'
           *  Logic: '<S312>/Logical Operator'
           *  RelationalOperator: '<S318>/Compare'
           *  RelationalOperator: '<S319>/Compare'
           *  S-Function (sfix_bitop): '<S312>/lat_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/x_cmd valid'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S313>/Sum1'
           */
          rtb_Switch2_m = ((FMS_U.Auto_Cmd.cmd_mask & 128U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 1024U) > 0U) ? rtb_Saturation_n -
            FMS_U.INS_Out.x_R : 0.0F;

          /* SignalConversion: '<S321>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_i[1];

          /* Switch: '<S316>/Switch' incorporates:
           *  Constant: '<S333>/Constant'
           *  DataTypeConversion: '<S331>/Data Type Conversion1'
           *  Product: '<S337>/Multiply3'
           *  Product: '<S337>/Multiply4'
           *  RelationalOperator: '<S333>/Compare'
           *  S-Function (sfix_bitop): '<S330>/lon_cmd valid'
           *  Sum: '<S337>/Sum3'
           */
          if ((FMS_U.Auto_Cmd.cmd_mask & 2048U) > 0U) {
            rtb_Saturation_n = (real32_T)(rtb_Gain * FMS_ConstB.SinCos_o2 -
              rtb_Multiply_l5_idx_0 * FMS_ConstB.SinCos_o1);
          } else {
            rtb_Saturation_n = FMS_U.Auto_Cmd.y_cmd;
          }

          /* Product: '<S313>/Multiply' incorporates:
           *  Constant: '<S318>/Constant'
           *  Constant: '<S319>/Constant'
           *  Inport: '<Root>/INS_Out'
           *  Logic: '<S312>/Logical Operator'
           *  RelationalOperator: '<S318>/Compare'
           *  RelationalOperator: '<S319>/Compare'
           *  S-Function (sfix_bitop): '<S312>/lon_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/y_cmd valid'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S313>/Sum1'
           */
          rtb_Gain_hc = ((FMS_U.Auto_Cmd.cmd_mask & 256U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 2048U) > 0U) ? rtb_Saturation_n -
            FMS_U.INS_Out.y_R : 0.0F;

          /* SignalConversion: '<S321>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_i[2];

          /* Switch: '<S316>/Switch' incorporates:
           *  Constant: '<S333>/Constant'
           *  DataTypeConversion: '<S331>/Data Type Conversion'
           *  DataTypeConversion: '<S331>/Data Type Conversion1'
           *  Gain: '<S331>/Gain2'
           *  Gain: '<S334>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  RelationalOperator: '<S333>/Compare'
           *  S-Function (sfix_bitop): '<S330>/alt_cmd valid'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S334>/Sum1'
           */
          if ((FMS_U.Auto_Cmd.cmd_mask & 4096U) > 0U) {
            rtb_Saturation_n = (real32_T)-(FMS_U.Auto_Cmd.alt_cmd +
              -FMS_U.INS_Out.alt_0);
          } else {
            rtb_Saturation_n = FMS_U.Auto_Cmd.z_cmd;
          }

          /* Product: '<S313>/Multiply' incorporates:
           *  Constant: '<S318>/Constant'
           *  Constant: '<S319>/Constant'
           *  Gain: '<S317>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  Logic: '<S312>/Logical Operator'
           *  RelationalOperator: '<S318>/Compare'
           *  RelationalOperator: '<S319>/Compare'
           *  S-Function (sfix_bitop): '<S312>/alt_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/z_cmd valid'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S313>/Sum1'
           */
          rtb_Integrator1_a = ((FMS_U.Auto_Cmd.cmd_mask & 512U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 4096U) > 0U) ? rtb_Saturation_n -
            (-FMS_U.INS_Out.h_R) : 0.0F;
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_MatrixConcatenate3[rtb_Compare_bv_0] =
              rtb_Transpose[rtb_Compare_bv_0 + 6] * rtb_Integrator1_a +
              (rtb_Transpose[rtb_Compare_bv_0 + 3] * rtb_Gain_hc +
               rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m);
          }
          break;

         case 1:
          /* SignalConversion: '<S329>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_iy[0];
          rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_iy[1];
          rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_iy[2];

          /* SignalConversion: '<S329>/ConcatBufferAtVector Concatenate2In3' incorporates:
           *  Constant: '<S329>/Constant4'
           */
          rtb_Transpose[5] = 0.0F;

          /* Trigonometry: '<S329>/Trigonometric Function3' incorporates:
           *  Gain: '<S328>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Transpose[4] = arm_cos_f32(-FMS_U.INS_Out.psi);

          /* Gain: '<S329>/Gain' incorporates:
           *  Gain: '<S328>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Trigonometry: '<S329>/Trigonometric Function2'
           */
          rtb_Transpose[3] = -arm_sin_f32(-FMS_U.INS_Out.psi);

          /* SignalConversion: '<S329>/ConcatBufferAtVector Concatenate1In3' incorporates:
           *  Constant: '<S329>/Constant3'
           */
          rtb_Transpose[2] = 0.0F;

          /* Trigonometry: '<S329>/Trigonometric Function' incorporates:
           *  Gain: '<S328>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Transpose[1] = arm_sin_f32(-FMS_U.INS_Out.psi);

          /* Trigonometry: '<S329>/Trigonometric Function1' incorporates:
           *  Gain: '<S328>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Transpose[0] = arm_cos_f32(-FMS_U.INS_Out.psi);

          /* Switch: '<S316>/Switch' incorporates:
           *  Constant: '<S333>/Constant'
           *  DataTypeConversion: '<S331>/Data Type Conversion1'
           *  Product: '<S337>/Multiply1'
           *  Product: '<S337>/Multiply2'
           *  RelationalOperator: '<S333>/Compare'
           *  S-Function (sfix_bitop): '<S330>/lat_cmd valid'
           *  Sum: '<S337>/Sum2'
           */
          if ((FMS_U.Auto_Cmd.cmd_mask & 1024U) > 0U) {
            rtb_Saturation_n = (real32_T)(rtb_Multiply_l5_idx_0 *
              FMS_ConstB.SinCos_o2 + rtb_Gain * FMS_ConstB.SinCos_o1);
          } else {
            rtb_Saturation_n = FMS_U.Auto_Cmd.x_cmd;
          }

          /* Product: '<S315>/Multiply' incorporates:
           *  Constant: '<S318>/Constant'
           *  Constant: '<S319>/Constant'
           *  DataStoreRead: '<S315>/Data Store Read'
           *  Inport: '<Root>/INS_Out'
           *  Logic: '<S312>/Logical Operator'
           *  RelationalOperator: '<S318>/Compare'
           *  RelationalOperator: '<S319>/Compare'
           *  S-Function (sfix_bitop): '<S312>/lat_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/x_cmd valid'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S315>/Sum1'
           */
          rtb_Switch2_m = ((FMS_U.Auto_Cmd.cmd_mask & 128U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 1024U) > 0U) ? (rtb_Saturation_n -
            FMS_U.INS_Out.x_R) + FMS_DW.home[0] : 0.0F;

          /* Switch: '<S316>/Switch' incorporates:
           *  Constant: '<S333>/Constant'
           *  DataTypeConversion: '<S331>/Data Type Conversion1'
           *  Product: '<S337>/Multiply3'
           *  Product: '<S337>/Multiply4'
           *  RelationalOperator: '<S333>/Compare'
           *  S-Function (sfix_bitop): '<S330>/lon_cmd valid'
           *  Sum: '<S337>/Sum3'
           */
          if ((FMS_U.Auto_Cmd.cmd_mask & 2048U) > 0U) {
            rtb_Saturation_n = (real32_T)(rtb_Gain * FMS_ConstB.SinCos_o2 -
              rtb_Multiply_l5_idx_0 * FMS_ConstB.SinCos_o1);
          } else {
            rtb_Saturation_n = FMS_U.Auto_Cmd.y_cmd;
          }

          /* Product: '<S315>/Multiply' incorporates:
           *  Constant: '<S318>/Constant'
           *  Constant: '<S319>/Constant'
           *  DataStoreRead: '<S315>/Data Store Read'
           *  Inport: '<Root>/INS_Out'
           *  Logic: '<S312>/Logical Operator'
           *  RelationalOperator: '<S318>/Compare'
           *  RelationalOperator: '<S319>/Compare'
           *  S-Function (sfix_bitop): '<S312>/lon_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/y_cmd valid'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S315>/Sum1'
           */
          rtb_Gain_hc = ((FMS_U.Auto_Cmd.cmd_mask & 256U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 2048U) > 0U) ? (rtb_Saturation_n -
            FMS_U.INS_Out.y_R) + FMS_DW.home[1] : 0.0F;

          /* Switch: '<S316>/Switch' incorporates:
           *  Constant: '<S333>/Constant'
           *  DataTypeConversion: '<S331>/Data Type Conversion'
           *  DataTypeConversion: '<S331>/Data Type Conversion1'
           *  Gain: '<S331>/Gain2'
           *  Gain: '<S334>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  RelationalOperator: '<S333>/Compare'
           *  S-Function (sfix_bitop): '<S330>/alt_cmd valid'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S334>/Sum1'
           */
          if ((FMS_U.Auto_Cmd.cmd_mask & 4096U) > 0U) {
            rtb_Saturation_n = (real32_T)-(FMS_U.Auto_Cmd.alt_cmd +
              -FMS_U.INS_Out.alt_0);
          } else {
            rtb_Saturation_n = FMS_U.Auto_Cmd.z_cmd;
          }

          /* Product: '<S315>/Multiply' incorporates:
           *  Constant: '<S318>/Constant'
           *  Constant: '<S319>/Constant'
           *  DataStoreRead: '<S315>/Data Store Read'
           *  Gain: '<S317>/Gain'
           *  Gain: '<S327>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  Logic: '<S312>/Logical Operator'
           *  RelationalOperator: '<S318>/Compare'
           *  RelationalOperator: '<S319>/Compare'
           *  S-Function (sfix_bitop): '<S312>/alt_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/z_cmd valid'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S315>/Sum1'
           */
          rtb_Integrator1_a = ((FMS_U.Auto_Cmd.cmd_mask & 512U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 4096U) > 0U) ? (rtb_Saturation_n -
            (-FMS_U.INS_Out.h_R)) + -FMS_DW.home[2] : 0.0F;
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_MatrixConcatenate3[rtb_Compare_bv_0] =
              rtb_Transpose[rtb_Compare_bv_0 + 6] * rtb_Integrator1_a +
              (rtb_Transpose[rtb_Compare_bv_0 + 3] * rtb_Gain_hc +
               rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m);
          }
          break;

         case 2:
          /* SignalConversion: '<S326>/ConcatBufferAtVector Concatenate2In3' incorporates:
           *  Constant: '<S326>/Constant4'
           */
          rtb_Transpose[5] = 0.0F;

          /* Gain: '<S324>/Gain' incorporates:
           *  DataStoreRead: '<S314>/Data Store Read'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S314>/Subtract'
           */
          rtb_Add3_f = -(FMS_U.INS_Out.psi - FMS_DW.home[3]);

          /* Trigonometry: '<S326>/Trigonometric Function3' incorporates:
           *  Gain: '<S324>/Gain'
           *  Trigonometry: '<S326>/Trigonometric Function1'
           */
          rtb_Gain_hc = arm_cos_f32(rtb_Add3_f);
          rtb_Transpose[4] = rtb_Gain_hc;

          /* Trigonometry: '<S326>/Trigonometric Function2' incorporates:
           *  Gain: '<S324>/Gain'
           *  Trigonometry: '<S326>/Trigonometric Function'
           */
          rtb_Sum_k_tmp = arm_sin_f32(rtb_Add3_f);

          /* Gain: '<S326>/Gain' incorporates:
           *  Trigonometry: '<S326>/Trigonometric Function2'
           */
          rtb_Transpose[3] = -rtb_Sum_k_tmp;

          /* SignalConversion: '<S326>/ConcatBufferAtVector Concatenate1In3' incorporates:
           *  Constant: '<S326>/Constant3'
           */
          rtb_Transpose[2] = 0.0F;

          /* Trigonometry: '<S326>/Trigonometric Function' */
          rtb_Transpose[1] = rtb_Sum_k_tmp;

          /* Trigonometry: '<S326>/Trigonometric Function1' */
          rtb_Transpose[0] = rtb_Gain_hc;

          /* SignalConversion: '<S326>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_e[0];

          /* SignalConversion: '<S325>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_VectorConcatenate_e[6] = FMS_ConstB.VectorConcatenate3_n[0];

          /* SignalConversion: '<S326>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_e[1];

          /* SignalConversion: '<S325>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_VectorConcatenate_e[7] = FMS_ConstB.VectorConcatenate3_n[1];

          /* SignalConversion: '<S326>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_e[2];

          /* SignalConversion: '<S325>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_VectorConcatenate_e[8] = FMS_ConstB.VectorConcatenate3_n[2];

          /* SignalConversion: '<S325>/ConcatBufferAtVector Concatenate2In3' incorporates:
           *  Constant: '<S325>/Constant4'
           */
          rtb_VectorConcatenate_e[5] = 0.0F;

          /* Trigonometry: '<S325>/Trigonometric Function3' incorporates:
           *  DataStoreRead: '<S314>/Data Store Read'
           *  Gain: '<S323>/Gain'
           *  Trigonometry: '<S325>/Trigonometric Function1'
           */
          rtb_Add3_f = arm_cos_f32(-FMS_DW.home[3]);
          rtb_VectorConcatenate_e[4] = rtb_Add3_f;

          /* Trigonometry: '<S325>/Trigonometric Function2' incorporates:
           *  DataStoreRead: '<S314>/Data Store Read'
           *  Gain: '<S323>/Gain'
           *  Trigonometry: '<S325>/Trigonometric Function'
           */
          rtb_Saturation_n = arm_sin_f32(-FMS_DW.home[3]);

          /* Gain: '<S325>/Gain' incorporates:
           *  Trigonometry: '<S325>/Trigonometric Function2'
           */
          rtb_VectorConcatenate_e[3] = -rtb_Saturation_n;

          /* SignalConversion: '<S325>/ConcatBufferAtVector Concatenate1In3' incorporates:
           *  Constant: '<S325>/Constant3'
           */
          rtb_VectorConcatenate_e[2] = 0.0F;

          /* Trigonometry: '<S325>/Trigonometric Function' */
          rtb_VectorConcatenate_e[1] = rtb_Saturation_n;

          /* Trigonometry: '<S325>/Trigonometric Function1' */
          rtb_VectorConcatenate_e[0] = rtb_Add3_f;

          /* RelationalOperator: '<S333>/Compare' incorporates:
           *  Constant: '<S333>/Constant'
           *  S-Function (sfix_bitop): '<S330>/alt_cmd valid'
           *  S-Function (sfix_bitop): '<S330>/lat_cmd valid'
           *  S-Function (sfix_bitop): '<S330>/lon_cmd valid'
           */
          tmp[0] = ((FMS_U.Auto_Cmd.cmd_mask & 1024U) > 0U);
          tmp[1] = ((FMS_U.Auto_Cmd.cmd_mask & 2048U) > 0U);
          tmp[2] = ((FMS_U.Auto_Cmd.cmd_mask & 4096U) > 0U);

          /* DataTypeConversion: '<S331>/Data Type Conversion1' incorporates:
           *  DataTypeConversion: '<S331>/Data Type Conversion'
           *  Gain: '<S331>/Gain2'
           *  Gain: '<S334>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  Product: '<S337>/Multiply1'
           *  Product: '<S337>/Multiply2'
           *  Product: '<S337>/Multiply3'
           *  Product: '<S337>/Multiply4'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S334>/Sum1'
           *  Sum: '<S337>/Sum2'
           *  Sum: '<S337>/Sum3'
           */
          rtb_MatrixConcatenate3[0] = (real32_T)(rtb_Multiply_l5_idx_0 *
            FMS_ConstB.SinCos_o2 + rtb_Gain * FMS_ConstB.SinCos_o1);
          rtb_MatrixConcatenate3[1] = (real32_T)(rtb_Gain * FMS_ConstB.SinCos_o2
            - rtb_Multiply_l5_idx_0 * FMS_ConstB.SinCos_o1);
          rtb_MatrixConcatenate3[2] = (real32_T)-(FMS_U.Auto_Cmd.alt_cmd +
            -FMS_U.INS_Out.alt_0);

          /* Switch: '<S316>/Switch' */
          tmp_0[0] = FMS_U.Auto_Cmd.x_cmd;
          tmp_0[1] = FMS_U.Auto_Cmd.y_cmd;
          tmp_0[2] = FMS_U.Auto_Cmd.z_cmd;

          /* Sum: '<S314>/Sum' incorporates:
           *  DataStoreRead: '<S314>/Data Store Read'
           *  Gain: '<S317>/Gain'
           *  Gain: '<S322>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Switch2_m = FMS_U.INS_Out.x_R - FMS_DW.home[0];
          rtb_Gain_hc = FMS_U.INS_Out.y_R - FMS_DW.home[1];
          rtb_Integrator1_a = -FMS_U.INS_Out.h_R - (-FMS_DW.home[2]);

          /* RelationalOperator: '<S318>/Compare' incorporates:
           *  Constant: '<S318>/Constant'
           *  S-Function (sfix_bitop): '<S312>/x_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/y_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/z_cmd valid'
           */
          tmp_1[0] = ((FMS_U.Auto_Cmd.cmd_mask & 128U) > 0U);
          tmp_1[1] = ((FMS_U.Auto_Cmd.cmd_mask & 256U) > 0U);
          tmp_1[2] = ((FMS_U.Auto_Cmd.cmd_mask & 512U) > 0U);

          /* RelationalOperator: '<S319>/Compare' incorporates:
           *  Constant: '<S319>/Constant'
           *  S-Function (sfix_bitop): '<S312>/alt_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/lat_cmd valid'
           *  S-Function (sfix_bitop): '<S312>/lon_cmd valid'
           */
          tmp_2[0] = ((FMS_U.Auto_Cmd.cmd_mask & 1024U) > 0U);
          tmp_2[1] = ((FMS_U.Auto_Cmd.cmd_mask & 2048U) > 0U);
          tmp_2[2] = ((FMS_U.Auto_Cmd.cmd_mask & 4096U) > 0U);
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            /* Sum: '<S314>/Sum2' incorporates:
             *  Product: '<S314>/Multiply2'
             *  Switch: '<S316>/Switch'
             */
            if (tmp[rtb_Compare_bv_0]) {
              rtb_Saturation_n = rtb_MatrixConcatenate3[rtb_Compare_bv_0];
            } else {
              rtb_Saturation_n = tmp_0[rtb_Compare_bv_0];
            }

            /* Product: '<S314>/Multiply' incorporates:
             *  Logic: '<S312>/Logical Operator'
             *  Product: '<S314>/Multiply2'
             *  Sum: '<S314>/Sum2'
             */
            rtb_Transpose_0[rtb_Compare_bv_0] = tmp_1[rtb_Compare_bv_0] ||
              tmp_2[rtb_Compare_bv_0] ? rtb_Saturation_n -
              ((rtb_VectorConcatenate_e[rtb_Compare_bv_0 + 3] * rtb_Gain_hc +
                rtb_VectorConcatenate_e[rtb_Compare_bv_0] * rtb_Switch2_m) +
               rtb_VectorConcatenate_e[rtb_Compare_bv_0 + 6] * rtb_Integrator1_a)
              : 0.0F;
          }

          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_MatrixConcatenate3[rtb_Compare_bv_0] =
              rtb_Transpose[rtb_Compare_bv_0 + 6] * rtb_Transpose_0[2] +
              (rtb_Transpose[rtb_Compare_bv_0 + 3] * rtb_Transpose_0[1] +
               rtb_Transpose[rtb_Compare_bv_0] * rtb_Transpose_0[0]);
          }
          break;

         default:
          rtb_MatrixConcatenate3[0] = ((FMS_U.Auto_Cmd.cmd_mask & 128U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 1024U) > 0U) ? (FMS_U.Auto_Cmd.cmd_mask
            & 1024U) > 0U ? (real32_T)(rtb_Multiply_l5_idx_0 *
            FMS_ConstB.SinCos_o2 + rtb_Gain * FMS_ConstB.SinCos_o1) :
            FMS_U.Auto_Cmd.x_cmd : 0.0F;
          rtb_MatrixConcatenate3[1] = ((FMS_U.Auto_Cmd.cmd_mask & 256U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 2048U) > 0U) ? (FMS_U.Auto_Cmd.cmd_mask
            & 2048U) > 0U ? (real32_T)(rtb_Gain * FMS_ConstB.SinCos_o2 -
            rtb_Multiply_l5_idx_0 * FMS_ConstB.SinCos_o1) : FMS_U.Auto_Cmd.y_cmd
            : 0.0F;
          rtb_MatrixConcatenate3[2] = ((FMS_U.Auto_Cmd.cmd_mask & 512U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 4096U) > 0U) ? (FMS_U.Auto_Cmd.cmd_mask
            & 4096U) > 0U ? (real32_T)-(FMS_U.Auto_Cmd.alt_cmd +
            -FMS_U.INS_Out.alt_0) : FMS_U.Auto_Cmd.z_cmd : 0.0F;
          break;
        }

        /* End of MultiPortSwitch: '<S309>/Index Vector' */

        /* Trigonometry: '<S255>/Trigonometric Function1' incorporates:
         *  Gain: '<S254>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Transpose[0] = arm_cos_f32(-FMS_U.INS_Out.psi);

        /* Trigonometry: '<S255>/Trigonometric Function' incorporates:
         *  Gain: '<S254>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Transpose[1] = arm_sin_f32(-FMS_U.INS_Out.psi);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SignalConversion: '<S255>/ConcatBufferAtVector Concatenate1In3' incorporates:
         *  Constant: '<S255>/Constant3'
         */
        rtb_Transpose[2] = 0.0F;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Gain: '<S255>/Gain' incorporates:
         *  Gain: '<S254>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Trigonometry: '<S255>/Trigonometric Function2'
         */
        rtb_Transpose[3] = -arm_sin_f32(-FMS_U.INS_Out.psi);

        /* Trigonometry: '<S255>/Trigonometric Function3' incorporates:
         *  Gain: '<S254>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Transpose[4] = arm_cos_f32(-FMS_U.INS_Out.psi);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SignalConversion: '<S255>/ConcatBufferAtVector Concatenate2In3' incorporates:
         *  Constant: '<S255>/Constant4'
         */
        rtb_Transpose[5] = 0.0F;

        /* SignalConversion: '<S255>/ConcatBufferAtVector ConcatenateIn3' */
        rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_e1[0];
        rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_e1[1];
        rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_e1[2];

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* MultiPortSwitch: '<S244>/Index Vector' incorporates:
         *  Constant: '<S253>/Constant'
         *  Inport: '<Root>/Auto_Cmd'
         *  Product: '<S244>/Multiply'
         *  Product: '<S251>/Multiply'
         *  Product: '<S252>/Multiply3'
         *  RelationalOperator: '<S253>/Compare'
         *  S-Function (sfix_bitop): '<S250>/ax_cmd valid'
         *  S-Function (sfix_bitop): '<S250>/ay_cmd valid'
         *  S-Function (sfix_bitop): '<S250>/az_cmd valid'
         *  SignalConversion: '<S31>/Signal Copy'
         */
        switch (FMS_U.Auto_Cmd.frame) {
         case 0:
          /* Product: '<S244>/Multiply' incorporates:
           *  Constant: '<S253>/Constant'
           *  RelationalOperator: '<S253>/Compare'
           *  S-Function (sfix_bitop): '<S250>/ax_cmd valid'
           *  S-Function (sfix_bitop): '<S250>/ay_cmd valid'
           *  S-Function (sfix_bitop): '<S250>/az_cmd valid'
           */
          rtb_Switch2_m = (FMS_U.Auto_Cmd.cmd_mask & 65536U) > 0U ?
            FMS_U.Auto_Cmd.ax_cmd : 0.0F;
          rtb_Gain_hc = (FMS_U.Auto_Cmd.cmd_mask & 131072U) > 0U ?
            FMS_U.Auto_Cmd.ay_cmd : 0.0F;
          rtb_Integrator1_a = (FMS_U.Auto_Cmd.cmd_mask & 262144U) > 0U ?
            FMS_U.Auto_Cmd.az_cmd : 0.0F;
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_TmpSignalConversionAtMath_c[rtb_Compare_bv_0] =
              rtb_Transpose[rtb_Compare_bv_0 + 6] * rtb_Integrator1_a +
              (rtb_Transpose[rtb_Compare_bv_0 + 3] * rtb_Gain_hc +
               rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m);
          }
          break;

         case 1:
          /* Product: '<S244>/Multiply' incorporates:
           *  Constant: '<S253>/Constant'
           *  RelationalOperator: '<S253>/Compare'
           *  S-Function (sfix_bitop): '<S250>/ax_cmd valid'
           *  S-Function (sfix_bitop): '<S250>/ay_cmd valid'
           *  S-Function (sfix_bitop): '<S250>/az_cmd valid'
           */
          rtb_Switch2_m = (FMS_U.Auto_Cmd.cmd_mask & 65536U) > 0U ?
            FMS_U.Auto_Cmd.ax_cmd : 0.0F;
          rtb_Gain_hc = (FMS_U.Auto_Cmd.cmd_mask & 131072U) > 0U ?
            FMS_U.Auto_Cmd.ay_cmd : 0.0F;
          rtb_Integrator1_a = (FMS_U.Auto_Cmd.cmd_mask & 262144U) > 0U ?
            FMS_U.Auto_Cmd.az_cmd : 0.0F;
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_TmpSignalConversionAtMath_c[rtb_Compare_bv_0] =
              rtb_Transpose[rtb_Compare_bv_0 + 6] * rtb_Integrator1_a +
              (rtb_Transpose[rtb_Compare_bv_0 + 3] * rtb_Gain_hc +
               rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m);
          }
          break;

         case 2:
          /* SignalConversion: '<S257>/ConcatBufferAtVector Concatenate2In3' incorporates:
           *  Constant: '<S257>/Constant4'
           */
          rtb_Transpose[5] = 0.0F;

          /* Gain: '<S256>/Gain' incorporates:
           *  DataStoreRead: '<S252>/Data Store Read'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S252>/Subtract'
           */
          rtb_Add3_f = -(FMS_U.INS_Out.psi - FMS_DW.home[3]);

          /* Trigonometry: '<S257>/Trigonometric Function3' incorporates:
           *  Gain: '<S256>/Gain'
           */
          rtb_Transpose[4] = arm_cos_f32(rtb_Add3_f);

          /* Gain: '<S257>/Gain' incorporates:
           *  Gain: '<S256>/Gain'
           *  Trigonometry: '<S257>/Trigonometric Function2'
           */
          rtb_Transpose[3] = -arm_sin_f32(rtb_Add3_f);

          /* SignalConversion: '<S257>/ConcatBufferAtVector Concatenate1In3' incorporates:
           *  Constant: '<S257>/Constant3'
           */
          rtb_Transpose[2] = 0.0F;

          /* Trigonometry: '<S257>/Trigonometric Function' incorporates:
           *  Gain: '<S256>/Gain'
           */
          rtb_Transpose[1] = arm_sin_f32(rtb_Add3_f);

          /* Trigonometry: '<S257>/Trigonometric Function1' incorporates:
           *  Gain: '<S256>/Gain'
           */
          rtb_Transpose[0] = arm_cos_f32(rtb_Add3_f);

          /* SignalConversion: '<S257>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_o[0];

          /* Product: '<S244>/Multiply' incorporates:
           *  Constant: '<S253>/Constant'
           *  RelationalOperator: '<S253>/Compare'
           *  S-Function (sfix_bitop): '<S250>/ax_cmd valid'
           */
          rtb_Switch2_m = (FMS_U.Auto_Cmd.cmd_mask & 65536U) > 0U ?
            FMS_U.Auto_Cmd.ax_cmd : 0.0F;

          /* SignalConversion: '<S257>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_o[1];

          /* Product: '<S244>/Multiply' incorporates:
           *  Constant: '<S253>/Constant'
           *  RelationalOperator: '<S253>/Compare'
           *  S-Function (sfix_bitop): '<S250>/ay_cmd valid'
           */
          rtb_Gain_hc = (FMS_U.Auto_Cmd.cmd_mask & 131072U) > 0U ?
            FMS_U.Auto_Cmd.ay_cmd : 0.0F;

          /* SignalConversion: '<S257>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_o[2];

          /* Product: '<S244>/Multiply' incorporates:
           *  Constant: '<S253>/Constant'
           *  RelationalOperator: '<S253>/Compare'
           *  S-Function (sfix_bitop): '<S250>/az_cmd valid'
           */
          rtb_Integrator1_a = (FMS_U.Auto_Cmd.cmd_mask & 262144U) > 0U ?
            FMS_U.Auto_Cmd.az_cmd : 0.0F;
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_TmpSignalConversionAtMath_c[rtb_Compare_bv_0] =
              rtb_Transpose[rtb_Compare_bv_0 + 6] * rtb_Integrator1_a +
              (rtb_Transpose[rtb_Compare_bv_0 + 3] * rtb_Gain_hc +
               rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m);
          }
          break;

         default:
          rtb_TmpSignalConversionAtMath_c[0] = (FMS_U.Auto_Cmd.cmd_mask & 65536U)
            > 0U ? FMS_U.Auto_Cmd.ax_cmd : 0.0F;
          rtb_TmpSignalConversionAtMath_c[1] = (FMS_U.Auto_Cmd.cmd_mask &
            131072U) > 0U ? FMS_U.Auto_Cmd.ay_cmd : 0.0F;
          rtb_TmpSignalConversionAtMath_c[2] = (FMS_U.Auto_Cmd.cmd_mask &
            262144U) > 0U ? FMS_U.Auto_Cmd.az_cmd : 0.0F;
          break;
        }

        /* End of MultiPortSwitch: '<S244>/Index Vector' */

        /* Sum: '<S305>/Sum1' incorporates:
         *  Constant: '<S305>/Constant'
         *  Inport: '<Root>/Auto_Cmd'
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S305>/Math Function'
         *  SignalConversion: '<S31>/Signal Copy'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Saturation_n = rt_remf(FMS_U.Auto_Cmd.psi_cmd, 6.28318548F) -
          FMS_U.INS_Out.psi;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Abs: '<S306>/Abs' */
        rtb_Add3_f = fabsf(rtb_Saturation_n);

        /* Switch: '<S306>/Switch' incorporates:
         *  Constant: '<S306>/Constant'
         *  Constant: '<S307>/Constant'
         *  Product: '<S306>/Multiply'
         *  RelationalOperator: '<S307>/Compare'
         *  Sum: '<S306>/Subtract'
         */
        if (rtb_Add3_f > 3.14159274F) {
          /* Signum: '<S306>/Sign' */
          if (rtb_Saturation_n < 0.0F) {
            rtb_Saturation_n = -1.0F;
          } else {
            if (rtb_Saturation_n > 0.0F) {
              rtb_Saturation_n = 1.0F;
            }
          }

          /* End of Signum: '<S306>/Sign' */
          rtb_Saturation_n *= rtb_Add3_f - 6.28318548F;
        }

        /* End of Switch: '<S306>/Switch' */

        /* Saturate: '<S305>/Saturation' */
        if (rtb_Saturation_n > 0.314159274F) {
          rtb_Saturation_n = 0.314159274F;
        } else {
          if (rtb_Saturation_n < -0.314159274F) {
            rtb_Saturation_n = -0.314159274F;
          }
        }

        /* End of Saturate: '<S305>/Saturation' */

        /* Gain: '<S302>/Gain2' */
        rtb_Saturation_n *= FMS_PARAM.MC_YAW_P;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S246>/Sum' incorporates:
         *  Constant: '<S304>/Constant'
         *  Constant: '<S308>/Constant'
         *  Inport: '<Root>/Auto_Cmd'
         *  Product: '<S302>/Multiply2'
         *  Product: '<S303>/Multiply1'
         *  RelationalOperator: '<S304>/Compare'
         *  RelationalOperator: '<S308>/Compare'
         *  S-Function (sfix_bitop): '<S302>/psi_cmd valid'
         *  S-Function (sfix_bitop): '<S303>/psi_rate_cmd valid'
         *  SignalConversion: '<S31>/Signal Copy'
         */
        rtb_Add3_f = ((FMS_U.Auto_Cmd.cmd_mask & 32U) > 0U ? rtb_Saturation_n :
                      0.0F) + ((FMS_U.Auto_Cmd.cmd_mask & 64U) > 0U ?
          FMS_U.Auto_Cmd.psi_rate_cmd : 0.0F);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Gain: '<S309>/Gain1' */
        rtb_Subtract3_bq = FMS_PARAM.MC_XY_P * rtb_MatrixConcatenate3[0];
        rtb_Add4_d = FMS_PARAM.MC_XY_P * rtb_MatrixConcatenate3[1];

        /* Gain: '<S309>/Gain2' */
        rtb_Saturation_n = FMS_PARAM.MC_Z_P * rtb_MatrixConcatenate3[2];

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Trigonometry: '<S351>/Trigonometric Function1' incorporates:
         *  Gain: '<S350>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Transpose[0] = arm_cos_f32(-FMS_U.INS_Out.psi);

        /* Trigonometry: '<S351>/Trigonometric Function' incorporates:
         *  Gain: '<S350>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Transpose[1] = arm_sin_f32(-FMS_U.INS_Out.psi);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SignalConversion: '<S351>/ConcatBufferAtVector Concatenate1In3' incorporates:
         *  Constant: '<S351>/Constant3'
         */
        rtb_Transpose[2] = 0.0F;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Gain: '<S351>/Gain' incorporates:
         *  Gain: '<S350>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Trigonometry: '<S351>/Trigonometric Function2'
         */
        rtb_Transpose[3] = -arm_sin_f32(-FMS_U.INS_Out.psi);

        /* Trigonometry: '<S351>/Trigonometric Function3' incorporates:
         *  Gain: '<S350>/Gain'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Transpose[4] = arm_cos_f32(-FMS_U.INS_Out.psi);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SignalConversion: '<S351>/ConcatBufferAtVector Concatenate2In3' incorporates:
         *  Constant: '<S351>/Constant4'
         */
        rtb_Transpose[5] = 0.0F;

        /* SignalConversion: '<S351>/ConcatBufferAtVector ConcatenateIn3' */
        rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_l[0];
        rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_l[1];
        rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_l[2];

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* MultiPortSwitch: '<S310>/Index Vector' incorporates:
         *  Constant: '<S349>/Constant'
         *  Inport: '<Root>/Auto_Cmd'
         *  Product: '<S310>/Multiply'
         *  Product: '<S346>/Multiply'
         *  Product: '<S347>/Multiply3'
         *  RelationalOperator: '<S349>/Compare'
         *  S-Function (sfix_bitop): '<S345>/u_cmd valid'
         *  S-Function (sfix_bitop): '<S345>/v_cmd valid'
         *  S-Function (sfix_bitop): '<S345>/w_cmd valid'
         *  SignalConversion: '<S31>/Signal Copy'
         */
        switch (FMS_U.Auto_Cmd.frame) {
         case 0:
          /* Product: '<S310>/Multiply' incorporates:
           *  Constant: '<S349>/Constant'
           *  RelationalOperator: '<S349>/Compare'
           *  S-Function (sfix_bitop): '<S345>/u_cmd valid'
           *  S-Function (sfix_bitop): '<S345>/v_cmd valid'
           *  S-Function (sfix_bitop): '<S345>/w_cmd valid'
           */
          rtb_Switch2_m = (FMS_U.Auto_Cmd.cmd_mask & 8192U) > 0U ?
            FMS_U.Auto_Cmd.u_cmd : 0.0F;
          rtb_Gain_hc = (FMS_U.Auto_Cmd.cmd_mask & 16384U) > 0U ?
            FMS_U.Auto_Cmd.v_cmd : 0.0F;
          rtb_Integrator1_a = (FMS_U.Auto_Cmd.cmd_mask & 32768U) > 0U ?
            FMS_U.Auto_Cmd.w_cmd : 0.0F;
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_MatrixConcatenate3[rtb_Compare_bv_0] =
              rtb_Transpose[rtb_Compare_bv_0 + 6] * rtb_Integrator1_a +
              (rtb_Transpose[rtb_Compare_bv_0 + 3] * rtb_Gain_hc +
               rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m);
          }
          break;

         case 1:
          /* Product: '<S310>/Multiply' incorporates:
           *  Constant: '<S349>/Constant'
           *  RelationalOperator: '<S349>/Compare'
           *  S-Function (sfix_bitop): '<S345>/u_cmd valid'
           *  S-Function (sfix_bitop): '<S345>/v_cmd valid'
           *  S-Function (sfix_bitop): '<S345>/w_cmd valid'
           */
          rtb_Switch2_m = (FMS_U.Auto_Cmd.cmd_mask & 8192U) > 0U ?
            FMS_U.Auto_Cmd.u_cmd : 0.0F;
          rtb_Gain_hc = (FMS_U.Auto_Cmd.cmd_mask & 16384U) > 0U ?
            FMS_U.Auto_Cmd.v_cmd : 0.0F;
          rtb_Integrator1_a = (FMS_U.Auto_Cmd.cmd_mask & 32768U) > 0U ?
            FMS_U.Auto_Cmd.w_cmd : 0.0F;
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_MatrixConcatenate3[rtb_Compare_bv_0] =
              rtb_Transpose[rtb_Compare_bv_0 + 6] * rtb_Integrator1_a +
              (rtb_Transpose[rtb_Compare_bv_0 + 3] * rtb_Gain_hc +
               rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m);
          }
          break;

         case 2:
          /* SignalConversion: '<S353>/ConcatBufferAtVector Concatenate2In3' incorporates:
           *  Constant: '<S353>/Constant4'
           */
          rtb_Transpose[5] = 0.0F;

          /* Gain: '<S352>/Gain' incorporates:
           *  DataStoreRead: '<S347>/Data Store Read'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S347>/Subtract'
           */
          rtb_Switch2_m = -(FMS_U.INS_Out.psi - FMS_DW.home[3]);

          /* Trigonometry: '<S353>/Trigonometric Function3' incorporates:
           *  Gain: '<S352>/Gain'
           */
          rtb_Transpose[4] = arm_cos_f32(rtb_Switch2_m);

          /* Gain: '<S353>/Gain' incorporates:
           *  Gain: '<S352>/Gain'
           *  Trigonometry: '<S353>/Trigonometric Function2'
           */
          rtb_Transpose[3] = -arm_sin_f32(rtb_Switch2_m);

          /* SignalConversion: '<S353>/ConcatBufferAtVector Concatenate1In3' incorporates:
           *  Constant: '<S353>/Constant3'
           */
          rtb_Transpose[2] = 0.0F;

          /* Trigonometry: '<S353>/Trigonometric Function' incorporates:
           *  Gain: '<S352>/Gain'
           */
          rtb_Transpose[1] = arm_sin_f32(rtb_Switch2_m);

          /* Trigonometry: '<S353>/Trigonometric Function1' incorporates:
           *  Gain: '<S352>/Gain'
           */
          rtb_Transpose[0] = arm_cos_f32(rtb_Switch2_m);

          /* SignalConversion: '<S353>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_iz[0];

          /* Product: '<S310>/Multiply' incorporates:
           *  Constant: '<S349>/Constant'
           *  RelationalOperator: '<S349>/Compare'
           *  S-Function (sfix_bitop): '<S345>/u_cmd valid'
           */
          rtb_Switch2_m = (FMS_U.Auto_Cmd.cmd_mask & 8192U) > 0U ?
            FMS_U.Auto_Cmd.u_cmd : 0.0F;

          /* SignalConversion: '<S353>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_iz[1];

          /* Product: '<S310>/Multiply' incorporates:
           *  Constant: '<S349>/Constant'
           *  RelationalOperator: '<S349>/Compare'
           *  S-Function (sfix_bitop): '<S345>/v_cmd valid'
           */
          rtb_Gain_hc = (FMS_U.Auto_Cmd.cmd_mask & 16384U) > 0U ?
            FMS_U.Auto_Cmd.v_cmd : 0.0F;

          /* SignalConversion: '<S353>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_iz[2];

          /* Product: '<S310>/Multiply' incorporates:
           *  Constant: '<S349>/Constant'
           *  RelationalOperator: '<S349>/Compare'
           *  S-Function (sfix_bitop): '<S345>/w_cmd valid'
           */
          rtb_Integrator1_a = (FMS_U.Auto_Cmd.cmd_mask & 32768U) > 0U ?
            FMS_U.Auto_Cmd.w_cmd : 0.0F;
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_MatrixConcatenate3[rtb_Compare_bv_0] =
              rtb_Transpose[rtb_Compare_bv_0 + 6] * rtb_Integrator1_a +
              (rtb_Transpose[rtb_Compare_bv_0 + 3] * rtb_Gain_hc +
               rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m);
          }
          break;

         default:
          rtb_MatrixConcatenate3[0] = (FMS_U.Auto_Cmd.cmd_mask & 8192U) > 0U ?
            FMS_U.Auto_Cmd.u_cmd : 0.0F;
          rtb_MatrixConcatenate3[1] = (FMS_U.Auto_Cmd.cmd_mask & 16384U) > 0U ?
            FMS_U.Auto_Cmd.v_cmd : 0.0F;
          rtb_MatrixConcatenate3[2] = (FMS_U.Auto_Cmd.cmd_mask & 32768U) > 0U ?
            FMS_U.Auto_Cmd.w_cmd : 0.0F;
          break;
        }

        /* End of MultiPortSwitch: '<S310>/Index Vector' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_MatrixConcatenate3[0] += rtb_Subtract3_bq;
        rtb_MatrixConcatenate3[1] += rtb_Add4_d;

        /* Sum: '<S247>/Sum1' */
        rtb_Saturation_n += rtb_MatrixConcatenate3[2];

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Switch: '<S265>/Switch' incorporates:
         *  Constant: '<S280>/Constant'
         *  Constant: '<S282>/Constant'
         *  Constant: '<S283>/Constant'
         *  Inport: '<Root>/Auto_Cmd'
         *  RelationalOperator: '<S280>/Compare'
         *  RelationalOperator: '<S282>/Compare'
         *  RelationalOperator: '<S283>/Compare'
         *  S-Function (sfix_bitop): '<S265>/x_u_cmd'
         *  S-Function (sfix_bitop): '<S265>/y_v_cmd'
         *  SignalConversion: '<S31>/Signal Copy'
         */
        if (FMS_U.Auto_Cmd.frame <= 2) {
          /* Logic: '<S265>/Logical Operator' incorporates:
           *  Constant: '<S281>/Constant'
           *  Constant: '<S282>/Constant'
           *  Constant: '<S283>/Constant'
           *  RelationalOperator: '<S281>/Compare'
           *  RelationalOperator: '<S282>/Compare'
           *  RelationalOperator: '<S283>/Compare'
           *  S-Function (sfix_bitop): '<S265>/lat_lon_cmd valid'
           *  S-Function (sfix_bitop): '<S265>/x_u_cmd'
           *  S-Function (sfix_bitop): '<S265>/y_v_cmd'
           */
          rtb_LogicalOperator_a4 = (((FMS_U.Auto_Cmd.cmd_mask & 3072U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 8320U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 16640U) > 0U));
          rtb_FixPtRelationalOperator_me = rtb_LogicalOperator_a4;
        } else {
          rtb_LogicalOperator_a4 = ((FMS_U.Auto_Cmd.cmd_mask & 8320U) > 0U);
          rtb_FixPtRelationalOperator_me = ((FMS_U.Auto_Cmd.cmd_mask & 16640U) >
            0U);
        }

        /* End of Switch: '<S265>/Switch' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Outputs for Atomic SubSystem: '<S245>/u_cmd_valid' */
        /* MATLAB Function: '<S277>/bit_shift' incorporates:
         *  DataTypeConversion: '<S245>/Data Type Conversion6'
         */
        rtb_y_md = (uint16_T)(rtb_LogicalOperator_a4 << 6);

        /* End of Outputs for SubSystem: '<S245>/u_cmd_valid' */

        /* Outputs for Atomic SubSystem: '<S245>/v_cmd_valid' */
        /* MATLAB Function: '<S278>/bit_shift' incorporates:
         *  DataTypeConversion: '<S245>/Data Type Conversion7'
         */
        rtb_y_c1 = (uint16_T)(rtb_FixPtRelationalOperator_me << 7);

        /* End of Outputs for SubSystem: '<S245>/v_cmd_valid' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Switch: '<S266>/Switch' incorporates:
         *  Constant: '<S285>/Constant'
         *  Constant: '<S286>/Constant'
         *  Constant: '<S288>/Constant'
         *  Inport: '<Root>/Auto_Cmd'
         *  RelationalOperator: '<S285>/Compare'
         *  RelationalOperator: '<S286>/Compare'
         *  RelationalOperator: '<S288>/Compare'
         *  S-Function (sfix_bitop): '<S266>/ax_cmd'
         *  S-Function (sfix_bitop): '<S266>/ay_cmd'
         *  SignalConversion: '<S31>/Signal Copy'
         */
        if (FMS_U.Auto_Cmd.frame <= 2) {
          /* Logic: '<S266>/Logical Operator' incorporates:
           *  Constant: '<S286>/Constant'
           *  Constant: '<S288>/Constant'
           *  RelationalOperator: '<S286>/Compare'
           *  RelationalOperator: '<S288>/Compare'
           *  S-Function (sfix_bitop): '<S266>/ax_cmd'
           *  S-Function (sfix_bitop): '<S266>/ay_cmd'
           */
          rtb_LogicalOperator_a4 = (((FMS_U.Auto_Cmd.cmd_mask & 65536U) > 0U) ||
            ((FMS_U.Auto_Cmd.cmd_mask & 131072U) > 0U));
          rtb_FixPtRelationalOperator_me = rtb_LogicalOperator_a4;
        } else {
          rtb_LogicalOperator_a4 = ((FMS_U.Auto_Cmd.cmd_mask & 65536U) > 0U);
          rtb_FixPtRelationalOperator_me = ((FMS_U.Auto_Cmd.cmd_mask & 131072U) >
            0U);
        }

        /* End of Switch: '<S266>/Switch' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S153>/Bus Assignment'
         *  Constant: '<S153>/Constant'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S153>/Bus Assignment' incorporates:
         *  Inport: '<Root>/Auto_Cmd'
         *  Outport: '<Root>/FMS_Out'
         *  SignalConversion: '<S31>/Signal Copy'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_a;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_n;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion2_k;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        FMS_Y.FMS_Out.p_cmd = FMS_U.Auto_Cmd.p_cmd;
        FMS_Y.FMS_Out.q_cmd = FMS_U.Auto_Cmd.q_cmd;
        FMS_Y.FMS_Out.r_cmd = FMS_U.Auto_Cmd.r_cmd;
        FMS_Y.FMS_Out.phi_cmd = FMS_U.Auto_Cmd.phi_cmd;
        FMS_Y.FMS_Out.theta_cmd = FMS_U.Auto_Cmd.theta_cmd;
        FMS_Y.FMS_Out.throttle_cmd = FMS_U.Auto_Cmd.throttle_cmd;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        FMS_Y.FMS_Out.ax_cmd = rtb_TmpSignalConversionAtMath_c[0];
        FMS_Y.FMS_Out.ay_cmd = rtb_TmpSignalConversionAtMath_c[1];
        FMS_Y.FMS_Out.az_cmd = rtb_TmpSignalConversionAtMath_c[2];

        /* Saturate: '<S246>/Saturation' */
        if (rtb_Add3_f > FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = FMS_PARAM.MC_YAWRATE_LIM;
        } else if (rtb_Add3_f < -FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = -FMS_PARAM.MC_YAWRATE_LIM;
        } else {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = rtb_Add3_f;
        }

        /* End of Saturate: '<S246>/Saturation' */

        /* Saturate: '<S247>/Saturation2' */
        if (rtb_MatrixConcatenate3[0] > FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = FMS_PARAM.MC_VEL_XY_LIM;
        } else if (rtb_MatrixConcatenate3[0] < -FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = -FMS_PARAM.MC_VEL_XY_LIM;
        } else {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = rtb_MatrixConcatenate3[0];
        }

        /* End of Saturate: '<S247>/Saturation2' */

        /* Saturate: '<S247>/Saturation1' */
        if (rtb_MatrixConcatenate3[1] > FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = FMS_PARAM.MC_VEL_XY_LIM;
        } else if (rtb_MatrixConcatenate3[1] < -FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = -FMS_PARAM.MC_VEL_XY_LIM;
        } else {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = rtb_MatrixConcatenate3[1];
        }

        /* End of Saturate: '<S247>/Saturation1' */

        /* Saturate: '<S247>/Saturation3' */
        if (rtb_Saturation_n > FMS_PARAM.MC_VEL_Z_LIM) {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.w_cmd = FMS_PARAM.MC_VEL_Z_LIM;
        } else if (rtb_Saturation_n < -FMS_PARAM.MC_VEL_Z_LIM) {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.w_cmd = -FMS_PARAM.MC_VEL_Z_LIM;
        } else {
          /* BusAssignment: '<S153>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.w_cmd = rtb_Saturation_n;
        }

        /* End of Saturate: '<S247>/Saturation3' */

        /* Outputs for Atomic SubSystem: '<S245>/q_cmd_valid' */
        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Outputs for Atomic SubSystem: '<S245>/r_cmd_valid' */
        /* Outputs for Atomic SubSystem: '<S245>/phi_cmd_valid' */
        /* Outputs for Atomic SubSystem: '<S245>/theta_cmd_valid' */
        /* Outputs for Atomic SubSystem: '<S245>/psi_rate_cmd_valid' */
        /* Outputs for Atomic SubSystem: '<S245>/w_cmd_valid' */
        /* Outputs for Atomic SubSystem: '<S245>/ax_cmd_valid' */
        /* Outputs for Atomic SubSystem: '<S245>/ay_cmd_valid' */
        /* Outputs for Atomic SubSystem: '<S245>/az_cmd_valid' */
        /* Outputs for Atomic SubSystem: '<S245>/throttle_cmd_valid' */
        /* BusAssignment: '<S153>/Bus Assignment' incorporates:
         *  Constant: '<S258>/Constant'
         *  Constant: '<S259>/Constant'
         *  Constant: '<S260>/Constant'
         *  Constant: '<S261>/Constant'
         *  Constant: '<S262>/Constant'
         *  Constant: '<S263>/Constant'
         *  Constant: '<S264>/Constant'
         *  Constant: '<S284>/Constant'
         *  Constant: '<S287>/Constant'
         *  DataTypeConversion: '<S245>/Data Type Conversion10'
         *  DataTypeConversion: '<S245>/Data Type Conversion9'
         *  Inport: '<Root>/Auto_Cmd'
         *  MATLAB Function: '<S267>/bit_shift'
         *  MATLAB Function: '<S268>/bit_shift'
         *  MATLAB Function: '<S269>/bit_shift'
         *  MATLAB Function: '<S271>/bit_shift'
         *  MATLAB Function: '<S272>/bit_shift'
         *  MATLAB Function: '<S273>/bit_shift'
         *  MATLAB Function: '<S274>/bit_shift'
         *  MATLAB Function: '<S275>/bit_shift'
         *  MATLAB Function: '<S276>/bit_shift'
         *  MATLAB Function: '<S279>/bit_shift'
         *  Outport: '<Root>/FMS_Out'
         *  RelationalOperator: '<S258>/Compare'
         *  RelationalOperator: '<S259>/Compare'
         *  RelationalOperator: '<S260>/Compare'
         *  RelationalOperator: '<S261>/Compare'
         *  RelationalOperator: '<S262>/Compare'
         *  RelationalOperator: '<S263>/Compare'
         *  RelationalOperator: '<S264>/Compare'
         *  RelationalOperator: '<S284>/Compare'
         *  RelationalOperator: '<S287>/Compare'
         *  S-Function (sfix_bitop): '<S245>/p_cmd'
         *  S-Function (sfix_bitop): '<S245>/phi_cmd'
         *  S-Function (sfix_bitop): '<S245>/psi_psi_rate_cmd'
         *  S-Function (sfix_bitop): '<S245>/q_cmd'
         *  S-Function (sfix_bitop): '<S245>/r_cmd'
         *  S-Function (sfix_bitop): '<S245>/theta_cmd'
         *  S-Function (sfix_bitop): '<S245>/throttle_cmd'
         *  S-Function (sfix_bitop): '<S265>/alt_z_w_cmd'
         *  S-Function (sfix_bitop): '<S266>/az_cmd'
         *  SignalConversion: '<S31>/Signal Copy'
         *  Sum: '<S245>/Add'
         */
        FMS_Y.FMS_Out.cmd_mask = (uint16_T)((((((((((((uint32_T)(uint16_T)
          ((uint32_T)(((FMS_U.Auto_Cmd.cmd_mask & 2U) > 0U) << 1) +
           ((FMS_U.Auto_Cmd.cmd_mask & 1U) > 0U)) + (uint16_T)
          (((FMS_U.Auto_Cmd.cmd_mask & 4U) > 0U) << 2)) +
          (((FMS_U.Auto_Cmd.cmd_mask & 8U) > 0U) << 3)) +
          (((FMS_U.Auto_Cmd.cmd_mask & 16U) > 0U) << 4)) +
          (((FMS_U.Auto_Cmd.cmd_mask & 96U) > 0U) << 5)) + rtb_y_md) + rtb_y_c1)
          + (((FMS_U.Auto_Cmd.cmd_mask & 37376U) > 0U) << 8)) +
          (rtb_LogicalOperator_a4 << 9)) + (rtb_FixPtRelationalOperator_me << 10))
          + (((FMS_U.Auto_Cmd.cmd_mask & 262144U) > 0U) << 11)) +
          (((FMS_U.Auto_Cmd.cmd_mask & 524288U) > 0U) << 12));

        /* End of Outputs for SubSystem: '<S245>/throttle_cmd_valid' */
        /* End of Outputs for SubSystem: '<S245>/az_cmd_valid' */
        /* End of Outputs for SubSystem: '<S245>/ay_cmd_valid' */
        /* End of Outputs for SubSystem: '<S245>/ax_cmd_valid' */
        /* End of Outputs for SubSystem: '<S245>/w_cmd_valid' */
        /* End of Outputs for SubSystem: '<S245>/psi_rate_cmd_valid' */
        /* End of Outputs for SubSystem: '<S245>/theta_cmd_valid' */
        /* End of Outputs for SubSystem: '<S245>/phi_cmd_valid' */
        /* End of Outputs for SubSystem: '<S245>/r_cmd_valid' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        /* End of Outputs for SubSystem: '<S245>/q_cmd_valid' */
        /* End of Outputs for SubSystem: '<S37>/Offboard' */
        break;

       case 1:
        if (FMS_DW.SwitchCase_ActiveSubsystem_i != rtPrevAction) {
          /* InitializeConditions for IfAction SubSystem: '<S37>/Mission' incorporates:
           *  ActionPort: '<S152>/Action Port'
           */
          /* InitializeConditions for SwitchCase: '<S37>/Switch Case' incorporates:
           *  UnitDelay: '<S155>/Delay Input1'
           *
           * Block description for '<S155>/Delay Input1':
           *
           *  Store in Global RAM
           */
          FMS_DW.DelayInput1_DSTATE_pe = 0U;

          /* End of InitializeConditions for SubSystem: '<S37>/Mission' */

          /* SystemReset for IfAction SubSystem: '<S37>/Mission' incorporates:
           *  ActionPort: '<S152>/Action Port'
           */
          /* SystemReset for Resettable SubSystem: '<S152>/Mission_SubSystem' */
          /* SystemReset for SwitchCase: '<S37>/Switch Case' incorporates:
           *  Chart: '<S194>/Motion Status'
           *  Chart: '<S204>/Motion State'
           *  Delay: '<S160>/Delay'
           *  Delay: '<S178>/Delay'
           *  Delay: '<S178>/Delay1'
           *  DiscreteIntegrator: '<S162>/Integrator'
           *  DiscreteIntegrator: '<S162>/Integrator1'
           *  DiscreteIntegrator: '<S179>/Acceleration_Speed'
           *  DiscreteIntegrator: '<S180>/Discrete-Time Integrator'
           *  DiscreteIntegrator: '<S232>/Discrete-Time Integrator'
           */
          FMS_DW.DiscreteTimeIntegrator_DSTATE_k = 0U;
          FMS_DW.Delay1_DSTATE = false;
          FMS_DW.icLoad_h = 1U;
          FMS_DW.Acceleration_Speed_DSTATE = 0.0F;
          FMS_DW.Acceleration_Speed_PrevResetSta = 0;
          FMS_DW.l1_heading = 0.0F;
          FMS_DW.DiscreteTimeIntegrator_PrevRese = 0;
          FMS_DW.icLoad_k = 1U;
          FMS_DW.Integrator1_IC_LOADING = 1U;
          FMS_DW.Integrator_DSTATE_i = 0.0F;
          FMS_MotionState_Reset(&FMS_DW.sf_MotionState_n);
          FMS_MotionStatus_Reset(&FMS_DW.sf_MotionStatus_jt);

          /* End of SystemReset for SubSystem: '<S152>/Mission_SubSystem' */
          /* End of SystemReset for SubSystem: '<S37>/Mission' */
        }

        /* Outputs for IfAction SubSystem: '<S37>/Mission' incorporates:
         *  ActionPort: '<S152>/Action Port'
         */
        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* RelationalOperator: '<S155>/FixPt Relational Operator' incorporates:
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy5Inport1'
         *  UnitDelay: '<S155>/Delay Input1'
         *
         * Block description for '<S155>/Delay Input1':
         *
         *  Store in Global RAM
         */
        rtb_FixPtRelationalOperator_me = (FMS_B.wp_index !=
          FMS_DW.DelayInput1_DSTATE_pe);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Outputs for Resettable SubSystem: '<S152>/Mission_SubSystem' incorporates:
         *  ResetPort: '<S156>/Reset'
         */
        if (rtb_FixPtRelationalOperator_me &&
            (FMS_PrevZCX.Mission_SubSystem_Reset_ZCE != POS_ZCSIG)) {
          /* Disable for SwitchCase: '<S203>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_ai = -1;

          /* Disable for SwitchCase: '<S193>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_e = -1;

          /* InitializeConditions for DiscreteIntegrator: '<S180>/Discrete-Time Integrator' */
          FMS_DW.DiscreteTimeIntegrator_DSTATE_k = 0U;

          /* InitializeConditions for Delay: '<S178>/Delay1' */
          FMS_DW.Delay1_DSTATE = false;

          /* InitializeConditions for Delay: '<S178>/Delay' */
          FMS_DW.icLoad_h = 1U;

          /* InitializeConditions for DiscreteIntegrator: '<S179>/Acceleration_Speed' */
          FMS_DW.Acceleration_Speed_DSTATE = 0.0F;
          FMS_DW.Acceleration_Speed_PrevResetSta = 0;

          /* InitializeConditions for DiscreteIntegrator: '<S232>/Discrete-Time Integrator' */
          FMS_DW.l1_heading = 0.0F;
          FMS_DW.DiscreteTimeIntegrator_PrevRese = 0;

          /* InitializeConditions for Delay: '<S160>/Delay' */
          FMS_DW.icLoad_k = 1U;

          /* InitializeConditions for DiscreteIntegrator: '<S162>/Integrator1' */
          FMS_DW.Integrator1_IC_LOADING = 1U;

          /* InitializeConditions for DiscreteIntegrator: '<S162>/Integrator' */
          FMS_DW.Integrator_DSTATE_i = 0.0F;

          /* SystemReset for Chart: '<S204>/Motion State' */
          FMS_MotionState_Reset(&FMS_DW.sf_MotionState_n);

          /* SystemReset for Chart: '<S194>/Motion Status' */
          FMS_MotionStatus_Reset(&FMS_DW.sf_MotionStatus_jt);
        }

        FMS_PrevZCX.Mission_SubSystem_Reset_ZCE = rtb_FixPtRelationalOperator_me;

        /* DiscreteIntegrator: '<S180>/Discrete-Time Integrator' incorporates:
         *  UnitDelay: '<S155>/Delay Input1'
         *
         * Block description for '<S155>/Delay Input1':
         *
         *  Store in Global RAM
         */
        FMS_DW.DelayInput1_DSTATE_pe = FMS_DW.DiscreteTimeIntegrator_DSTATE_k;

        /* RelationalOperator: '<S173>/Compare' incorporates:
         *  Constant: '<S243>/Constant'
         *  RelationalOperator: '<S243>/Compare'
         *  UnitDelay: '<S155>/Delay Input1'
         *
         * Block description for '<S155>/Delay Input1':
         *
         *  Store in Global RAM
         */
        rtb_Compare_on = (FMS_DW.DelayInput1_DSTATE_pe <= 3);

        /* Logic: '<S178>/Logical Operator' incorporates:
         *  Delay: '<S178>/Delay1'
         */
        rtb_LogicalOperator_aa = (rtb_Compare_on || FMS_DW.Delay1_DSTATE);

        /* Delay: '<S178>/Delay' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if ((((FMS_PrevZCX.Delay_Reset_ZCE == POS_ZCSIG) != (int32_T)
              rtb_LogicalOperator_aa) && (FMS_PrevZCX.Delay_Reset_ZCE !=
              UNINITIALIZED_ZCSIG)) || rtb_LogicalOperator_aa) {
          FMS_DW.icLoad_h = 1U;
        }

        FMS_PrevZCX.Delay_Reset_ZCE = rtb_LogicalOperator_aa;
        if (FMS_DW.icLoad_h != 0) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_DW.Delay_DSTATE_c[0] = FMS_U.INS_Out.x_R;
          FMS_DW.Delay_DSTATE_c[1] = FMS_U.INS_Out.y_R;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* RelationalOperator: '<S190>/Compare' incorporates:
         *  Constant: '<S190>/Constant'
         *  Delay: '<S178>/Delay1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        FMS_DW.Delay1_DSTATE = (FMS_B.Cmd_In.set_speed > 0.0F);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Switch: '<S174>/Switch2' incorporates:
         *  Constant: '<S174>/vel'
         *  Delay: '<S178>/Delay1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        if (FMS_DW.Delay1_DSTATE) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          rtb_Switch2_m = FMS_B.Cmd_In.set_speed;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        } else {
          rtb_Switch2_m = FMS_PARAM.MC_CRUISE_SPEED;
        }

        /* End of Switch: '<S174>/Switch2' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S178>/Sum' incorporates:
         *  Delay: '<S178>/Delay'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Add3_f = FMS_B.Cmd_In.sp_waypoint[0] - FMS_DW.Delay_DSTATE_c[0];

        /* Sum: '<S179>/Sum' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Gain_hc = FMS_U.INS_Out.x_R - FMS_B.Cmd_In.sp_waypoint[0];

        /* Sum: '<S178>/Sum' incorporates:
         *  Delay: '<S178>/Delay'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_MathFunction_f_idx_1 = FMS_B.Cmd_In.sp_waypoint[1] -
          FMS_DW.Delay_DSTATE_c[1];

        /* Sum: '<S179>/Sum' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_MathFunction_p_idx_1 = FMS_U.INS_Out.y_R - FMS_B.Cmd_In.sp_waypoint
          [1];

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Sqrt: '<S242>/Sqrt' incorporates:
         *  Math: '<S242>/Square'
         *  Sum: '<S179>/Sum'
         *  Sum: '<S242>/Sum of Elements'
         */
        rtb_Subtract3_bq = sqrtf(rtb_Gain_hc * rtb_Gain_hc +
          rtb_MathFunction_p_idx_1 * rtb_MathFunction_p_idx_1);

        /* Gain: '<S179>/L1_GAIN' incorporates:
         *  Gain: '<S158>/Gain'
         */
        rtb_Saturation_n = FMS_PARAM.MC_L1_GAIN * rtb_Switch2_m;

        /* Switch: '<S179>/Switch' incorporates:
         *  Gain: '<S179>/L1_GAIN'
         *  Sum: '<S179>/Sum2'
         */
        if (rtb_Subtract3_bq - rtb_Saturation_n >= 0.0F) {
          B = rtb_Switch2_m;
        } else {
          /* Gain: '<S179>/Gain' */
          B = 0.5F * rtb_Subtract3_bq;

          /* Switch: '<S240>/Switch2' incorporates:
           *  Constant: '<S179>/Constant1'
           *  RelationalOperator: '<S240>/LowerRelop1'
           *  RelationalOperator: '<S240>/UpperRelop'
           *  Switch: '<S240>/Switch'
           */
          if (B > rtb_Switch2_m) {
            B = rtb_Switch2_m;
          } else {
            if (B < 0.5F) {
              /* Switch: '<S240>/Switch' incorporates:
               *  Constant: '<S179>/Constant1'
               */
              B = 0.5F;
            }
          }

          /* End of Switch: '<S240>/Switch2' */
        }

        /* End of Switch: '<S179>/Switch' */

        /* DiscreteIntegrator: '<S179>/Acceleration_Speed' */
        if (rtb_Compare_on || (FMS_DW.Acceleration_Speed_PrevResetSta != 0)) {
          FMS_DW.Acceleration_Speed_DSTATE = 0.0F;
        }

        /* Switch: '<S241>/Switch2' incorporates:
         *  Constant: '<S179>/Constant2'
         *  DiscreteIntegrator: '<S179>/Acceleration_Speed'
         *  RelationalOperator: '<S241>/LowerRelop1'
         *  RelationalOperator: '<S241>/UpperRelop'
         *  Switch: '<S241>/Switch'
         */
        if (FMS_DW.Acceleration_Speed_DSTATE > rtb_Switch2_m) {
          rtb_Add4_d = rtb_Switch2_m;
        } else if (FMS_DW.Acceleration_Speed_DSTATE < 0.0F) {
          /* Switch: '<S241>/Switch' incorporates:
           *  Constant: '<S179>/Constant2'
           */
          rtb_Add4_d = 0.0F;
        } else {
          rtb_Add4_d = FMS_DW.Acceleration_Speed_DSTATE;
        }

        /* End of Switch: '<S241>/Switch2' */

        /* Switch: '<S179>/Switch1' incorporates:
         *  Sum: '<S179>/Sum1'
         */
        if (rtb_Add4_d - B >= 0.0F) {
          rtb_Integrator1_a = B;
        } else {
          rtb_Integrator1_a = rtb_Add4_d;
        }

        /* End of Switch: '<S179>/Switch1' */

        /* DiscreteIntegrator: '<S232>/Discrete-Time Integrator' */
        if (rtb_LogicalOperator_aa || (FMS_DW.DiscreteTimeIntegrator_PrevRese !=
             0)) {
          FMS_DW.l1_heading = 0.0F;
        }

        /* Math: '<S236>/Math Function' incorporates:
         *  Math: '<S234>/Math Function'
         *  SignalConversion: '<S236>/TmpSignal ConversionAtMath FunctionInport1'
         *  Switch: '<S158>/Switch'
         *  Switch: '<S182>/Switch'
         */
        rtb_Sum_k_tmp = rtb_Add3_f * rtb_Add3_f;
        rtb_Subtract3_bq = rtb_MathFunction_f_idx_1 * rtb_MathFunction_f_idx_1;

        /* Sum: '<S236>/Sum of Elements' incorporates:
         *  Math: '<S236>/Math Function'
         */
        rtb_MathFunction_p_idx_0 = rtb_Subtract3_bq + rtb_Sum_k_tmp;

        /* Math: '<S236>/Math Function1' incorporates:
         *  Sum: '<S236>/Sum of Elements'
         *
         * About '<S236>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_MathFunction_p_idx_0 < 0.0F) {
          rtb_Add4_d = -sqrtf(fabsf(rtb_MathFunction_p_idx_0));
        } else {
          rtb_Add4_d = sqrtf(rtb_MathFunction_p_idx_0);
        }

        /* End of Math: '<S236>/Math Function1' */

        /* Switch: '<S236>/Switch' incorporates:
         *  Constant: '<S236>/Constant'
         *  Product: '<S236>/Product'
         */
        if (rtb_Add4_d > 0.0F) {
          rtb_TmpSignalConversionAtMath_c[0] = rtb_MathFunction_f_idx_1;
          rtb_TmpSignalConversionAtMath_c[1] = rtb_Add3_f;
          rtb_TmpSignalConversionAtMath_c[2] = rtb_Add4_d;
        } else {
          rtb_TmpSignalConversionAtMath_c[0] = 0.0F;
          rtb_TmpSignalConversionAtMath_c[1] = 0.0F;
          rtb_TmpSignalConversionAtMath_c[2] = 1.0F;
        }

        /* End of Switch: '<S236>/Switch' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S204>/Motion State' incorporates:
         *  Constant: '<S204>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S204>/Square'
         *  Math: '<S204>/Square1'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sqrt: '<S204>/Sqrt'
         *  Sum: '<S204>/Add'
         */
        FMS_MotionState(0.0F, sqrtf(FMS_U.INS_Out.vn * FMS_U.INS_Out.vn +
          FMS_U.INS_Out.ve * FMS_U.INS_Out.ve), &rtb_state_c,
                        &FMS_DW.sf_MotionState_n);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S203>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_ai;
        FMS_DW.SwitchCase_ActiveSubsystem_ai = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_ai = 0;
          break;

         case MotionState_Brake:
          FMS_DW.SwitchCase_ActiveSubsystem_ai = 1;
          break;

         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_ai = 2;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_ai) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_ai != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S203>/Hold Control' incorporates:
             *  ActionPort: '<S206>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S203>/Switch Case' */
            FMS_HoldControl_k_Reset(&FMS_DW.HoldControl_d);

            /* End of SystemReset for SubSystem: '<S203>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S203>/Hold Control' incorporates:
           *  ActionPort: '<S206>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl_m(FMS_U.INS_Out.x_R, FMS_U.INS_Out.y_R,
                            FMS_U.INS_Out.psi, FMS_B.Merge_n,
                            &FMS_ConstB.HoldControl_d, &FMS_DW.HoldControl_d);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S203>/Hold Control' */
          break;

         case 1:
          /* Outputs for IfAction SubSystem: '<S203>/Brake Control' incorporates:
           *  ActionPort: '<S205>/Action Port'
           */
          FMS_BrakeControl_h(FMS_B.Merge_n);

          /* End of Outputs for SubSystem: '<S203>/Brake Control' */
          break;

         case 2:
          if (FMS_DW.SwitchCase_ActiveSubsystem_ai != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S203>/Move Control' incorporates:
             *  ActionPort: '<S207>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S203>/Switch Case' */
            FMS_MoveControl_i_Reset(&FMS_DW.MoveControl_c);

            /* End of SystemReset for SubSystem: '<S203>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S203>/Move Control' incorporates:
           *  ActionPort: '<S207>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl_j(FMS_U.Pilot_Cmd.stick_pitch,
                            FMS_U.Pilot_Cmd.stick_roll, FMS_B.Merge_n,
                            &FMS_ConstB.MoveControl_c, &FMS_DW.MoveControl_c);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S203>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S203>/Switch Case' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S194>/Motion Status' incorporates:
         *  Abs: '<S194>/Abs'
         *  Constant: '<S194>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        FMS_MotionStatus(0.0F, fabsf(FMS_U.INS_Out.vd), &rtb_state_c,
                         &FMS_DW.sf_MotionStatus_jt);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S193>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_e;
        FMS_DW.SwitchCase_ActiveSubsystem_e = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_e = 0;
          break;

         case MotionState_Brake:
          FMS_DW.SwitchCase_ActiveSubsystem_e = 1;
          break;

         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_e = 2;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_e) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_e != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S193>/Hold Control' incorporates:
             *  ActionPort: '<S196>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S193>/Switch Case' */
            FMS_HoldControl_Reset(&FMS_DW.HoldControl_a);

            /* End of SystemReset for SubSystem: '<S193>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S193>/Hold Control' incorporates:
           *  ActionPort: '<S196>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl(FMS_U.INS_Out.h_R, &FMS_B.Merge_e3,
                          &FMS_DW.HoldControl_a);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S193>/Hold Control' */
          break;

         case 1:
          /* Outputs for IfAction SubSystem: '<S193>/Brake Control' incorporates:
           *  ActionPort: '<S195>/Action Port'
           */
          FMS_BrakeControl(&FMS_B.Merge_e3);

          /* End of Outputs for SubSystem: '<S193>/Brake Control' */
          break;

         case 2:
          if (FMS_DW.SwitchCase_ActiveSubsystem_e != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S193>/Move Control' incorporates:
             *  ActionPort: '<S197>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S193>/Switch Case' */
            FMS_MoveControl_Reset(&FMS_DW.MoveControl_m);

            /* End of SystemReset for SubSystem: '<S193>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S193>/Move Control' incorporates:
           *  ActionPort: '<S197>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl(FMS_U.Pilot_Cmd.stick_throttle, &FMS_B.Merge_e3,
                          &FMS_ConstB.MoveControl_m, &FMS_DW.MoveControl_m);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S193>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S193>/Switch Case' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S182>/Sum' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Gain_hc = FMS_B.Cmd_In.sp_waypoint[0] - FMS_U.INS_Out.x_R;
        rtb_MathFunction_p_idx_1 = FMS_B.Cmd_In.sp_waypoint[1] -
          FMS_U.INS_Out.y_R;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Sqrt: '<S188>/Sqrt' incorporates:
         *  Math: '<S188>/Square'
         *  Sum: '<S182>/Sum'
         *  Sum: '<S188>/Sum of Elements'
         */
        rtb_Add4_d = sqrtf(rtb_MathFunction_p_idx_1 * rtb_MathFunction_p_idx_1 +
                           rtb_Gain_hc * rtb_Gain_hc);

        /* Relay: '<S182>/Relay' */
        if (rtb_Add4_d >= 2.0F * FMS_PARAM.MC_ACCEPT_R) {
          FMS_DW.Relay_Mode = true;
        } else {
          if (rtb_Add4_d <= FMS_PARAM.MC_ACCEPT_R) {
            FMS_DW.Relay_Mode = false;
          }
        }

        /* Switch: '<S158>/Switch' incorporates:
         *  Relay: '<S182>/Relay'
         *  Switch: '<S182>/Switch'
         */
        if (rtb_Compare_on) {
          /* Saturate: '<S203>/Saturation1' */
          if (FMS_B.Merge_n[0] > FMS_PARAM.MC_VEL_XY_LIM) {
            rtb_Add4_d = FMS_PARAM.MC_VEL_XY_LIM;
          } else if (FMS_B.Merge_n[0] < -FMS_PARAM.MC_VEL_XY_LIM) {
            rtb_Add4_d = -FMS_PARAM.MC_VEL_XY_LIM;
          } else {
            rtb_Add4_d = FMS_B.Merge_n[0];
          }

          if (FMS_B.Merge_n[1] > FMS_PARAM.MC_VEL_XY_LIM) {
            rtb_MathFunction_f_idx_1 = FMS_PARAM.MC_VEL_XY_LIM;
          } else if (FMS_B.Merge_n[1] < -FMS_PARAM.MC_VEL_XY_LIM) {
            rtb_MathFunction_f_idx_1 = -FMS_PARAM.MC_VEL_XY_LIM;
          } else {
            rtb_MathFunction_f_idx_1 = FMS_B.Merge_n[1];
          }

          /* End of Saturate: '<S203>/Saturation1' */

          /* Saturate: '<S193>/Saturation1' */
          if (FMS_B.Merge_e3 > FMS_PARAM.MC_VEL_Z_LIM) {
            rtb_MathFunction_f_idx_2 = FMS_PARAM.MC_VEL_Z_LIM;
          } else if (FMS_B.Merge_e3 < -FMS_PARAM.MC_VEL_Z_LIM) {
            rtb_MathFunction_f_idx_2 = -FMS_PARAM.MC_VEL_Z_LIM;
          } else {
            rtb_MathFunction_f_idx_2 = FMS_B.Merge_e3;
          }

          /* End of Saturate: '<S193>/Saturation1' */
        } else {
          if (FMS_DW.Relay_Mode) {
            /* SignalConversion: '<S239>/ConcatBufferAtVector Concatenate2In3' incorporates:
             *  Constant: '<S239>/Constant4'
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[5] = 0.0F;

            /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
            /* Gain: '<S238>/Gain' incorporates:
             *  DiscreteIntegrator: '<S232>/Discrete-Time Integrator'
             *  Inport: '<Root>/INS_Out'
             *  SignalConversion: '<S31>/Signal Copy1'
             *  Sum: '<S232>/Add'
             *  Switch: '<S182>/Switch'
             */
            rtb_MathFunction_p_idx_0 = -(FMS_U.INS_Out.psi - FMS_DW.l1_heading);

            /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

            /* Trigonometry: '<S239>/Trigonometric Function3' incorporates:
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[4] = arm_cos_f32(rtb_MathFunction_p_idx_0);

            /* Gain: '<S239>/Gain' incorporates:
             *  Switch: '<S182>/Switch'
             *  Trigonometry: '<S239>/Trigonometric Function2'
             */
            rtb_Transpose[3] = -arm_sin_f32(rtb_MathFunction_p_idx_0);

            /* SignalConversion: '<S239>/ConcatBufferAtVector Concatenate1In3' incorporates:
             *  Constant: '<S239>/Constant3'
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[2] = 0.0F;

            /* Trigonometry: '<S239>/Trigonometric Function' incorporates:
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[1] = arm_sin_f32(rtb_MathFunction_p_idx_0);

            /* Trigonometry: '<S239>/Trigonometric Function1' incorporates:
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[0] = arm_cos_f32(rtb_MathFunction_p_idx_0);

            /* SignalConversion: '<S239>/ConcatBufferAtVector ConcatenateIn3' incorporates:
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_d[0];
            rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_d[1];
            rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_d[2];

            /* Sum: '<S234>/Sum of Elements' incorporates:
             *  Switch: '<S182>/Switch'
             */
            rtb_Sum_k_tmp += rtb_Subtract3_bq;

            /* Math: '<S234>/Math Function1' incorporates:
             *  Sum: '<S234>/Sum of Elements'
             *  Switch: '<S182>/Switch'
             *
             * About '<S234>/Math Function1':
             *  Operator: sqrt
             */
            if (rtb_Sum_k_tmp < 0.0F) {
              rtb_MathFunction_p_idx_0 = -sqrtf(fabsf(rtb_Sum_k_tmp));
            } else {
              rtb_MathFunction_p_idx_0 = sqrtf(rtb_Sum_k_tmp);
            }

            /* End of Math: '<S234>/Math Function1' */

            /* Switch: '<S234>/Switch' incorporates:
             *  Constant: '<S234>/Constant'
             *  Product: '<S234>/Product'
             *  Switch: '<S182>/Switch'
             */
            if (rtb_MathFunction_p_idx_0 <= 0.0F) {
              rtb_Add3_f = 0.0F;
              rtb_MathFunction_f_idx_1 = 0.0F;
              rtb_MathFunction_p_idx_0 = 1.0F;
            }

            /* End of Switch: '<S234>/Switch' */

            /* Product: '<S230>/Multiply2' incorporates:
             *  Product: '<S234>/Divide'
             *  Switch: '<S182>/Switch'
             */
            rtb_Add3_f = rtb_Add3_f / rtb_MathFunction_p_idx_0 *
              rtb_Integrator1_a;
            rtb_MathFunction_f_idx_1 = rtb_MathFunction_f_idx_1 /
              rtb_MathFunction_p_idx_0 * rtb_Integrator1_a;
            for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++)
            {
              rtb_Transpose_0[rtb_Compare_bv_0] = rtb_Transpose[rtb_Compare_bv_0
                + 3] * rtb_MathFunction_f_idx_1 + rtb_Transpose[rtb_Compare_bv_0]
                * rtb_Add3_f;
            }

            /* Switch: '<S182>/Switch' incorporates:
             *  Product: '<S178>/Multiply'
             */
            rtb_Add4_d = rtb_Transpose_0[0];
            rtb_MathFunction_f_idx_1 = rtb_Transpose_0[1];
          } else {
            /* SignalConversion: '<S189>/ConcatBufferAtVector ConcatenateIn3' incorporates:
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3_p[0];
            rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3_p[1];
            rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3_p[2];

            /* SignalConversion: '<S189>/ConcatBufferAtVector Concatenate2In3' incorporates:
             *  Constant: '<S189>/Constant4'
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[5] = 0.0F;

            /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
            /* Trigonometry: '<S189>/Trigonometric Function3' incorporates:
             *  Gain: '<S186>/Gain'
             *  Inport: '<Root>/INS_Out'
             *  SignalConversion: '<S31>/Signal Copy1'
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[4] = arm_cos_f32(-FMS_U.INS_Out.psi);

            /* Gain: '<S189>/Gain' incorporates:
             *  Gain: '<S186>/Gain'
             *  Inport: '<Root>/INS_Out'
             *  SignalConversion: '<S31>/Signal Copy1'
             *  Switch: '<S182>/Switch'
             *  Trigonometry: '<S189>/Trigonometric Function2'
             */
            rtb_Transpose[3] = -arm_sin_f32(-FMS_U.INS_Out.psi);

            /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

            /* SignalConversion: '<S189>/ConcatBufferAtVector Concatenate1In3' incorporates:
             *  Constant: '<S189>/Constant3'
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[2] = 0.0F;

            /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
            /* Trigonometry: '<S189>/Trigonometric Function' incorporates:
             *  Gain: '<S186>/Gain'
             *  Inport: '<Root>/INS_Out'
             *  SignalConversion: '<S31>/Signal Copy1'
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[1] = arm_sin_f32(-FMS_U.INS_Out.psi);

            /* Trigonometry: '<S189>/Trigonometric Function1' incorporates:
             *  Gain: '<S186>/Gain'
             *  Inport: '<Root>/INS_Out'
             *  SignalConversion: '<S31>/Signal Copy1'
             *  Switch: '<S182>/Switch'
             */
            rtb_Transpose[0] = arm_cos_f32(-FMS_U.INS_Out.psi);

            /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

            /* Saturate: '<S182>/Saturation1' incorporates:
             *  Switch: '<S182>/Switch'
             */
            rtb_Sum_k_tmp = FMS_PARAM.MC_VEL_XY_LIM / 5.0F;
            rtb_MathFunction_p_idx_0 = -FMS_PARAM.MC_VEL_XY_LIM / 5.0F;
            for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++)
            {
              rtb_Transpose_0[rtb_Compare_bv_0] = rtb_Transpose[rtb_Compare_bv_0
                + 3] * rtb_MathFunction_p_idx_1 + rtb_Transpose[rtb_Compare_bv_0]
                * rtb_Gain_hc;
            }

            /* Saturate: '<S182>/Saturation1' incorporates:
             *  Gain: '<S182>/Gain2'
             *  Product: '<S182>/Multiply'
             *  Sum: '<S182>/Sum'
             *  Switch: '<S182>/Switch'
             */
            rtb_Add4_d = FMS_PARAM.MC_XY_P * rtb_Transpose_0[0];
            if (rtb_Add4_d > rtb_Sum_k_tmp) {
              rtb_Add4_d = rtb_Sum_k_tmp;
            } else {
              if (rtb_Add4_d < rtb_MathFunction_p_idx_0) {
                rtb_Add4_d = rtb_MathFunction_p_idx_0;
              }
            }

            rtb_MathFunction_f_idx_1 = FMS_PARAM.MC_XY_P * rtb_Transpose_0[1];
            if (rtb_MathFunction_f_idx_1 > rtb_Sum_k_tmp) {
              rtb_MathFunction_f_idx_1 = rtb_Sum_k_tmp;
            } else {
              if (rtb_MathFunction_f_idx_1 < rtb_MathFunction_p_idx_0) {
                rtb_MathFunction_f_idx_1 = rtb_MathFunction_p_idx_0;
              }
            }
          }

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* Sum: '<S181>/Sum1' incorporates:
           *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
           */
          rtb_Gain_hc = FMS_B.Cmd_In.sp_waypoint[0] - FMS_B.Cmd_In.cur_waypoint
            [0];
          rtb_MathFunction_p_idx_1 = FMS_B.Cmd_In.sp_waypoint[1] -
            FMS_B.Cmd_In.cur_waypoint[1];

          /* Sum: '<S181>/Sum' incorporates:
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
           */
          rtb_Add3_f = FMS_U.INS_Out.x_R - FMS_B.Cmd_In.cur_waypoint[0];
          rtb_Subtract3_bq = FMS_U.INS_Out.y_R - FMS_B.Cmd_In.cur_waypoint[1];

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* Product: '<S181>/Divide' incorporates:
           *  Math: '<S183>/Square'
           *  Math: '<S184>/Square'
           *  Sqrt: '<S183>/Sqrt'
           *  Sqrt: '<S184>/Sqrt'
           *  Sum: '<S181>/Sum'
           *  Sum: '<S181>/Sum1'
           *  Sum: '<S183>/Sum of Elements'
           *  Sum: '<S184>/Sum of Elements'
           */
          rtb_Add3_f = sqrtf(rtb_Add3_f * rtb_Add3_f + rtb_Subtract3_bq *
                             rtb_Subtract3_bq) / sqrtf(rtb_Gain_hc * rtb_Gain_hc
            + rtb_MathFunction_p_idx_1 * rtb_MathFunction_p_idx_1);

          /* Saturate: '<S181>/Saturation' */
          if (rtb_Add3_f > 1.0F) {
            rtb_Add3_f = 1.0F;
          } else {
            if (rtb_Add3_f < 0.0F) {
              rtb_Add3_f = 0.0F;
            }
          }

          /* End of Saturate: '<S181>/Saturation' */

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* Gain: '<S171>/Gain' incorporates:
           *  Inport: '<Root>/INS_Out'
           *  Product: '<S181>/Multiply'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
           *  Sum: '<S171>/Sum2'
           *  Sum: '<S181>/Add'
           *  Sum: '<S181>/Subtract'
           */
          rtb_MathFunction_f_idx_2 = (FMS_U.INS_Out.h_R -
            ((FMS_B.Cmd_In.sp_waypoint[2] - FMS_B.Cmd_In.cur_waypoint[2]) *
             rtb_Add3_f + FMS_B.Cmd_In.cur_waypoint[2])) * FMS_PARAM.MC_Z_P;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* Saturate: '<S171>/Saturation1' */
          if (rtb_MathFunction_f_idx_2 > FMS_PARAM.MC_TAKEOFF_SPEED) {
            rtb_MathFunction_f_idx_2 = FMS_PARAM.MC_TAKEOFF_SPEED;
          } else {
            if (rtb_MathFunction_f_idx_2 < -FMS_PARAM.MC_LAND_SPEED) {
              rtb_MathFunction_f_idx_2 = -FMS_PARAM.MC_LAND_SPEED;
            }
          }

          /* End of Saturate: '<S171>/Saturation1' */
        }

        /* Delay: '<S160>/Delay' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if (FMS_DW.icLoad_k != 0) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_DW.Delay_DSTATE_h = FMS_U.INS_Out.psi;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        }

        /* DiscreteIntegrator: '<S162>/Integrator1' incorporates:
         *  Delay: '<S160>/Delay'
         */
        if (FMS_DW.Integrator1_IC_LOADING != 0) {
          FMS_DW.Integrator1_DSTATE_pf = FMS_DW.Delay_DSTATE_h;
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Math: '<S166>/Rem' incorporates:
         *  Constant: '<S166>/Constant1'
         *  DiscreteIntegrator: '<S162>/Integrator1'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sum: '<S161>/Sum'
         */
        B = rt_remf(FMS_DW.Integrator1_DSTATE_pf - FMS_U.INS_Out.psi,
                    6.28318548F);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Switch: '<S166>/Switch' incorporates:
         *  Abs: '<S166>/Abs'
         *  Constant: '<S166>/Constant'
         *  Constant: '<S167>/Constant'
         *  Product: '<S166>/Multiply'
         *  RelationalOperator: '<S167>/Compare'
         *  Sum: '<S166>/Add'
         */
        if (fabsf(B) > 3.14159274F) {
          /* Signum: '<S166>/Sign' */
          if (B < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else if (B > 0.0F) {
            rtb_Add3_f = 1.0F;
          } else {
            rtb_Add3_f = B;
          }

          /* End of Signum: '<S166>/Sign' */
          B -= 6.28318548F * rtb_Add3_f;
        }

        /* End of Switch: '<S166>/Switch' */

        /* Gain: '<S161>/Gain2' */
        B *= FMS_PARAM.MC_YAW_P;

        /* Saturate: '<S161>/Saturation' */
        if (B > FMS_PARAM.MC_YAWRATE_LIM) {
          B = FMS_PARAM.MC_YAWRATE_LIM;
        } else {
          if (B < -FMS_PARAM.MC_YAWRATE_LIM) {
            B = -FMS_PARAM.MC_YAWRATE_LIM;
          }
        }

        /* End of Saturate: '<S161>/Saturation' */

        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S156>/Bus Assignment'
         *  Constant: '<S156>/Constant'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S156>/Bus Assignment' incorporates:
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_l;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_b;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion2_by;
        FMS_Y.FMS_Out.u_cmd = rtb_Add4_d;
        FMS_Y.FMS_Out.v_cmd = rtb_MathFunction_f_idx_1;
        FMS_Y.FMS_Out.w_cmd = rtb_MathFunction_f_idx_2;
        FMS_Y.FMS_Out.psi_rate_cmd = B;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S224>/Sum of Elements' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S224>/Math Function'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Sum_k_tmp = FMS_U.INS_Out.vn * FMS_U.INS_Out.vn + FMS_U.INS_Out.ve *
          FMS_U.INS_Out.ve;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Math: '<S224>/Math Function1' incorporates:
         *  Sum: '<S224>/Sum of Elements'
         *
         * About '<S224>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Sum_k_tmp < 0.0F) {
          B = -sqrtf(fabsf(rtb_Sum_k_tmp));
        } else {
          B = sqrtf(rtb_Sum_k_tmp);
        }

        /* End of Math: '<S224>/Math Function1' */

        /* Switch: '<S224>/Switch' incorporates:
         *  Constant: '<S224>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Product: '<S224>/Product'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        if (B > 0.0F) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          rtb_Add4_d = FMS_U.INS_Out.vn;
          rtb_MathFunction_f_idx_1 = FMS_U.INS_Out.ve;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          rtb_MathFunction_f_idx_2 = B;
        } else {
          rtb_Add4_d = 0.0F;
          rtb_MathFunction_f_idx_1 = 0.0F;
          rtb_MathFunction_f_idx_2 = 1.0F;
        }

        /* End of Switch: '<S224>/Switch' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S178>/Sum1' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Switch_mp_idx_1 = FMS_B.Cmd_In.sp_waypoint[0] - FMS_U.INS_Out.x_R;
        rtb_Switch_mp_idx_0 = FMS_B.Cmd_In.sp_waypoint[1] - FMS_U.INS_Out.y_R;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Sum: '<S237>/Sum of Elements' incorporates:
         *  Math: '<S237>/Math Function'
         *  Sum: '<S178>/Sum1'
         */
        rtb_Sum_k_tmp = rtb_Switch_mp_idx_0 * rtb_Switch_mp_idx_0 +
          rtb_Switch_mp_idx_1 * rtb_Switch_mp_idx_1;

        /* Math: '<S237>/Math Function1' incorporates:
         *  Sum: '<S237>/Sum of Elements'
         *
         * About '<S237>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Sum_k_tmp < 0.0F) {
          B = -sqrtf(fabsf(rtb_Sum_k_tmp));
        } else {
          B = sqrtf(rtb_Sum_k_tmp);
        }

        /* End of Math: '<S237>/Math Function1' */

        /* Switch: '<S237>/Switch' incorporates:
         *  Constant: '<S237>/Constant'
         *  Product: '<S237>/Product'
         */
        if (B > 0.0F) {
          rtb_Switch_mp_idx_2 = B;
        } else {
          rtb_Switch_mp_idx_0 = 0.0F;
          rtb_Switch_mp_idx_1 = 0.0F;
          rtb_Switch_mp_idx_2 = 1.0F;
        }

        /* End of Switch: '<S237>/Switch' */

        /* Product: '<S224>/Divide' */
        rtb_Sum_ff[0] = rtb_Add4_d / rtb_MathFunction_f_idx_2;
        rtb_Sum_ff[1] = rtb_MathFunction_f_idx_1 / rtb_MathFunction_f_idx_2;

        /* Sum: '<S227>/Sum of Elements' incorporates:
         *  Math: '<S227>/Math Function'
         *  SignalConversion: '<S227>/TmpSignal ConversionAtMath FunctionInport1'
         */
        rtb_Sum_k_tmp = rtb_Sum_ff[1] * rtb_Sum_ff[1] + rtb_Sum_ff[0] *
          rtb_Sum_ff[0];

        /* Math: '<S227>/Math Function1' incorporates:
         *  Sum: '<S227>/Sum of Elements'
         *
         * About '<S227>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Sum_k_tmp < 0.0F) {
          B = -sqrtf(fabsf(rtb_Sum_k_tmp));
        } else {
          B = sqrtf(rtb_Sum_k_tmp);
        }

        /* End of Math: '<S227>/Math Function1' */

        /* Switch: '<S227>/Switch' incorporates:
         *  Constant: '<S227>/Constant'
         *  Product: '<S227>/Product'
         */
        if (B > 0.0F) {
          rtb_Add4_d = rtb_Sum_ff[1];
          rtb_MathFunction_f_idx_1 = rtb_Sum_ff[0];
          rtb_MathFunction_f_idx_2 = B;
        } else {
          rtb_Add4_d = 0.0F;
          rtb_MathFunction_f_idx_1 = 0.0F;
          rtb_MathFunction_f_idx_2 = 1.0F;
        }

        /* End of Switch: '<S227>/Switch' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* MATLAB Function: '<S176>/NearbyRefWP' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        FMS_NearbyRefWP(&rtb_MatrixConcatenate3[0], FMS_U.INS_Out.x_R,
                        FMS_U.INS_Out.y_R, rtb_Saturation_n, rtb_Sum_ff,
                        &rtb_Gain_hc);

        /* MATLAB Function: '<S176>/SearchL1RefWP' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Add3_f = FMS_B.Cmd_In.sp_waypoint[0] - FMS_B.Cmd_In.cur_waypoint[0];
        rtb_Subtract3_bq = FMS_B.Cmd_In.sp_waypoint[1] -
          FMS_B.Cmd_In.cur_waypoint[1];

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_Subtract3_bq = rtb_Add3_f * rtb_Add3_f + rtb_Subtract3_bq *
          rtb_Subtract3_bq;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        B = ((FMS_B.Cmd_In.sp_waypoint[0] - FMS_B.Cmd_In.cur_waypoint[0]) *
             (FMS_B.Cmd_In.cur_waypoint[0] - FMS_U.INS_Out.x_R) +
             (FMS_B.Cmd_In.sp_waypoint[1] - FMS_B.Cmd_In.cur_waypoint[1]) *
             (FMS_B.Cmd_In.cur_waypoint[1] - FMS_U.INS_Out.y_R)) * 2.0F;
        D = B * B - (((((FMS_U.INS_Out.x_R * FMS_U.INS_Out.x_R +
                         FMS_U.INS_Out.y_R * FMS_U.INS_Out.y_R) +
                        FMS_B.Cmd_In.cur_waypoint[0] *
                        FMS_B.Cmd_In.cur_waypoint[0]) +
                       FMS_B.Cmd_In.cur_waypoint[1] * FMS_B.Cmd_In.cur_waypoint
                       [1]) - (FMS_U.INS_Out.x_R * FMS_B.Cmd_In.cur_waypoint[0]
          + FMS_U.INS_Out.y_R * FMS_B.Cmd_In.cur_waypoint[1]) * 2.0F) -
                     rtb_Saturation_n * rtb_Saturation_n) * (4.0F *
          rtb_Subtract3_bq);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_Add3_f = -1.0F;
        rtb_MathFunction_p_idx_0 = 0.0F;
        rtb_MathFunction_p_idx_1 = 0.0F;
        guard1 = false;
        if (D > 0.0F) {
          u1_tmp = sqrtf(D);
          D = (-B + u1_tmp) / (2.0F * rtb_Subtract3_bq);
          rtb_Subtract3_bq = (-B - u1_tmp) / (2.0F * rtb_Subtract3_bq);
          if ((D >= 0.0F) && (D <= 1.0F) && (rtb_Subtract3_bq >= 0.0F) &&
              (rtb_Subtract3_bq <= 1.0F)) {
            rtb_Add3_f = fmaxf(D, rtb_Subtract3_bq);
            guard1 = true;
          } else if ((D >= 0.0F) && (D <= 1.0F)) {
            rtb_Add3_f = D;
            guard1 = true;
          } else {
            if ((rtb_Subtract3_bq >= 0.0F) && (rtb_Subtract3_bq <= 1.0F)) {
              rtb_Add3_f = rtb_Subtract3_bq;
              guard1 = true;
            }
          }
        } else {
          if (D == 0.0F) {
            D = -B / (2.0F * rtb_Subtract3_bq);
            if ((D >= 0.0F) && (D <= 1.0F)) {
              rtb_Add3_f = D;
              guard1 = true;
            }
          }
        }

        if (guard1) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          rtb_MathFunction_p_idx_0 = (FMS_B.Cmd_In.sp_waypoint[0] -
            FMS_B.Cmd_In.cur_waypoint[0]) * rtb_Add3_f +
            FMS_B.Cmd_In.cur_waypoint[0];
          rtb_MathFunction_p_idx_1 = (FMS_B.Cmd_In.sp_waypoint[1] -
            FMS_B.Cmd_In.cur_waypoint[1]) * rtb_Add3_f +
            FMS_B.Cmd_In.cur_waypoint[1];

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* MATLAB Function: '<S176>/OutRegionRegWP' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         */
        rtb_Switch_f3_idx_1 = FMS_B.Cmd_In.sp_waypoint[0] -
          FMS_B.Cmd_In.cur_waypoint[0];
        rtb_Sum_k_tmp = FMS_B.Cmd_In.sp_waypoint[1] - FMS_B.Cmd_In.cur_waypoint
          [1];
        rtb_Subtract3_bq = ((FMS_U.INS_Out.y_R - FMS_B.Cmd_In.cur_waypoint[1]) *
                            rtb_Sum_k_tmp + (FMS_U.INS_Out.x_R -
          FMS_B.Cmd_In.cur_waypoint[0]) * rtb_Switch_f3_idx_1) /
          (rtb_Switch_f3_idx_1 * rtb_Switch_f3_idx_1 + rtb_Sum_k_tmp *
           rtb_Sum_k_tmp);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_FixPtRelationalOperator_me = (rtb_Subtract3_bq <= 0.0F);
        rtb_LogicalOperator_a4 = (rtb_Subtract3_bq >= 1.0F);
        if (rtb_FixPtRelationalOperator_me) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          D = FMS_B.Cmd_In.cur_waypoint[0];

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        } else if (rtb_LogicalOperator_a4) {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          D = FMS_B.Cmd_In.sp_waypoint[0];

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        } else {
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          D = rtb_Subtract3_bq * rtb_Switch_f3_idx_1 +
            FMS_B.Cmd_In.cur_waypoint[0];

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        }

        /* Switch: '<S176>/Switch1' incorporates:
         *  Constant: '<S217>/Constant'
         *  RelationalOperator: '<S217>/Compare'
         */
        if (rtb_Gain_hc <= 0.0F) {
          /* Switch: '<S176>/Switch' incorporates:
           *  Constant: '<S216>/Constant'
           *  MATLAB Function: '<S176>/SearchL1RefWP'
           *  RelationalOperator: '<S216>/Compare'
           */
          if (rtb_Add3_f >= 0.0F) {
            rtb_Sum_ff[0] = rtb_MathFunction_p_idx_0;
            rtb_Sum_ff[1] = rtb_MathFunction_p_idx_1;
          } else {
            rtb_Sum_ff[0] = D;

            /* MATLAB Function: '<S176>/OutRegionRegWP' incorporates:
             *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
             */
            if (rtb_FixPtRelationalOperator_me) {
              /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
              rtb_Sum_ff[1] = FMS_B.Cmd_In.cur_waypoint[1];

              /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
            } else if (rtb_LogicalOperator_a4) {
              /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
              rtb_Sum_ff[1] = FMS_B.Cmd_In.sp_waypoint[1];

              /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
            } else {
              /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
              rtb_Sum_ff[1] = rtb_Subtract3_bq * rtb_Sum_k_tmp +
                FMS_B.Cmd_In.cur_waypoint[1];

              /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
            }
          }

          /* End of Switch: '<S176>/Switch' */
        }

        /* End of Switch: '<S176>/Switch1' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S177>/Subtract' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Gain_hc = rtb_Sum_ff[0] - FMS_U.INS_Out.x_R;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        rtb_Sum_ff[0] = rtb_Gain_hc;
        rtb_Subtract3_bq = rtb_Gain_hc * rtb_Gain_hc;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sum: '<S177>/Subtract' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S225>/Math Function'
         *  SignalConversion: '<S31>/Signal Copy1'
         */
        rtb_Gain_hc = rtb_Sum_ff[1] - FMS_U.INS_Out.y_R;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Math: '<S225>/Math Function' incorporates:
         *  Math: '<S223>/Square'
         */
        rtb_Sum_k_tmp = rtb_Gain_hc * rtb_Gain_hc;

        /* Sum: '<S225>/Sum of Elements' incorporates:
         *  Math: '<S225>/Math Function'
         */
        rtb_Subtract3_bq += rtb_Sum_k_tmp;

        /* Math: '<S225>/Math Function1' incorporates:
         *  Sum: '<S225>/Sum of Elements'
         *
         * About '<S225>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Subtract3_bq < 0.0F) {
          B = -sqrtf(fabsf(rtb_Subtract3_bq));
        } else {
          B = sqrtf(rtb_Subtract3_bq);
        }

        /* End of Math: '<S225>/Math Function1' */

        /* Switch: '<S225>/Switch' incorporates:
         *  Constant: '<S225>/Constant'
         *  Product: '<S225>/Product'
         */
        if (B > 0.0F) {
          rtb_MatrixConcatenate3[0] = rtb_Sum_ff[0];
          rtb_MatrixConcatenate3[1] = rtb_Gain_hc;
          rtb_MatrixConcatenate3[2] = B;
        } else {
          rtb_MatrixConcatenate3[0] = 0.0F;
          rtb_MatrixConcatenate3[1] = 0.0F;
          rtb_MatrixConcatenate3[2] = 1.0F;
        }

        /* End of Switch: '<S225>/Switch' */

        /* Product: '<S225>/Divide' */
        rtb_MathFunction_h_idx_0 = rtb_MatrixConcatenate3[0] /
          rtb_MatrixConcatenate3[2];
        rtb_MathFunction_h_idx_1 = rtb_MatrixConcatenate3[1] /
          rtb_MatrixConcatenate3[2];

        /* Sum: '<S228>/Sum of Elements' incorporates:
         *  Math: '<S228>/Math Function'
         *  SignalConversion: '<S228>/TmpSignal ConversionAtMath FunctionInport1'
         */
        rtb_Subtract3_bq = rtb_MathFunction_h_idx_1 * rtb_MathFunction_h_idx_1 +
          rtb_MathFunction_h_idx_0 * rtb_MathFunction_h_idx_0;

        /* Math: '<S228>/Math Function1' incorporates:
         *  Sum: '<S228>/Sum of Elements'
         *
         * About '<S228>/Math Function1':
         *  Operator: sqrt
         */
        if (rtb_Subtract3_bq < 0.0F) {
          B = -sqrtf(fabsf(rtb_Subtract3_bq));
        } else {
          B = sqrtf(rtb_Subtract3_bq);
        }

        /* End of Math: '<S228>/Math Function1' */

        /* Switch: '<S228>/Switch' incorporates:
         *  Constant: '<S228>/Constant'
         *  Product: '<S228>/Product'
         */
        if (B > 0.0F) {
          rtb_MatrixConcatenate3[0] = rtb_MathFunction_h_idx_1;
          rtb_MatrixConcatenate3[1] = rtb_MathFunction_h_idx_0;
          rtb_MatrixConcatenate3[2] = B;
        } else {
          rtb_MatrixConcatenate3[0] = 0.0F;
          rtb_MatrixConcatenate3[1] = 0.0F;
          rtb_MatrixConcatenate3[2] = 1.0F;
        }

        /* End of Switch: '<S228>/Switch' */

        /* Product: '<S228>/Divide' */
        rtb_MathFunction_h_idx_0 = rtb_MatrixConcatenate3[0] /
          rtb_MatrixConcatenate3[2];

        /* Math: '<S223>/Square' */
        rtb_Subtract3_bq = rtb_Sum_ff[0] * rtb_Sum_ff[0];

        /* Product: '<S237>/Divide' */
        rtb_MathFunction_p_idx_0 = rtb_Switch_mp_idx_0 / rtb_Switch_mp_idx_2;

        /* Product: '<S236>/Divide' */
        D = rtb_TmpSignalConversionAtMath_c[0] /
          rtb_TmpSignalConversionAtMath_c[2];
        rtb_Sum_ff[0] = rtb_Add4_d / rtb_MathFunction_f_idx_2;

        /* Product: '<S228>/Divide' incorporates:
         *  Product: '<S227>/Divide'
         */
        rtb_MathFunction_h_idx_1 = rtb_MatrixConcatenate3[1] /
          rtb_MatrixConcatenate3[2];

        /* Product: '<S227>/Divide' */
        rtb_Gain_hc = rtb_MathFunction_f_idx_1 / rtb_MathFunction_f_idx_2;

        /* Product: '<S237>/Divide' */
        rtb_MathFunction_p_idx_1 = rtb_Switch_mp_idx_1 / rtb_Switch_mp_idx_2;

        /* Product: '<S236>/Divide' */
        rtb_Add4_d = rtb_TmpSignalConversionAtMath_c[1] /
          rtb_TmpSignalConversionAtMath_c[2];

        /* Sum: '<S235>/Subtract' incorporates:
         *  Product: '<S235>/Multiply'
         *  Product: '<S235>/Multiply1'
         */
        B = rtb_MathFunction_p_idx_0 * rtb_Add4_d - rtb_MathFunction_p_idx_1 * D;

        /* Signum: '<S231>/Sign1' */
        if (B < 0.0F) {
          B = -1.0F;
        } else {
          if (B > 0.0F) {
            B = 1.0F;
          }
        }

        /* End of Signum: '<S231>/Sign1' */

        /* Switch: '<S231>/Switch2' incorporates:
         *  Constant: '<S231>/Constant4'
         */
        if (B == 0.0F) {
          B = 1.0F;
        }

        /* End of Switch: '<S231>/Switch2' */

        /* DotProduct: '<S231>/Dot Product' */
        rtb_Switch_f3_idx_1 = D * rtb_MathFunction_p_idx_0 + rtb_Add4_d *
          rtb_MathFunction_p_idx_1;

        /* Trigonometry: '<S231>/Acos' incorporates:
         *  DotProduct: '<S231>/Dot Product'
         */
        if (rtb_Switch_f3_idx_1 > 1.0F) {
          rtb_Switch_f3_idx_1 = 1.0F;
        } else {
          if (rtb_Switch_f3_idx_1 < -1.0F) {
            rtb_Switch_f3_idx_1 = -1.0F;
          }
        }

        /* Product: '<S231>/Multiply' incorporates:
         *  Trigonometry: '<S231>/Acos'
         */
        B *= acosf(rtb_Switch_f3_idx_1);

        /* Abs: '<S178>/Abs' */
        B = fabsf(B);

        /* RelationalOperator: '<S229>/Compare' incorporates:
         *  Constant: '<S229>/Constant'
         *  Delay: '<S178>/Delay1'
         */
        FMS_DW.Delay1_DSTATE = (B > 1.57079637F);

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Sqrt: '<S222>/Sqrt' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S222>/Square'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sum: '<S222>/Sum of Elements'
         */
        rtb_Add3_f = sqrtf(FMS_U.INS_Out.vn * FMS_U.INS_Out.vn +
                           FMS_U.INS_Out.ve * FMS_U.INS_Out.ve);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Math: '<S177>/Square' */
        rtb_Add4_d = rtb_Add3_f * rtb_Add3_f;

        /* Sum: '<S226>/Subtract' incorporates:
         *  Product: '<S226>/Multiply'
         *  Product: '<S226>/Multiply1'
         */
        rtb_Add3_f = rtb_MathFunction_h_idx_0 * rtb_Gain_hc -
          rtb_MathFunction_h_idx_1 * rtb_Sum_ff[0];

        /* Signum: '<S221>/Sign1' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S221>/Sign1' */

        /* Switch: '<S221>/Switch2' incorporates:
         *  Constant: '<S221>/Constant4'
         */
        if (rtb_Add3_f == 0.0F) {
          rtb_Add3_f = 1.0F;
        }

        /* End of Switch: '<S221>/Switch2' */

        /* DotProduct: '<S221>/Dot Product' */
        rtb_Gain_hc = rtb_Sum_ff[0] * rtb_MathFunction_h_idx_0 + rtb_Gain_hc *
          rtb_MathFunction_h_idx_1;

        /* Trigonometry: '<S221>/Acos' incorporates:
         *  DotProduct: '<S221>/Dot Product'
         */
        if (rtb_Gain_hc > 1.0F) {
          rtb_Gain_hc = 1.0F;
        } else {
          if (rtb_Gain_hc < -1.0F) {
            rtb_Gain_hc = -1.0F;
          }
        }

        /* Product: '<S221>/Multiply' incorporates:
         *  Trigonometry: '<S221>/Acos'
         */
        rtb_Add3_f *= acosf(rtb_Gain_hc);

        /* Saturate: '<S177>/Saturation' */
        if (rtb_Add3_f > 1.57079637F) {
          rtb_Add3_f = 1.57079637F;
        } else {
          if (rtb_Add3_f < -1.57079637F) {
            rtb_Add3_f = -1.57079637F;
          }
        }

        /* End of Saturate: '<S177>/Saturation' */

        /* Switch: '<S233>/Switch2' incorporates:
         *  Constant: '<S178>/Constant1'
         *  RelationalOperator: '<S233>/LowerRelop1'
         *  RelationalOperator: '<S233>/UpperRelop'
         *  Switch: '<S233>/Switch'
         */
        if (rtb_Integrator1_a > rtb_Switch2_m) {
          rtb_Integrator1_a = rtb_Switch2_m;
        } else {
          if (rtb_Integrator1_a < 0.5F) {
            /* Switch: '<S233>/Switch' incorporates:
             *  Constant: '<S178>/Constant1'
             */
            rtb_Integrator1_a = 0.5F;
          }
        }

        /* End of Switch: '<S233>/Switch2' */

        /* Product: '<S178>/Divide1' incorporates:
         *  Constant: '<S177>/Constant'
         *  Gain: '<S177>/Gain'
         *  MinMax: '<S177>/Max'
         *  MinMax: '<S177>/Min'
         *  Product: '<S177>/Divide'
         *  Product: '<S177>/Multiply1'
         *  Sqrt: '<S223>/Sqrt'
         *  Sum: '<S223>/Sum of Elements'
         *  Trigonometry: '<S177>/Sin'
         */
        rtb_Add3_f = 2.0F * rtb_Add4_d * arm_sin_f32(rtb_Add3_f) / fminf
          (rtb_Saturation_n, fmaxf(sqrtf(rtb_Sum_k_tmp + rtb_Subtract3_bq), 0.5F))
          / rtb_Integrator1_a;

        /* Saturate: '<S178>/Saturation' */
        if (rtb_Add3_f > 0.314159274F) {
          rtb_Saturation_n = 0.314159274F;
        } else if (rtb_Add3_f < -0.314159274F) {
          rtb_Saturation_n = -0.314159274F;
        } else {
          rtb_Saturation_n = rtb_Add3_f;
        }

        /* End of Saturate: '<S178>/Saturation' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Math: '<S163>/Rem' incorporates:
         *  Constant: '<S163>/Constant1'
         *  Delay: '<S160>/Delay'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         *  Sum: '<S160>/Sum2'
         */
        rtb_Add3_f = rt_remf(FMS_B.Cmd_In.set_yaw - FMS_DW.Delay_DSTATE_h,
                             6.28318548F);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Switch: '<S163>/Switch' incorporates:
         *  Abs: '<S163>/Abs'
         *  Constant: '<S163>/Constant'
         *  Constant: '<S169>/Constant'
         *  Product: '<S163>/Multiply'
         *  RelationalOperator: '<S169>/Compare'
         *  Sum: '<S163>/Add'
         */
        if (fabsf(rtb_Add3_f) > 3.14159274F) {
          /* Signum: '<S163>/Sign' */
          if (rtb_Add3_f < 0.0F) {
            rtb_Subtract3_bq = -1.0F;
          } else if (rtb_Add3_f > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          } else {
            rtb_Subtract3_bq = rtb_Add3_f;
          }

          /* End of Signum: '<S163>/Sign' */
          rtb_Add3_f -= 6.28318548F * rtb_Subtract3_bq;
        }

        /* End of Switch: '<S163>/Switch' */

        /* Sum: '<S160>/Sum' incorporates:
         *  Delay: '<S160>/Delay'
         */
        rtb_Subtract3_bq = rtb_Add3_f + FMS_DW.Delay_DSTATE_h;

        /* Product: '<S168>/Multiply1' incorporates:
         *  Constant: '<S168>/const1'
         *  DiscreteIntegrator: '<S162>/Integrator'
         */
        rtb_Add3_f = FMS_DW.Integrator_DSTATE_i * 0.785398185F;

        /* Sum: '<S168>/Add' incorporates:
         *  DiscreteIntegrator: '<S162>/Integrator1'
         *  Sum: '<S162>/Subtract'
         */
        B = (FMS_DW.Integrator1_DSTATE_pf - rtb_Subtract3_bq) + rtb_Add3_f;

        /* Signum: '<S168>/Sign' */
        if (B < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else if (B > 0.0F) {
          rtb_Subtract3_bq = 1.0F;
        } else {
          rtb_Subtract3_bq = B;
        }

        /* End of Signum: '<S168>/Sign' */

        /* Sum: '<S168>/Add2' incorporates:
         *  Abs: '<S168>/Abs'
         *  Gain: '<S168>/Gain'
         *  Gain: '<S168>/Gain1'
         *  Product: '<S168>/Multiply2'
         *  Product: '<S168>/Multiply3'
         *  Sqrt: '<S168>/Sqrt'
         *  Sum: '<S168>/Add1'
         *  Sum: '<S168>/Subtract'
         */
        rtb_Gain_hc = (sqrtf((8.0F * fabsf(B) + FMS_ConstB.d) * FMS_ConstB.d) -
                       FMS_ConstB.d) * 0.5F * rtb_Subtract3_bq + rtb_Add3_f;

        /* Sum: '<S168>/Add4' */
        rtb_Subtract3_bq = (B - rtb_Gain_hc) + rtb_Add3_f;

        /* Sum: '<S168>/Add3' */
        rtb_Add3_f = B + FMS_ConstB.d;

        /* Sum: '<S168>/Subtract1' */
        B -= FMS_ConstB.d;

        /* Signum: '<S168>/Sign1' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S168>/Sign1' */

        /* Signum: '<S168>/Sign2' */
        if (B < 0.0F) {
          B = -1.0F;
        } else {
          if (B > 0.0F) {
            B = 1.0F;
          }
        }

        /* End of Signum: '<S168>/Sign2' */

        /* Sum: '<S168>/Add5' incorporates:
         *  Gain: '<S168>/Gain2'
         *  Product: '<S168>/Multiply4'
         *  Sum: '<S168>/Subtract2'
         */
        rtb_Gain_hc += (rtb_Add3_f - B) * 0.5F * rtb_Subtract3_bq;

        /* Sum: '<S168>/Add6' */
        rtb_Add3_f = rtb_Gain_hc + FMS_ConstB.d;

        /* Sum: '<S168>/Subtract3' */
        rtb_Subtract3_bq = rtb_Gain_hc - FMS_ConstB.d;

        /* Product: '<S168>/Divide' */
        rtb_Add4_d = rtb_Gain_hc / FMS_ConstB.d;

        /* Signum: '<S168>/Sign5' incorporates:
         *  Signum: '<S168>/Sign6'
         */
        if (rtb_Gain_hc < 0.0F) {
          rtb_Switch2_m = -1.0F;

          /* Signum: '<S168>/Sign6' */
          rtb_Sum_k_tmp = -1.0F;
        } else if (rtb_Gain_hc > 0.0F) {
          rtb_Switch2_m = 1.0F;

          /* Signum: '<S168>/Sign6' */
          rtb_Sum_k_tmp = 1.0F;
        } else {
          rtb_Switch2_m = rtb_Gain_hc;

          /* Signum: '<S168>/Sign6' */
          rtb_Sum_k_tmp = rtb_Gain_hc;
        }

        /* End of Signum: '<S168>/Sign5' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Math: '<S164>/Rem' incorporates:
         *  Constant: '<S164>/Constant1'
         *  Inport: '<Root>/INS_Out'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy3Inport1'
         *  Sum: '<S160>/Sum1'
         */
        rtb_Gain_hc = rt_remf(FMS_B.Cmd_In.set_yaw - FMS_U.INS_Out.psi,
                              6.28318548F);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Switch: '<S164>/Switch' incorporates:
         *  Abs: '<S164>/Abs'
         *  Constant: '<S164>/Constant'
         *  Constant: '<S170>/Constant'
         *  Product: '<S164>/Multiply'
         *  RelationalOperator: '<S170>/Compare'
         *  Sum: '<S164>/Add'
         */
        if (fabsf(rtb_Gain_hc) > 3.14159274F) {
          /* Signum: '<S164>/Sign' */
          if (rtb_Gain_hc < 0.0F) {
            rtb_Integrator1_a = -1.0F;
          } else if (rtb_Gain_hc > 0.0F) {
            rtb_Integrator1_a = 1.0F;
          } else {
            rtb_Integrator1_a = rtb_Gain_hc;
          }

          /* End of Signum: '<S164>/Sign' */
          rtb_Gain_hc -= 6.28318548F * rtb_Integrator1_a;
        }

        /* End of Switch: '<S164>/Switch' */

        /* Abs: '<S158>/Abs' */
        rtb_Gain_hc = fabsf(rtb_Gain_hc);

        /* Update for DiscreteIntegrator: '<S180>/Discrete-Time Integrator' incorporates:
         *  Constant: '<S172>/Constant'
         *  RelationalOperator: '<S172>/Compare'
         */
        FMS_DW.DiscreteTimeIntegrator_DSTATE_k = (uint8_T)((uint32_T)
          (rtb_Gain_hc <= 0.17453292F) + FMS_DW.DiscreteTimeIntegrator_DSTATE_k);
        if (FMS_DW.DiscreteTimeIntegrator_DSTATE_k >= 100) {
          FMS_DW.DiscreteTimeIntegrator_DSTATE_k = 100U;
        } else {
          if (FMS_DW.DiscreteTimeIntegrator_DSTATE_k <= 0) {
            FMS_DW.DiscreteTimeIntegrator_DSTATE_k = 0U;
          }
        }

        /* End of Update for DiscreteIntegrator: '<S180>/Discrete-Time Integrator' */

        /* Update for Delay: '<S178>/Delay' */
        FMS_DW.icLoad_h = 0U;

        /* Update for DiscreteIntegrator: '<S179>/Acceleration_Speed' incorporates:
         *  Constant: '<S179>/Constant'
         */
        FMS_DW.Acceleration_Speed_DSTATE += 0.004F * FMS_PARAM.MC_CRUISE_ACC;
        FMS_DW.Acceleration_Speed_PrevResetSta = (int8_T)rtb_Compare_on;

        /* Update for DiscreteIntegrator: '<S232>/Discrete-Time Integrator' */
        FMS_DW.l1_heading += 0.004F * rtb_Saturation_n;
        FMS_DW.DiscreteTimeIntegrator_PrevRese = (int8_T)rtb_LogicalOperator_aa;

        /* Update for Delay: '<S160>/Delay' */
        FMS_DW.icLoad_k = 0U;

        /* Update for DiscreteIntegrator: '<S162>/Integrator1' incorporates:
         *  DiscreteIntegrator: '<S162>/Integrator'
         */
        FMS_DW.Integrator1_IC_LOADING = 0U;
        FMS_DW.Integrator1_DSTATE_pf += 0.004F * FMS_DW.Integrator_DSTATE_i;

        /* Signum: '<S168>/Sign3' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S168>/Sign3' */

        /* Signum: '<S168>/Sign4' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S168>/Sign4' */

        /* Update for DiscreteIntegrator: '<S162>/Integrator' incorporates:
         *  Constant: '<S168>/const'
         *  Gain: '<S168>/Gain3'
         *  Product: '<S168>/Multiply5'
         *  Product: '<S168>/Multiply6'
         *  Sum: '<S168>/Subtract4'
         *  Sum: '<S168>/Subtract5'
         *  Sum: '<S168>/Subtract6'
         */
        FMS_DW.Integrator_DSTATE_i += ((rtb_Add4_d - rtb_Switch2_m) *
          FMS_ConstB.Gain4 * ((rtb_Add3_f - rtb_Subtract3_bq) * 0.5F) -
          rtb_Sum_k_tmp * 1.04719758F) * 0.004F;
        if (FMS_DW.Integrator_DSTATE_i >= FMS_PARAM.MC_YAWRATE_LIM) {
          FMS_DW.Integrator_DSTATE_i = FMS_PARAM.MC_YAWRATE_LIM;
        } else {
          if (FMS_DW.Integrator_DSTATE_i <= -FMS_PARAM.MC_YAWRATE_LIM) {
            FMS_DW.Integrator_DSTATE_i = -FMS_PARAM.MC_YAWRATE_LIM;
          }
        }

        /* End of Update for DiscreteIntegrator: '<S162>/Integrator' */
        /* End of Outputs for SubSystem: '<S152>/Mission_SubSystem' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Update for UnitDelay: '<S155>/Delay Input1' incorporates:
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy5Inport1'
         *
         * Block description for '<S155>/Delay Input1':
         *
         *  Store in Global RAM
         */
        FMS_DW.DelayInput1_DSTATE_pe = FMS_B.wp_index;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
        /* End of Outputs for SubSystem: '<S37>/Mission' */
        break;

       case 2:
        /* Outputs for IfAction SubSystem: '<S37>/Unknown' incorporates:
         *  ActionPort: '<S154>/Action Port'
         */
        /* Outport: '<Root>/FMS_Out' */
        FMS_Unknown(&FMS_Y.FMS_Out, &FMS_ConstB.Unknown_d);

        /* End of Outputs for SubSystem: '<S37>/Unknown' */
        break;
      }

      /* End of SwitchCase: '<S37>/Switch Case' */
      /* End of Outputs for SubSystem: '<S32>/Auto' */
      break;

     case 2:
      /* Outputs for IfAction SubSystem: '<S32>/Assist' incorporates:
       *  ActionPort: '<S36>/Action Port'
       */
      /* SwitchCase: '<S36>/Switch Case' */
      rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_f;

      /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
      switch (FMS_B.state) {
       case VehicleState_Acro:
        FMS_DW.SwitchCase_ActiveSubsystem_f = 0;
        break;

       case VehicleState_Stabilize:
        FMS_DW.SwitchCase_ActiveSubsystem_f = 1;
        break;

       case VehicleState_Altitude:
        FMS_DW.SwitchCase_ActiveSubsystem_f = 2;
        break;

       case VehicleState_Position:
        FMS_DW.SwitchCase_ActiveSubsystem_f = 3;
        break;

       default:
        FMS_DW.SwitchCase_ActiveSubsystem_f = 4;
        break;
      }

      /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
      if (rtPrevAction != FMS_DW.SwitchCase_ActiveSubsystem_f) {
        switch (rtPrevAction) {
         case 0:
         case 4:
          break;

         case 1:
          /* Disable for SwitchCase: '<S140>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_fs = -1;
          break;

         case 2:
          /* Disable for SwitchCase: '<S51>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_m = -1;

          /* Disable for SwitchCase: '<S71>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_mn = -1;
          break;

         case 3:
          /* Disable for SwitchCase: '<S86>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_a = -1;

          /* Disable for SwitchCase: '<S109>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_l = -1;

          /* Disable for SwitchCase: '<S97>/Switch Case' */
          FMS_DW.SwitchCase_ActiveSubsystem_bu = -1;
          break;
        }
      }

      switch (FMS_DW.SwitchCase_ActiveSubsystem_f) {
       case 0:
        /* Outputs for IfAction SubSystem: '<S36>/Acro' incorporates:
         *  ActionPort: '<S41>/Action Port'
         */
        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S41>/Bus Assignment'
         *  Constant: '<S41>/Constant'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S41>/Bus Assignment' incorporates:
         *  Gain: '<S46>/Gain'
         *  Gain: '<S46>/Gain1'
         *  Gain: '<S46>/Gain2'
         *  Inport: '<Root>/Pilot_Cmd'
         *  Outport: '<Root>/FMS_Out'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_j;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_do;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion2_b;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        FMS_Y.FMS_Out.p_cmd = 3.14159274F * FMS_U.Pilot_Cmd.stick_roll;
        FMS_Y.FMS_Out.q_cmd = -3.14159274F * FMS_U.Pilot_Cmd.stick_pitch;
        FMS_Y.FMS_Out.r_cmd = 1.57079637F * FMS_U.Pilot_Cmd.stick_yaw;

        /* Saturate: '<S47>/Saturation' incorporates:
         *  Constant: '<S47>/Constant4'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy2'
         *  Sum: '<S47>/Sum'
         */
        if (FMS_U.Pilot_Cmd.stick_throttle + 1.0F > 2.0F) {
          rtb_Saturation_n = 2.0F;
        } else if (FMS_U.Pilot_Cmd.stick_throttle + 1.0F < 0.0F) {
          rtb_Saturation_n = 0.0F;
        } else {
          rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_throttle + 1.0F;
        }

        /* End of Saturate: '<S47>/Saturation' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* BusAssignment: '<S41>/Bus Assignment' incorporates:
         *  Constant: '<S47>/Constant5'
         *  Gain: '<S47>/Gain2'
         *  Outport: '<Root>/FMS_Out'
         *  Sum: '<S47>/Add'
         */
        FMS_Y.FMS_Out.throttle_cmd = (uint16_T)((uint16_T)fmodf(floorf(500.0F *
          rtb_Saturation_n), 65536.0F) + 1000U);

        /* End of Outputs for SubSystem: '<S36>/Acro' */
        break;

       case 1:
        if (FMS_DW.SwitchCase_ActiveSubsystem_f != rtPrevAction) {
          /* InitializeConditions for IfAction SubSystem: '<S36>/Stabilize' incorporates:
           *  ActionPort: '<S44>/Action Port'
           */
          /* InitializeConditions for SwitchCase: '<S36>/Switch Case' incorporates:
           *  DiscreteIntegrator: '<S134>/Integrator'
           *  DiscreteIntegrator: '<S134>/Integrator1'
           *  DiscreteIntegrator: '<S135>/Integrator'
           *  DiscreteIntegrator: '<S135>/Integrator1'
           */
          FMS_DW.Integrator1_DSTATE_d = 0.0F;
          FMS_DW.Integrator_DSTATE_o = 0.0F;
          FMS_DW.Integrator1_DSTATE_h = 0.0F;
          FMS_DW.Integrator_DSTATE_c2 = 0.0F;

          /* End of InitializeConditions for SubSystem: '<S36>/Stabilize' */

          /* SystemReset for IfAction SubSystem: '<S36>/Stabilize' incorporates:
           *  ActionPort: '<S44>/Action Port'
           */
          /* SystemReset for SwitchCase: '<S36>/Switch Case' incorporates:
           *  Chart: '<S141>/Motion State'
           */
          FMS_MotionState_j_Reset(&FMS_DW.sf_MotionState_e);

          /* End of SystemReset for SubSystem: '<S36>/Stabilize' */
        }

        /* Outputs for IfAction SubSystem: '<S36>/Stabilize' incorporates:
         *  ActionPort: '<S44>/Action Port'
         */
        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* DeadZone: '<S132>/Dead Zone' incorporates:
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        if (FMS_U.Pilot_Cmd.stick_roll > FMS_PARAM.MC_ROLL_DZ) {
          rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_roll - FMS_PARAM.MC_ROLL_DZ;
        } else if (FMS_U.Pilot_Cmd.stick_roll >= -FMS_PARAM.MC_ROLL_DZ) {
          rtb_Saturation_n = 0.0F;
        } else {
          rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_roll - (-FMS_PARAM.MC_ROLL_DZ);
        }

        /* End of DeadZone: '<S132>/Dead Zone' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Gain: '<S132>/Gain' */
        rtb_Subtract3_bq = 1.0F / (1.0F - FMS_PARAM.MC_ROLL_DZ) *
          rtb_Saturation_n;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* DeadZone: '<S133>/Dead Zone' incorporates:
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        if (FMS_U.Pilot_Cmd.stick_pitch > FMS_PARAM.MC_PITCH_DZ) {
          rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_pitch - FMS_PARAM.MC_PITCH_DZ;
        } else if (FMS_U.Pilot_Cmd.stick_pitch >= -FMS_PARAM.MC_PITCH_DZ) {
          rtb_Saturation_n = 0.0F;
        } else {
          rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_pitch -
            (-FMS_PARAM.MC_PITCH_DZ);
        }

        /* End of DeadZone: '<S133>/Dead Zone' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Gain: '<S133>/Gain' */
        rtb_Add4_d = 1.0F / (1.0F - FMS_PARAM.MC_PITCH_DZ) * rtb_Saturation_n;

        /* Sum: '<S136>/Sum of Elements' incorporates:
         *  Math: '<S136>/Square'
         *  SignalConversion: '<S136>/TmpSignal ConversionAtSquareInport1'
         *  Sum: '<S137>/Sum of Elements'
         *  Switch: '<S128>/Switch'
         */
        rtb_Saturation_n = rtb_Subtract3_bq * rtb_Subtract3_bq + rtb_Add4_d *
          rtb_Add4_d;

        /* Switch: '<S128>/Switch' incorporates:
         *  Constant: '<S131>/Constant'
         *  Product: '<S137>/Divide'
         *  RelationalOperator: '<S131>/Compare'
         *  Sqrt: '<S136>/Sqrt'
         *  Sum: '<S136>/Sum of Elements'
         */
        if (sqrtf(rtb_Saturation_n) > 1.0F) {
          /* Math: '<S137>/Math Function1'
           *
           * About '<S137>/Math Function1':
           *  Operator: sqrt
           */
          if (rtb_Saturation_n < 0.0F) {
            rtb_Add3_f = -sqrtf(fabsf(rtb_Saturation_n));
          } else {
            rtb_Add3_f = sqrtf(rtb_Saturation_n);
          }

          /* End of Math: '<S137>/Math Function1' */

          /* Switch: '<S137>/Switch' incorporates:
           *  Constant: '<S137>/Constant'
           *  Product: '<S137>/Product'
           */
          if (rtb_Add3_f > 0.0F) {
            rtb_MatrixConcatenate3[0] = rtb_Subtract3_bq;
            rtb_MatrixConcatenate3[1] = rtb_Add4_d;
            rtb_MatrixConcatenate3[2] = rtb_Add3_f;
          } else {
            rtb_MatrixConcatenate3[0] = 0.0F;
            rtb_MatrixConcatenate3[1] = 0.0F;
            rtb_MatrixConcatenate3[2] = 1.0F;
          }

          /* End of Switch: '<S137>/Switch' */
          rtb_Subtract3_bq = rtb_MatrixConcatenate3[0] / rtb_MatrixConcatenate3
            [2];
          rtb_Add4_d = rtb_MatrixConcatenate3[1] / rtb_MatrixConcatenate3[2];
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Logic: '<S128>/Logical Operator' incorporates:
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy7Inport1'
         */
        rtb_FixPtRelationalOperator_me = !FMS_B.Compare;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Saturate: '<S138>/Saturation' incorporates:
         *  Constant: '<S134>/Constant'
         */
        if (FMS_PARAM.MC_STICK_SENS > 1.0F) {
          rtb_Saturation_n = 1.0F;
        } else if (FMS_PARAM.MC_STICK_SENS < 0.0F) {
          rtb_Saturation_n = 0.0F;
        } else {
          rtb_Saturation_n = FMS_PARAM.MC_STICK_SENS;
        }

        /* End of Saturate: '<S138>/Saturation' */

        /* Product: '<S138>/Multiply8' incorporates:
         *  Constant: '<S138>/Constant1'
         *  Constant: '<S138>/const1'
         *  Sum: '<S138>/Subtract8'
         */
        rtb_Integrator1_a = (1.5F - rtb_Saturation_n) * 0.04F;

        /* Product: '<S138>/Multiply1' incorporates:
         *  DiscreteIntegrator: '<S134>/Integrator'
         */
        rtb_Switch2_m = FMS_DW.Integrator_DSTATE_o * rtb_Integrator1_a;

        /* Sum: '<S138>/Add' incorporates:
         *  DataTypeConversion: '<S128>/Data Type Conversion'
         *  DiscreteIntegrator: '<S134>/Integrator1'
         *  Gain: '<S128>/Gain'
         *  Product: '<S128>/Multiply'
         *  Sum: '<S134>/Subtract'
         */
        rtb_Gain_hc = (FMS_DW.Integrator1_DSTATE_d - FMS_PARAM.MC_ATT_LIM *
                       rtb_Subtract3_bq * (real32_T)
                       rtb_FixPtRelationalOperator_me) + rtb_Switch2_m;

        /* Product: '<S138>/Multiply7' incorporates:
         *  Constant: '<S138>/Constant'
         *  Constant: '<S138>/const'
         *  Sum: '<S138>/Subtract7'
         */
        rtb_Saturation_n = (0.5F + rtb_Saturation_n) * 31.415926F;

        /* Product: '<S138>/Multiply' incorporates:
         *  Math: '<S138>/Square'
         */
        rtb_Integrator1_a = rtb_Integrator1_a * rtb_Integrator1_a *
          rtb_Saturation_n;

        /* Signum: '<S138>/Sign' */
        if (rtb_Gain_hc < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else if (rtb_Gain_hc > 0.0F) {
          rtb_Add3_f = 1.0F;
        } else {
          rtb_Add3_f = rtb_Gain_hc;
        }

        /* End of Signum: '<S138>/Sign' */

        /* Sum: '<S138>/Add2' incorporates:
         *  Abs: '<S138>/Abs'
         *  Gain: '<S138>/Gain'
         *  Gain: '<S138>/Gain1'
         *  Product: '<S138>/Multiply2'
         *  Product: '<S138>/Multiply3'
         *  Sqrt: '<S138>/Sqrt'
         *  Sum: '<S138>/Add1'
         *  Sum: '<S138>/Subtract'
         */
        rtb_MathFunction_f_idx_1 = (sqrtf((8.0F * fabsf(rtb_Gain_hc) +
          rtb_Integrator1_a) * rtb_Integrator1_a) - rtb_Integrator1_a) * 0.5F *
          rtb_Add3_f + rtb_Switch2_m;

        /* Sum: '<S138>/Add4' */
        rtb_Subtract3_bq = (rtb_Gain_hc - rtb_MathFunction_f_idx_1) +
          rtb_Switch2_m;

        /* Sum: '<S138>/Add3' */
        rtb_Add3_f = rtb_Gain_hc + rtb_Integrator1_a;

        /* Sum: '<S138>/Subtract1' */
        rtb_Gain_hc -= rtb_Integrator1_a;

        /* Signum: '<S138>/Sign1' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S138>/Sign1' */

        /* Signum: '<S138>/Sign2' */
        if (rtb_Gain_hc < 0.0F) {
          rtb_Gain_hc = -1.0F;
        } else {
          if (rtb_Gain_hc > 0.0F) {
            rtb_Gain_hc = 1.0F;
          }
        }

        /* End of Signum: '<S138>/Sign2' */

        /* Sum: '<S138>/Add5' incorporates:
         *  Gain: '<S138>/Gain2'
         *  Product: '<S138>/Multiply4'
         *  Sum: '<S138>/Subtract2'
         */
        rtb_MathFunction_f_idx_1 += (rtb_Add3_f - rtb_Gain_hc) * 0.5F *
          rtb_Subtract3_bq;

        /* Sum: '<S138>/Add6' */
        rtb_Add3_f = rtb_MathFunction_f_idx_1 + rtb_Integrator1_a;

        /* Sum: '<S138>/Subtract3' */
        rtb_Subtract3_bq = rtb_MathFunction_f_idx_1 - rtb_Integrator1_a;

        /* Signum: '<S138>/Sign5' */
        if (rtb_MathFunction_f_idx_1 < 0.0F) {
          rtb_Switch2_m = -1.0F;
        } else if (rtb_MathFunction_f_idx_1 > 0.0F) {
          rtb_Switch2_m = 1.0F;
        } else {
          rtb_Switch2_m = rtb_MathFunction_f_idx_1;
        }

        /* End of Signum: '<S138>/Sign5' */

        /* Signum: '<S138>/Sign3' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S138>/Sign3' */

        /* Signum: '<S138>/Sign4' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S138>/Sign4' */

        /* Product: '<S138>/Multiply5' incorporates:
         *  Gain: '<S138>/Gain3'
         *  Gain: '<S138>/Gain4'
         *  Product: '<S138>/Divide'
         *  Sum: '<S138>/Subtract4'
         *  Sum: '<S138>/Subtract5'
         */
        rtb_Subtract3_bq = (rtb_MathFunction_f_idx_1 / rtb_Integrator1_a -
                            rtb_Switch2_m) * -rtb_Saturation_n * ((rtb_Add3_f -
          rtb_Subtract3_bq) * 0.5F);

        /* Signum: '<S138>/Sign6' */
        if (rtb_MathFunction_f_idx_1 < 0.0F) {
          rtb_MathFunction_f_idx_1 = -1.0F;
        } else {
          if (rtb_MathFunction_f_idx_1 > 0.0F) {
            rtb_MathFunction_f_idx_1 = 1.0F;
          }
        }

        /* End of Signum: '<S138>/Sign6' */

        /* Product: '<S138>/Multiply6' */
        rtb_MathFunction_f_idx_1 *= rtb_Saturation_n;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S141>/Motion State' incorporates:
         *  Abs: '<S141>/Abs'
         *  Abs: '<S141>/Abs1'
         *  Constant: '<S150>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  RelationalOperator: '<S150>/Compare'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        FMS_MotionState_e(fabsf(FMS_U.Pilot_Cmd.stick_yaw) > FMS_PARAM.MC_YAW_DZ,
                          fabsf(FMS_U.INS_Out.r), &rtb_state_c,
                          &FMS_DW.sf_MotionState_e);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S140>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_fs;
        FMS_DW.SwitchCase_ActiveSubsystem_fs = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_fs = 0;
          break;

         case MotionState_Brake:
         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_fs = 1;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_fs) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_fs != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S140>/Hold Control' incorporates:
             *  ActionPort: '<S142>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S140>/Switch Case' */
            FMS_HoldControl_kp_Reset(&FMS_DW.HoldControl_h);

            /* End of SystemReset for SubSystem: '<S140>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S140>/Hold Control' incorporates:
           *  ActionPort: '<S142>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl_k(FMS_U.INS_Out.psi, &FMS_B.Merge_j,
                            &FMS_DW.HoldControl_h);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S140>/Hold Control' */
          break;

         case 1:
          if (FMS_DW.SwitchCase_ActiveSubsystem_fs != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S140>/Move Control' incorporates:
             *  ActionPort: '<S143>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S140>/Switch Case' */
            FMS_MoveControl_ie_Reset(&FMS_DW.MoveControl_k);

            /* End of SystemReset for SubSystem: '<S140>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S140>/Move Control' incorporates:
           *  ActionPort: '<S143>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl_k(FMS_U.Pilot_Cmd.stick_yaw, &FMS_B.Merge_j,
                            &FMS_DW.MoveControl_k);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S140>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S140>/Switch Case' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Switch: '<S130>/Switch' incorporates:
         *  Constant: '<S130>/Constant'
         *  Constant: '<S130>/Constant4'
         *  Constant: '<S130>/Constant5'
         *  Gain: '<S130>/Gain2'
         *  Inport: '<Root>/Pilot_Cmd'
         *  Saturate: '<S130>/Saturation'
         *  SignalConversion: '<S31>/Signal Copy2'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy7Inport1'
         *  Sum: '<S130>/Add'
         *  Sum: '<S130>/Sum'
         */
        if (FMS_B.Compare) {
          rtb_y_md = FMS_PARAM.MC_LAND_LOCK_THRO;
        } else {
          if (FMS_U.Pilot_Cmd.stick_throttle + 1.0F > 2.0F) {
            /* Saturate: '<S130>/Saturation' */
            rtb_Saturation_n = 2.0F;
          } else if (FMS_U.Pilot_Cmd.stick_throttle + 1.0F < 0.0F) {
            /* Saturate: '<S130>/Saturation' */
            rtb_Saturation_n = 0.0F;
          } else {
            /* Saturate: '<S130>/Saturation' incorporates:
             *  Constant: '<S130>/Constant4'
             *  Inport: '<Root>/Pilot_Cmd'
             *  SignalConversion: '<S31>/Signal Copy2'
             *  Sum: '<S130>/Sum'
             */
            rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_throttle + 1.0F;
          }

          rtb_y_md = (uint16_T)((uint16_T)fmodf(floorf(500.0F * rtb_Saturation_n),
            65536.0F) + 1000U);
        }

        /* End of Switch: '<S130>/Switch' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S44>/Bus Assignment'
         *  Constant: '<S44>/Constant'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S44>/Bus Assignment' incorporates:
         *  DiscreteIntegrator: '<S134>/Integrator1'
         *  DiscreteIntegrator: '<S135>/Integrator1'
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_ba;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_k;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion2_o;
        FMS_Y.FMS_Out.phi_cmd = FMS_DW.Integrator1_DSTATE_d;
        FMS_Y.FMS_Out.theta_cmd = FMS_DW.Integrator1_DSTATE_h;

        /* Saturate: '<S140>/Saturation' */
        if (FMS_B.Merge_j > FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S44>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = FMS_PARAM.MC_YAWRATE_LIM;
        } else if (FMS_B.Merge_j < -FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S44>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = -FMS_PARAM.MC_YAWRATE_LIM;
        } else {
          /* BusAssignment: '<S44>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = FMS_B.Merge_j;
        }

        /* End of Saturate: '<S140>/Saturation' */

        /* BusAssignment: '<S44>/Bus Assignment' incorporates:
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.throttle_cmd = rtb_y_md;

        /* Saturate: '<S139>/Saturation' incorporates:
         *  Constant: '<S135>/Constant'
         */
        if (FMS_PARAM.MC_STICK_SENS > 1.0F) {
          rtb_Gain_hc = 1.0F;
        } else if (FMS_PARAM.MC_STICK_SENS < 0.0F) {
          rtb_Gain_hc = 0.0F;
        } else {
          rtb_Gain_hc = FMS_PARAM.MC_STICK_SENS;
        }

        /* End of Saturate: '<S139>/Saturation' */

        /* Product: '<S139>/Multiply8' incorporates:
         *  Constant: '<S139>/Constant1'
         *  Constant: '<S139>/const1'
         *  Sum: '<S139>/Subtract8'
         */
        rtb_Switch2_m = (1.5F - rtb_Gain_hc) * 0.04F;

        /* Product: '<S139>/Multiply1' incorporates:
         *  DiscreteIntegrator: '<S135>/Integrator'
         */
        rtb_Integrator1_a = FMS_DW.Integrator_DSTATE_c2 * rtb_Switch2_m;

        /* Sum: '<S139>/Add' incorporates:
         *  DataTypeConversion: '<S128>/Data Type Conversion'
         *  DiscreteIntegrator: '<S135>/Integrator1'
         *  Gain: '<S128>/Gain1'
         *  Product: '<S128>/Multiply1'
         *  Sum: '<S135>/Subtract'
         */
        rtb_Saturation_n = (FMS_DW.Integrator1_DSTATE_h - -FMS_PARAM.MC_ATT_LIM *
                            rtb_Add4_d * (real32_T)
                            rtb_FixPtRelationalOperator_me) + rtb_Integrator1_a;

        /* Product: '<S139>/Multiply7' incorporates:
         *  Constant: '<S139>/Constant'
         *  Constant: '<S139>/const'
         *  Sum: '<S139>/Subtract7'
         */
        rtb_Gain_hc = (0.5F + rtb_Gain_hc) * 31.415926F;

        /* Product: '<S139>/Multiply' incorporates:
         *  Math: '<S139>/Square'
         */
        rtb_Switch2_m = rtb_Switch2_m * rtb_Switch2_m * rtb_Gain_hc;

        /* Signum: '<S139>/Sign' */
        if (rtb_Saturation_n < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else if (rtb_Saturation_n > 0.0F) {
          rtb_Add3_f = 1.0F;
        } else {
          rtb_Add3_f = rtb_Saturation_n;
        }

        /* End of Signum: '<S139>/Sign' */

        /* Sum: '<S139>/Add2' incorporates:
         *  Abs: '<S139>/Abs'
         *  Gain: '<S139>/Gain'
         *  Gain: '<S139>/Gain1'
         *  Product: '<S139>/Multiply2'
         *  Product: '<S139>/Multiply3'
         *  Sqrt: '<S139>/Sqrt'
         *  Sum: '<S139>/Add1'
         *  Sum: '<S139>/Subtract'
         */
        rtb_Add4_d = (sqrtf((8.0F * fabsf(rtb_Saturation_n) + rtb_Switch2_m) *
                            rtb_Switch2_m) - rtb_Switch2_m) * 0.5F * rtb_Add3_f
          + rtb_Integrator1_a;

        /* Sum: '<S139>/Add4' */
        rtb_Integrator1_a += rtb_Saturation_n - rtb_Add4_d;

        /* Sum: '<S139>/Add3' */
        rtb_Add3_f = rtb_Saturation_n + rtb_Switch2_m;

        /* Sum: '<S139>/Subtract1' */
        rtb_Saturation_n -= rtb_Switch2_m;

        /* Signum: '<S139>/Sign1' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S139>/Sign1' */

        /* Signum: '<S139>/Sign2' */
        if (rtb_Saturation_n < 0.0F) {
          rtb_Saturation_n = -1.0F;
        } else {
          if (rtb_Saturation_n > 0.0F) {
            rtb_Saturation_n = 1.0F;
          }
        }

        /* End of Signum: '<S139>/Sign2' */

        /* Sum: '<S139>/Add5' incorporates:
         *  Gain: '<S139>/Gain2'
         *  Product: '<S139>/Multiply4'
         *  Sum: '<S139>/Subtract2'
         */
        rtb_Add4_d += (rtb_Add3_f - rtb_Saturation_n) * 0.5F * rtb_Integrator1_a;

        /* Update for DiscreteIntegrator: '<S134>/Integrator1' incorporates:
         *  DiscreteIntegrator: '<S134>/Integrator'
         */
        FMS_DW.Integrator1_DSTATE_d += 0.004F * FMS_DW.Integrator_DSTATE_o;

        /* Update for DiscreteIntegrator: '<S134>/Integrator' incorporates:
         *  Sum: '<S138>/Subtract6'
         */
        FMS_DW.Integrator_DSTATE_o += (rtb_Subtract3_bq -
          rtb_MathFunction_f_idx_1) * 0.004F;

        /* Update for DiscreteIntegrator: '<S135>/Integrator1' incorporates:
         *  DiscreteIntegrator: '<S135>/Integrator'
         */
        FMS_DW.Integrator1_DSTATE_h += 0.004F * FMS_DW.Integrator_DSTATE_c2;

        /* Sum: '<S139>/Subtract3' */
        rtb_Add3_f = rtb_Add4_d - rtb_Switch2_m;

        /* Sum: '<S139>/Add6' */
        rtb_Subtract3_bq = rtb_Add4_d + rtb_Switch2_m;

        /* Signum: '<S139>/Sign5' incorporates:
         *  Signum: '<S139>/Sign6'
         */
        if (rtb_Add4_d < 0.0F) {
          rtb_Sum_k_tmp = -1.0F;

          /* Signum: '<S139>/Sign6' */
          rtb_MathFunction_p_idx_0 = -1.0F;
        } else if (rtb_Add4_d > 0.0F) {
          rtb_Sum_k_tmp = 1.0F;

          /* Signum: '<S139>/Sign6' */
          rtb_MathFunction_p_idx_0 = 1.0F;
        } else {
          rtb_Sum_k_tmp = rtb_Add4_d;

          /* Signum: '<S139>/Sign6' */
          rtb_MathFunction_p_idx_0 = rtb_Add4_d;
        }

        /* End of Signum: '<S139>/Sign5' */

        /* Signum: '<S139>/Sign3' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S139>/Sign3' */

        /* Signum: '<S139>/Sign4' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S139>/Sign4' */

        /* Update for DiscreteIntegrator: '<S135>/Integrator' incorporates:
         *  Gain: '<S139>/Gain3'
         *  Gain: '<S139>/Gain4'
         *  Product: '<S139>/Divide'
         *  Product: '<S139>/Multiply5'
         *  Product: '<S139>/Multiply6'
         *  Sum: '<S139>/Subtract4'
         *  Sum: '<S139>/Subtract5'
         *  Sum: '<S139>/Subtract6'
         */
        FMS_DW.Integrator_DSTATE_c2 += ((rtb_Add4_d / rtb_Switch2_m -
          rtb_Sum_k_tmp) * -rtb_Gain_hc * ((rtb_Subtract3_bq - rtb_Add3_f) *
          0.5F) - rtb_MathFunction_p_idx_0 * rtb_Gain_hc) * 0.004F;

        /* End of Outputs for SubSystem: '<S36>/Stabilize' */
        break;

       case 2:
        if (FMS_DW.SwitchCase_ActiveSubsystem_f != rtPrevAction) {
          /* InitializeConditions for IfAction SubSystem: '<S36>/Altitude' incorporates:
           *  ActionPort: '<S42>/Action Port'
           */
          /* InitializeConditions for SwitchCase: '<S36>/Switch Case' incorporates:
           *  DiscreteIntegrator: '<S65>/Integrator'
           *  DiscreteIntegrator: '<S65>/Integrator1'
           *  DiscreteIntegrator: '<S66>/Integrator'
           *  DiscreteIntegrator: '<S66>/Integrator1'
           */
          FMS_DW.Integrator1_DSTATE_n = 0.0F;
          FMS_DW.Integrator_DSTATE_c = 0.0F;
          FMS_DW.Integrator1_DSTATE_p = 0.0F;
          FMS_DW.Integrator_DSTATE_l = 0.0F;

          /* End of InitializeConditions for SubSystem: '<S36>/Altitude' */

          /* SystemReset for IfAction SubSystem: '<S36>/Altitude' incorporates:
           *  ActionPort: '<S42>/Action Port'
           */
          /* SystemReset for SwitchCase: '<S36>/Switch Case' incorporates:
           *  Chart: '<S52>/Motion Status'
           *  Chart: '<S72>/Motion State'
           */
          FMS_MotionStatus_n_Reset(&FMS_DW.sf_MotionStatus_b);
          FMS_MotionState_j_Reset(&FMS_DW.sf_MotionState_b);

          /* End of SystemReset for SubSystem: '<S36>/Altitude' */
        }

        /* Outputs for IfAction SubSystem: '<S36>/Altitude' incorporates:
         *  ActionPort: '<S42>/Action Port'
         */
        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* DeadZone: '<S63>/Dead Zone' incorporates:
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        if (FMS_U.Pilot_Cmd.stick_roll > FMS_PARAM.MC_ROLL_DZ) {
          rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_roll - FMS_PARAM.MC_ROLL_DZ;
        } else if (FMS_U.Pilot_Cmd.stick_roll >= -FMS_PARAM.MC_ROLL_DZ) {
          rtb_Saturation_n = 0.0F;
        } else {
          rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_roll - (-FMS_PARAM.MC_ROLL_DZ);
        }

        /* End of DeadZone: '<S63>/Dead Zone' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Gain: '<S63>/Gain' */
        rtb_Subtract3_bq = 1.0F / (1.0F - FMS_PARAM.MC_ROLL_DZ) *
          rtb_Saturation_n;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* DeadZone: '<S64>/Dead Zone' incorporates:
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        if (FMS_U.Pilot_Cmd.stick_pitch > FMS_PARAM.MC_PITCH_DZ) {
          rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_pitch - FMS_PARAM.MC_PITCH_DZ;
        } else if (FMS_U.Pilot_Cmd.stick_pitch >= -FMS_PARAM.MC_PITCH_DZ) {
          rtb_Saturation_n = 0.0F;
        } else {
          rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_pitch -
            (-FMS_PARAM.MC_PITCH_DZ);
        }

        /* End of DeadZone: '<S64>/Dead Zone' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Gain: '<S64>/Gain' */
        rtb_Add4_d = 1.0F / (1.0F - FMS_PARAM.MC_PITCH_DZ) * rtb_Saturation_n;

        /* Sum: '<S67>/Sum of Elements' incorporates:
         *  Math: '<S67>/Square'
         *  SignalConversion: '<S67>/TmpSignal ConversionAtSquareInport1'
         *  Sum: '<S68>/Sum of Elements'
         *  Switch: '<S49>/Switch'
         */
        rtb_Saturation_n = rtb_Subtract3_bq * rtb_Subtract3_bq + rtb_Add4_d *
          rtb_Add4_d;

        /* Switch: '<S49>/Switch' incorporates:
         *  Constant: '<S62>/Constant'
         *  Product: '<S68>/Divide'
         *  RelationalOperator: '<S62>/Compare'
         *  Sqrt: '<S67>/Sqrt'
         *  Sum: '<S67>/Sum of Elements'
         */
        if (sqrtf(rtb_Saturation_n) > 1.0F) {
          /* Math: '<S68>/Math Function1'
           *
           * About '<S68>/Math Function1':
           *  Operator: sqrt
           */
          if (rtb_Saturation_n < 0.0F) {
            rtb_Add3_f = -sqrtf(fabsf(rtb_Saturation_n));
          } else {
            rtb_Add3_f = sqrtf(rtb_Saturation_n);
          }

          /* End of Math: '<S68>/Math Function1' */

          /* Switch: '<S68>/Switch' incorporates:
           *  Constant: '<S68>/Constant'
           *  Product: '<S68>/Product'
           */
          if (rtb_Add3_f > 0.0F) {
            rtb_MatrixConcatenate3[0] = rtb_Subtract3_bq;
            rtb_MatrixConcatenate3[1] = rtb_Add4_d;
            rtb_MatrixConcatenate3[2] = rtb_Add3_f;
          } else {
            rtb_MatrixConcatenate3[0] = 0.0F;
            rtb_MatrixConcatenate3[1] = 0.0F;
            rtb_MatrixConcatenate3[2] = 1.0F;
          }

          /* End of Switch: '<S68>/Switch' */
          rtb_Subtract3_bq = rtb_MatrixConcatenate3[0] / rtb_MatrixConcatenate3
            [2];
          rtb_Add4_d = rtb_MatrixConcatenate3[1] / rtb_MatrixConcatenate3[2];
        }

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Logic: '<S49>/Logical Operator' incorporates:
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy7Inport1'
         */
        rtb_FixPtRelationalOperator_me = !FMS_B.Compare;

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Saturate: '<S69>/Saturation' incorporates:
         *  Constant: '<S65>/Constant'
         */
        if (FMS_PARAM.MC_STICK_SENS > 1.0F) {
          rtb_Saturation_n = 1.0F;
        } else if (FMS_PARAM.MC_STICK_SENS < 0.0F) {
          rtb_Saturation_n = 0.0F;
        } else {
          rtb_Saturation_n = FMS_PARAM.MC_STICK_SENS;
        }

        /* End of Saturate: '<S69>/Saturation' */

        /* Product: '<S69>/Multiply8' incorporates:
         *  Constant: '<S69>/Constant1'
         *  Constant: '<S69>/const1'
         *  Sum: '<S69>/Subtract8'
         */
        rtb_Integrator1_a = (1.5F - rtb_Saturation_n) * 0.04F;

        /* Product: '<S69>/Multiply1' incorporates:
         *  DiscreteIntegrator: '<S65>/Integrator'
         */
        rtb_Switch2_m = FMS_DW.Integrator_DSTATE_c * rtb_Integrator1_a;

        /* Sum: '<S69>/Add' incorporates:
         *  DataTypeConversion: '<S49>/Data Type Conversion'
         *  DiscreteIntegrator: '<S65>/Integrator1'
         *  Gain: '<S49>/Gain'
         *  Product: '<S49>/Multiply'
         *  Sum: '<S65>/Subtract'
         */
        rtb_Subtract3_bq = (FMS_DW.Integrator1_DSTATE_n - FMS_PARAM.MC_ATT_LIM *
                            rtb_Subtract3_bq * (real32_T)
                            rtb_FixPtRelationalOperator_me) + rtb_Switch2_m;

        /* Product: '<S69>/Multiply7' incorporates:
         *  Constant: '<S69>/Constant'
         *  Constant: '<S69>/const'
         *  Sum: '<S69>/Subtract7'
         */
        rtb_Saturation_n = (0.5F + rtb_Saturation_n) * 31.415926F;

        /* Product: '<S69>/Multiply' incorporates:
         *  Math: '<S69>/Square'
         */
        rtb_Integrator1_a = rtb_Integrator1_a * rtb_Integrator1_a *
          rtb_Saturation_n;

        /* Signum: '<S69>/Sign' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else if (rtb_Subtract3_bq > 0.0F) {
          rtb_Add3_f = 1.0F;
        } else {
          rtb_Add3_f = rtb_Subtract3_bq;
        }

        /* End of Signum: '<S69>/Sign' */

        /* Sum: '<S69>/Add2' incorporates:
         *  Abs: '<S69>/Abs'
         *  Gain: '<S69>/Gain'
         *  Gain: '<S69>/Gain1'
         *  Product: '<S69>/Multiply2'
         *  Product: '<S69>/Multiply3'
         *  Sqrt: '<S69>/Sqrt'
         *  Sum: '<S69>/Add1'
         *  Sum: '<S69>/Subtract'
         */
        rtb_Gain_hc = (sqrtf((8.0F * fabsf(rtb_Subtract3_bq) + rtb_Integrator1_a)
                             * rtb_Integrator1_a) - rtb_Integrator1_a) * 0.5F *
          rtb_Add3_f + rtb_Switch2_m;

        /* Sum: '<S69>/Add4' */
        rtb_Switch2_m += rtb_Subtract3_bq - rtb_Gain_hc;

        /* Sum: '<S69>/Add3' */
        rtb_Add3_f = rtb_Subtract3_bq + rtb_Integrator1_a;

        /* Sum: '<S69>/Subtract1' */
        rtb_Subtract3_bq -= rtb_Integrator1_a;

        /* Signum: '<S69>/Sign1' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S69>/Sign1' */

        /* Signum: '<S69>/Sign2' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S69>/Sign2' */

        /* Sum: '<S69>/Add5' incorporates:
         *  Gain: '<S69>/Gain2'
         *  Product: '<S69>/Multiply4'
         *  Sum: '<S69>/Subtract2'
         */
        rtb_Gain_hc += (rtb_Add3_f - rtb_Subtract3_bq) * 0.5F * rtb_Switch2_m;

        /* Sum: '<S69>/Add6' */
        rtb_Add3_f = rtb_Gain_hc + rtb_Integrator1_a;

        /* Sum: '<S69>/Subtract3' */
        rtb_Subtract3_bq = rtb_Gain_hc - rtb_Integrator1_a;

        /* Signum: '<S69>/Sign5' */
        if (rtb_Gain_hc < 0.0F) {
          rtb_Switch2_m = -1.0F;
        } else if (rtb_Gain_hc > 0.0F) {
          rtb_Switch2_m = 1.0F;
        } else {
          rtb_Switch2_m = rtb_Gain_hc;
        }

        /* End of Signum: '<S69>/Sign5' */

        /* Signum: '<S69>/Sign3' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S69>/Sign3' */

        /* Signum: '<S69>/Sign4' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S69>/Sign4' */

        /* Product: '<S69>/Multiply5' incorporates:
         *  Gain: '<S69>/Gain3'
         *  Gain: '<S69>/Gain4'
         *  Product: '<S69>/Divide'
         *  Sum: '<S69>/Subtract4'
         *  Sum: '<S69>/Subtract5'
         */
        rtb_Subtract3_bq = (rtb_Gain_hc / rtb_Integrator1_a - rtb_Switch2_m) *
          -rtb_Saturation_n * ((rtb_Add3_f - rtb_Subtract3_bq) * 0.5F);

        /* Signum: '<S69>/Sign6' */
        if (rtb_Gain_hc < 0.0F) {
          rtb_Gain_hc = -1.0F;
        } else {
          if (rtb_Gain_hc > 0.0F) {
            rtb_Gain_hc = 1.0F;
          }
        }

        /* End of Signum: '<S69>/Sign6' */

        /* Product: '<S69>/Multiply6' */
        rtb_MathFunction_f_idx_1 = rtb_Gain_hc * rtb_Saturation_n;

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S52>/Motion Status' incorporates:
         *  Abs: '<S52>/Abs'
         *  Abs: '<S52>/Abs1'
         *  Constant: '<S60>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  RelationalOperator: '<S60>/Compare'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        FMS_MotionStatus_b(fabsf(FMS_U.Pilot_Cmd.stick_throttle) >
                           FMS_PARAM.MC_THROTTLE_DZ, fabsf(FMS_U.INS_Out.vd),
                           &rtb_state_c, &FMS_DW.sf_MotionStatus_b);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S51>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_m;
        FMS_DW.SwitchCase_ActiveSubsystem_m = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_m = 0;
          break;

         case MotionState_Brake:
         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_m = 1;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_m) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_m != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S51>/Hold Control' incorporates:
             *  ActionPort: '<S53>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S51>/Switch Case' */
            FMS_HoldControl_Reset(&FMS_DW.HoldControl_k2);

            /* End of SystemReset for SubSystem: '<S51>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S51>/Hold Control' incorporates:
           *  ActionPort: '<S53>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl(FMS_U.INS_Out.h_R, &FMS_B.Merge_lf,
                          &FMS_DW.HoldControl_k2);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S51>/Hold Control' */
          break;

         case 1:
          /* Outputs for IfAction SubSystem: '<S51>/Move Control' incorporates:
           *  ActionPort: '<S54>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl_l(FMS_U.Pilot_Cmd.stick_throttle, FMS_U.INS_Out.h_AGL,
                            FMS_U.INS_Out.flag, &FMS_B.Merge_lf);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S51>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S51>/Switch Case' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Switch: '<S48>/Switch' incorporates:
         *  Constant: '<S48>/Constant'
         *  Saturate: '<S51>/Saturation1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy7Inport1'
         */
        if (FMS_B.Compare) {
          rtb_Gain_hc = 0.5F;
        } else if (FMS_B.Merge_lf > FMS_PARAM.MC_VEL_Z_LIM) {
          /* Saturate: '<S51>/Saturation1' */
          rtb_Gain_hc = FMS_PARAM.MC_VEL_Z_LIM;
        } else if (FMS_B.Merge_lf < -FMS_PARAM.MC_VEL_Z_LIM) {
          /* Saturate: '<S51>/Saturation1' */
          rtb_Gain_hc = -FMS_PARAM.MC_VEL_Z_LIM;
        } else {
          /* Saturate: '<S51>/Saturation1' */
          rtb_Gain_hc = FMS_B.Merge_lf;
        }

        /* End of Switch: '<S48>/Switch' */

        /* Chart: '<S72>/Motion State' incorporates:
         *  Abs: '<S72>/Abs'
         *  Abs: '<S72>/Abs1'
         *  Constant: '<S81>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  RelationalOperator: '<S81>/Compare'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        FMS_MotionState_e(fabsf(FMS_U.Pilot_Cmd.stick_yaw) > FMS_PARAM.MC_YAW_DZ,
                          fabsf(FMS_U.INS_Out.r), &rtb_state_c,
                          &FMS_DW.sf_MotionState_b);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S71>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_mn;
        FMS_DW.SwitchCase_ActiveSubsystem_mn = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_mn = 0;
          break;

         case MotionState_Brake:
         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_mn = 1;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_mn) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_mn != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S71>/Hold Control' incorporates:
             *  ActionPort: '<S73>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S71>/Switch Case' */
            FMS_HoldControl_kp_Reset(&FMS_DW.HoldControl_hb);

            /* End of SystemReset for SubSystem: '<S71>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S71>/Hold Control' incorporates:
           *  ActionPort: '<S73>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl_k(FMS_U.INS_Out.psi, &FMS_B.Merge_h,
                            &FMS_DW.HoldControl_hb);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S71>/Hold Control' */
          break;

         case 1:
          if (FMS_DW.SwitchCase_ActiveSubsystem_mn != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S71>/Move Control' incorporates:
             *  ActionPort: '<S74>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S71>/Switch Case' */
            FMS_MoveControl_ie_Reset(&FMS_DW.MoveControl_o);

            /* End of SystemReset for SubSystem: '<S71>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S71>/Move Control' incorporates:
           *  ActionPort: '<S74>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl_k(FMS_U.Pilot_Cmd.stick_yaw, &FMS_B.Merge_h,
                            &FMS_DW.MoveControl_o);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S71>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S71>/Switch Case' */

        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S42>/Bus Assignment'
         *  Constant: '<S42>/Constant'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S42>/Bus Assignment' incorporates:
         *  DiscreteIntegrator: '<S65>/Integrator1'
         *  DiscreteIntegrator: '<S66>/Integrator1'
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion1_d;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion2_n;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion3;
        FMS_Y.FMS_Out.phi_cmd = FMS_DW.Integrator1_DSTATE_n;
        FMS_Y.FMS_Out.theta_cmd = FMS_DW.Integrator1_DSTATE_p;

        /* Saturate: '<S71>/Saturation' */
        if (FMS_B.Merge_h > FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S42>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = FMS_PARAM.MC_YAWRATE_LIM;
        } else if (FMS_B.Merge_h < -FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S42>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = -FMS_PARAM.MC_YAWRATE_LIM;
        } else {
          /* BusAssignment: '<S42>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = FMS_B.Merge_h;
        }

        /* End of Saturate: '<S71>/Saturation' */

        /* BusAssignment: '<S42>/Bus Assignment' incorporates:
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.w_cmd = rtb_Gain_hc;

        /* Saturate: '<S70>/Saturation' incorporates:
         *  Constant: '<S66>/Constant'
         */
        if (FMS_PARAM.MC_STICK_SENS > 1.0F) {
          rtb_Gain_hc = 1.0F;
        } else if (FMS_PARAM.MC_STICK_SENS < 0.0F) {
          rtb_Gain_hc = 0.0F;
        } else {
          rtb_Gain_hc = FMS_PARAM.MC_STICK_SENS;
        }

        /* End of Saturate: '<S70>/Saturation' */

        /* Product: '<S70>/Multiply8' incorporates:
         *  Constant: '<S70>/Constant1'
         *  Constant: '<S70>/const1'
         *  Sum: '<S70>/Subtract8'
         */
        rtb_Switch2_m = (1.5F - rtb_Gain_hc) * 0.04F;

        /* Product: '<S70>/Multiply1' incorporates:
         *  DiscreteIntegrator: '<S66>/Integrator'
         */
        rtb_Integrator1_a = FMS_DW.Integrator_DSTATE_l * rtb_Switch2_m;

        /* Sum: '<S70>/Add' incorporates:
         *  DataTypeConversion: '<S49>/Data Type Conversion'
         *  DiscreteIntegrator: '<S66>/Integrator1'
         *  Gain: '<S49>/Gain1'
         *  Product: '<S49>/Multiply1'
         *  Sum: '<S66>/Subtract'
         */
        rtb_Saturation_n = (FMS_DW.Integrator1_DSTATE_p - -FMS_PARAM.MC_ATT_LIM *
                            rtb_Add4_d * (real32_T)
                            rtb_FixPtRelationalOperator_me) + rtb_Integrator1_a;

        /* Product: '<S70>/Multiply7' incorporates:
         *  Constant: '<S70>/Constant'
         *  Constant: '<S70>/const'
         *  Sum: '<S70>/Subtract7'
         */
        rtb_Gain_hc = (0.5F + rtb_Gain_hc) * 31.415926F;

        /* Product: '<S70>/Multiply' incorporates:
         *  Math: '<S70>/Square'
         */
        rtb_Switch2_m = rtb_Switch2_m * rtb_Switch2_m * rtb_Gain_hc;

        /* Signum: '<S70>/Sign' */
        if (rtb_Saturation_n < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else if (rtb_Saturation_n > 0.0F) {
          rtb_Add3_f = 1.0F;
        } else {
          rtb_Add3_f = rtb_Saturation_n;
        }

        /* End of Signum: '<S70>/Sign' */

        /* Sum: '<S70>/Add2' incorporates:
         *  Abs: '<S70>/Abs'
         *  Gain: '<S70>/Gain'
         *  Gain: '<S70>/Gain1'
         *  Product: '<S70>/Multiply2'
         *  Product: '<S70>/Multiply3'
         *  Sqrt: '<S70>/Sqrt'
         *  Sum: '<S70>/Add1'
         *  Sum: '<S70>/Subtract'
         */
        rtb_Add4_d = (sqrtf((8.0F * fabsf(rtb_Saturation_n) + rtb_Switch2_m) *
                            rtb_Switch2_m) - rtb_Switch2_m) * 0.5F * rtb_Add3_f
          + rtb_Integrator1_a;

        /* Sum: '<S70>/Add4' */
        rtb_Integrator1_a += rtb_Saturation_n - rtb_Add4_d;

        /* Sum: '<S70>/Add3' */
        rtb_Add3_f = rtb_Saturation_n + rtb_Switch2_m;

        /* Sum: '<S70>/Subtract1' */
        rtb_Saturation_n -= rtb_Switch2_m;

        /* Signum: '<S70>/Sign1' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S70>/Sign1' */

        /* Signum: '<S70>/Sign2' */
        if (rtb_Saturation_n < 0.0F) {
          rtb_Saturation_n = -1.0F;
        } else {
          if (rtb_Saturation_n > 0.0F) {
            rtb_Saturation_n = 1.0F;
          }
        }

        /* End of Signum: '<S70>/Sign2' */

        /* Sum: '<S70>/Add5' incorporates:
         *  Gain: '<S70>/Gain2'
         *  Product: '<S70>/Multiply4'
         *  Sum: '<S70>/Subtract2'
         */
        rtb_Add4_d += (rtb_Add3_f - rtb_Saturation_n) * 0.5F * rtb_Integrator1_a;

        /* Update for DiscreteIntegrator: '<S65>/Integrator1' incorporates:
         *  DiscreteIntegrator: '<S65>/Integrator'
         */
        FMS_DW.Integrator1_DSTATE_n += 0.004F * FMS_DW.Integrator_DSTATE_c;

        /* Update for DiscreteIntegrator: '<S65>/Integrator' incorporates:
         *  Sum: '<S69>/Subtract6'
         */
        FMS_DW.Integrator_DSTATE_c += (rtb_Subtract3_bq -
          rtb_MathFunction_f_idx_1) * 0.004F;

        /* Update for DiscreteIntegrator: '<S66>/Integrator1' incorporates:
         *  DiscreteIntegrator: '<S66>/Integrator'
         */
        FMS_DW.Integrator1_DSTATE_p += 0.004F * FMS_DW.Integrator_DSTATE_l;

        /* Sum: '<S70>/Subtract3' */
        rtb_Add3_f = rtb_Add4_d - rtb_Switch2_m;

        /* Sum: '<S70>/Add6' */
        rtb_Subtract3_bq = rtb_Add4_d + rtb_Switch2_m;

        /* Signum: '<S70>/Sign5' incorporates:
         *  Signum: '<S70>/Sign6'
         */
        if (rtb_Add4_d < 0.0F) {
          rtb_Sum_k_tmp = -1.0F;

          /* Signum: '<S70>/Sign6' */
          rtb_MathFunction_p_idx_0 = -1.0F;
        } else if (rtb_Add4_d > 0.0F) {
          rtb_Sum_k_tmp = 1.0F;

          /* Signum: '<S70>/Sign6' */
          rtb_MathFunction_p_idx_0 = 1.0F;
        } else {
          rtb_Sum_k_tmp = rtb_Add4_d;

          /* Signum: '<S70>/Sign6' */
          rtb_MathFunction_p_idx_0 = rtb_Add4_d;
        }

        /* End of Signum: '<S70>/Sign5' */

        /* Signum: '<S70>/Sign3' */
        if (rtb_Subtract3_bq < 0.0F) {
          rtb_Subtract3_bq = -1.0F;
        } else {
          if (rtb_Subtract3_bq > 0.0F) {
            rtb_Subtract3_bq = 1.0F;
          }
        }

        /* End of Signum: '<S70>/Sign3' */

        /* Signum: '<S70>/Sign4' */
        if (rtb_Add3_f < 0.0F) {
          rtb_Add3_f = -1.0F;
        } else {
          if (rtb_Add3_f > 0.0F) {
            rtb_Add3_f = 1.0F;
          }
        }

        /* End of Signum: '<S70>/Sign4' */

        /* Update for DiscreteIntegrator: '<S66>/Integrator' incorporates:
         *  Gain: '<S70>/Gain3'
         *  Gain: '<S70>/Gain4'
         *  Product: '<S70>/Divide'
         *  Product: '<S70>/Multiply5'
         *  Product: '<S70>/Multiply6'
         *  Sum: '<S70>/Subtract4'
         *  Sum: '<S70>/Subtract5'
         *  Sum: '<S70>/Subtract6'
         */
        FMS_DW.Integrator_DSTATE_l += ((rtb_Add4_d / rtb_Switch2_m -
          rtb_Sum_k_tmp) * -rtb_Gain_hc * ((rtb_Subtract3_bq - rtb_Add3_f) *
          0.5F) - rtb_MathFunction_p_idx_0 * rtb_Gain_hc) * 0.004F;

        /* End of Outputs for SubSystem: '<S36>/Altitude' */
        break;

       case 3:
        if (FMS_DW.SwitchCase_ActiveSubsystem_f != rtPrevAction) {
          /* SystemReset for IfAction SubSystem: '<S36>/Position' incorporates:
           *  ActionPort: '<S43>/Action Port'
           */
          /* SystemReset for SwitchCase: '<S36>/Switch Case' incorporates:
           *  Chart: '<S110>/Motion State'
           *  Chart: '<S87>/Motion Status'
           *  Chart: '<S98>/Motion State'
           */
          FMS_MotionStatus_n_Reset(&FMS_DW.sf_MotionStatus_h);
          FMS_MotionState_j_Reset(&FMS_DW.sf_MotionState_l);
          FMS_DW.temporalCounter_i1_i = 0U;
          FMS_DW.is_active_c16_FMS = 0U;
          FMS_DW.is_c16_FMS = FMS_IN_NO_ACTIVE_CHILD_h;

          /* End of SystemReset for SubSystem: '<S36>/Position' */
        }

        /* Outputs for IfAction SubSystem: '<S36>/Position' incorporates:
         *  ActionPort: '<S43>/Action Port'
         */
        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S87>/Motion Status' incorporates:
         *  Abs: '<S87>/Abs'
         *  Abs: '<S87>/Abs1'
         *  Constant: '<S95>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  RelationalOperator: '<S95>/Compare'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        FMS_MotionStatus_b(fabsf(FMS_U.Pilot_Cmd.stick_throttle) >
                           FMS_PARAM.MC_THROTTLE_DZ, fabsf(FMS_U.INS_Out.vd),
                           &rtb_state_c, &FMS_DW.sf_MotionStatus_h);

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S86>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_a;
        FMS_DW.SwitchCase_ActiveSubsystem_a = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_a = 0;
          break;

         case MotionState_Brake:
         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_a = 1;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_a) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_a != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S86>/Hold Control' incorporates:
             *  ActionPort: '<S88>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S86>/Switch Case' */
            FMS_HoldControl_Reset(&FMS_DW.HoldControl_c);

            /* End of SystemReset for SubSystem: '<S86>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S86>/Hold Control' incorporates:
           *  ActionPort: '<S88>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl(FMS_U.INS_Out.h_R, &FMS_B.Merge_l,
                          &FMS_DW.HoldControl_c);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S86>/Hold Control' */
          break;

         case 1:
          /* Outputs for IfAction SubSystem: '<S86>/Move Control' incorporates:
           *  ActionPort: '<S89>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl_l(FMS_U.Pilot_Cmd.stick_throttle, FMS_U.INS_Out.h_AGL,
                            FMS_U.INS_Out.flag, &FMS_B.Merge_l);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S86>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S86>/Switch Case' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Chart: '<S98>/Motion State' incorporates:
         *  Abs: '<S98>/Abs'
         *  Abs: '<S98>/Abs1'
         *  Constant: '<S107>/Constant'
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  RelationalOperator: '<S107>/Compare'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        FMS_MotionState_e(fabsf(FMS_U.Pilot_Cmd.stick_yaw) > FMS_PARAM.MC_YAW_DZ,
                          fabsf(FMS_U.INS_Out.r), &rtb_state_c,
                          &FMS_DW.sf_MotionState_l);

        /* Logic: '<S110>/Logical Operator' incorporates:
         *  Abs: '<S110>/Abs1'
         *  Abs: '<S110>/Abs2'
         *  Constant: '<S125>/Constant'
         *  Constant: '<S126>/Constant'
         *  Inport: '<Root>/Pilot_Cmd'
         *  RelationalOperator: '<S125>/Compare'
         *  RelationalOperator: '<S126>/Compare'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtb_FixPtRelationalOperator_me = ((fabsf(FMS_U.Pilot_Cmd.stick_pitch) >
          FMS_PARAM.MC_PITCH_DZ) || (fabsf(FMS_U.Pilot_Cmd.stick_roll) >
          FMS_PARAM.MC_ROLL_DZ));

        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* Chart: '<S110>/Motion State' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Math: '<S110>/Square'
         *  Math: '<S110>/Square1'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  Sqrt: '<S110>/Sqrt'
         *  Sum: '<S110>/Add'
         */
        if (FMS_DW.temporalCounter_i1_i < 1023U) {
          FMS_DW.temporalCounter_i1_i++;
        }

        if (FMS_DW.is_active_c16_FMS == 0U) {
          FMS_DW.is_active_c16_FMS = 1U;
          FMS_DW.is_c16_FMS = FMS_IN_Move_n;
          rtb_state_ki = MotionState_Move;
        } else {
          switch (FMS_DW.is_c16_FMS) {
           case FMS_IN_Brake_o:
            rtb_state_ki = MotionState_Brake;

            /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
            if ((sqrtf(FMS_U.INS_Out.vn * FMS_U.INS_Out.vn + FMS_U.INS_Out.ve *
                       FMS_U.INS_Out.ve) <= 0.25F) ||
                (FMS_DW.temporalCounter_i1_i >= 750U)) {
              FMS_DW.is_c16_FMS = FMS_IN_Hold_d;
              rtb_state_ki = MotionState_Hold;
            } else {
              if (rtb_FixPtRelationalOperator_me) {
                FMS_DW.is_c16_FMS = FMS_IN_Move_n;
                rtb_state_ki = MotionState_Move;
              }
            }

            /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
            break;

           case FMS_IN_Hold_d:
            rtb_state_ki = MotionState_Hold;
            if (rtb_FixPtRelationalOperator_me) {
              FMS_DW.is_c16_FMS = FMS_IN_Move_n;
              rtb_state_ki = MotionState_Move;
            }
            break;

           default:
            rtb_state_ki = MotionState_Move;
            if (!rtb_FixPtRelationalOperator_me) {
              FMS_DW.is_c16_FMS = FMS_IN_Brake_o;
              FMS_DW.temporalCounter_i1_i = 0U;
              rtb_state_ki = MotionState_Brake;
            }
            break;
          }
        }

        /* End of Chart: '<S110>/Motion State' */

        /* SwitchCase: '<S109>/Switch Case' incorporates:
         *  DiscreteIntegrator: '<S120>/Integrator1'
         *  Gain: '<S112>/Gain6'
         *  Product: '<S124>/Multiply1'
         *  Sum: '<S120>/Subtract'
         *  Sum: '<S124>/Add'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_l;
        FMS_DW.SwitchCase_ActiveSubsystem_l = -1;
        switch (rtb_state_ki) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_l = 0;
          break;

         case MotionState_Brake:
         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_l = 1;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_l) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_l != rtPrevAction) {
            /* InitializeConditions for IfAction SubSystem: '<S109>/Hold Control' incorporates:
             *  ActionPort: '<S111>/Action Port'
             */
            /* InitializeConditions for SwitchCase: '<S109>/Switch Case' incorporates:
             *  Delay: '<S111>/Delay'
             */
            FMS_DW.icLoad = 1U;

            /* End of InitializeConditions for SubSystem: '<S109>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S109>/Hold Control' incorporates:
           *  ActionPort: '<S111>/Action Port'
           */
          /* Delay: '<S111>/Delay' incorporates:
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          if (FMS_DW.icLoad != 0) {
            /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
            FMS_DW.Delay_DSTATE[0] = FMS_U.INS_Out.x_R;
            FMS_DW.Delay_DSTATE[1] = FMS_U.INS_Out.y_R;

            /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          }

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* Trigonometry: '<S115>/Trigonometric Function1' incorporates:
           *  Gain: '<S114>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Transpose[0] = arm_cos_f32(-FMS_U.INS_Out.psi);

          /* Trigonometry: '<S115>/Trigonometric Function' incorporates:
           *  Gain: '<S114>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Transpose[1] = arm_sin_f32(-FMS_U.INS_Out.psi);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* SignalConversion: '<S115>/ConcatBufferAtVector Concatenate1In3' incorporates:
           *  Constant: '<S115>/Constant3'
           */
          rtb_Transpose[2] = 0.0F;

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* Gain: '<S115>/Gain' incorporates:
           *  Gain: '<S114>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Trigonometry: '<S115>/Trigonometric Function2'
           */
          rtb_Transpose[3] = -arm_sin_f32(-FMS_U.INS_Out.psi);

          /* Trigonometry: '<S115>/Trigonometric Function3' incorporates:
           *  Gain: '<S114>/Gain'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           */
          rtb_Transpose[4] = arm_cos_f32(-FMS_U.INS_Out.psi);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* SignalConversion: '<S115>/ConcatBufferAtVector Concatenate2In3' incorporates:
           *  Constant: '<S115>/Constant4'
           */
          rtb_Transpose[5] = 0.0F;

          /* SignalConversion: '<S115>/ConcatBufferAtVector ConcatenateIn3' */
          rtb_Transpose[6] = FMS_ConstB.VectorConcatenate3[0];
          rtb_Transpose[7] = FMS_ConstB.VectorConcatenate3[1];
          rtb_Transpose[8] = FMS_ConstB.VectorConcatenate3[2];

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* SignalConversion: '<S111>/TmpSignal ConversionAtMultiplyInport2' incorporates:
           *  Delay: '<S111>/Delay'
           *  Inport: '<Root>/INS_Out'
           *  SignalConversion: '<S31>/Signal Copy1'
           *  Sum: '<S111>/Sum'
           */
          rtb_Switch2_m = FMS_DW.Delay_DSTATE[0] - FMS_U.INS_Out.x_R;
          rtb_Gain_hc = FMS_DW.Delay_DSTATE[1] - FMS_U.INS_Out.y_R;

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* Product: '<S111>/Multiply' incorporates:
           *  SignalConversion: '<S111>/TmpSignal ConversionAtMultiplyInport2'
           */
          for (rtb_Compare_bv_0 = 0; rtb_Compare_bv_0 < 3; rtb_Compare_bv_0++) {
            rtb_Transpose_0[rtb_Compare_bv_0] = rtb_Transpose[rtb_Compare_bv_0 +
              3] * rtb_Gain_hc + rtb_Transpose[rtb_Compare_bv_0] * rtb_Switch2_m;
          }

          /* End of Product: '<S111>/Multiply' */

          /* Gain: '<S111>/Gain2' */
          FMS_B.Merge[0] = FMS_PARAM.MC_XY_P * rtb_Transpose_0[0];
          FMS_B.Merge[1] = FMS_PARAM.MC_XY_P * rtb_Transpose_0[1];

          /* Update for Delay: '<S111>/Delay' */
          FMS_DW.icLoad = 0U;

          /* End of Outputs for SubSystem: '<S109>/Hold Control' */
          break;

         case 1:
          if (FMS_DW.SwitchCase_ActiveSubsystem_l != rtPrevAction) {
            /* InitializeConditions for IfAction SubSystem: '<S109>/Move Control' incorporates:
             *  ActionPort: '<S112>/Action Port'
             */
            /* InitializeConditions for SwitchCase: '<S109>/Switch Case' incorporates:
             *  DiscreteIntegrator: '<S120>/Integrator'
             *  DiscreteIntegrator: '<S120>/Integrator1'
             */
            FMS_DW.Integrator1_DSTATE[0] = 0.0F;
            FMS_DW.Integrator_DSTATE[0] = 0.0F;
            FMS_DW.Integrator1_DSTATE[1] = 0.0F;
            FMS_DW.Integrator_DSTATE[1] = 0.0F;

            /* End of InitializeConditions for SubSystem: '<S109>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S109>/Move Control' incorporates:
           *  ActionPort: '<S112>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* DeadZone: '<S117>/Dead Zone' incorporates:
           *  Inport: '<Root>/Pilot_Cmd'
           *  SignalConversion: '<S31>/Signal Copy2'
           */
          if (FMS_U.Pilot_Cmd.stick_pitch > FMS_PARAM.MC_PITCH_DZ) {
            rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_pitch -
              FMS_PARAM.MC_PITCH_DZ;
          } else if (FMS_U.Pilot_Cmd.stick_pitch >= -FMS_PARAM.MC_PITCH_DZ) {
            rtb_Saturation_n = 0.0F;
          } else {
            rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_pitch -
              (-FMS_PARAM.MC_PITCH_DZ);
          }

          /* End of DeadZone: '<S117>/Dead Zone' */
          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* Gain: '<S117>/Gain' */
          rtb_Subtract3_bq = 1.0F / (1.0F - FMS_PARAM.MC_PITCH_DZ) *
            rtb_Saturation_n;

          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          /* DeadZone: '<S118>/Dead Zone' incorporates:
           *  Inport: '<Root>/Pilot_Cmd'
           *  SignalConversion: '<S31>/Signal Copy2'
           */
          if (FMS_U.Pilot_Cmd.stick_roll > FMS_PARAM.MC_ROLL_DZ) {
            rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_roll - FMS_PARAM.MC_ROLL_DZ;
          } else if (FMS_U.Pilot_Cmd.stick_roll >= -FMS_PARAM.MC_ROLL_DZ) {
            rtb_Saturation_n = 0.0F;
          } else {
            rtb_Saturation_n = FMS_U.Pilot_Cmd.stick_roll -
              (-FMS_PARAM.MC_ROLL_DZ);
          }

          /* End of DeadZone: '<S118>/Dead Zone' */
          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

          /* Gain: '<S118>/Gain' */
          rtb_Add4_d = 1.0F / (1.0F - FMS_PARAM.MC_ROLL_DZ) * rtb_Saturation_n;

          /* Sum: '<S121>/Sum of Elements' incorporates:
           *  Math: '<S121>/Square'
           *  SignalConversion: '<S121>/TmpSignal ConversionAtSquareInport1'
           *  Sum: '<S122>/Sum of Elements'
           *  Switch: '<S112>/Switch'
           */
          rtb_Saturation_n = rtb_Subtract3_bq * rtb_Subtract3_bq + rtb_Add4_d *
            rtb_Add4_d;

          /* Switch: '<S112>/Switch' incorporates:
           *  Constant: '<S116>/Constant'
           *  Product: '<S122>/Divide'
           *  RelationalOperator: '<S116>/Compare'
           *  Sqrt: '<S121>/Sqrt'
           *  Sum: '<S121>/Sum of Elements'
           */
          if (sqrtf(rtb_Saturation_n) > 1.0F) {
            /* Math: '<S122>/Math Function1'
             *
             * About '<S122>/Math Function1':
             *  Operator: sqrt
             */
            if (rtb_Saturation_n < 0.0F) {
              rtb_Add3_f = -sqrtf(fabsf(rtb_Saturation_n));
            } else {
              rtb_Add3_f = sqrtf(rtb_Saturation_n);
            }

            /* End of Math: '<S122>/Math Function1' */

            /* Switch: '<S122>/Switch' incorporates:
             *  Constant: '<S122>/Constant'
             *  Product: '<S122>/Product'
             */
            if (rtb_Add3_f > 0.0F) {
              rtb_MatrixConcatenate3[0] = rtb_Subtract3_bq;
              rtb_MatrixConcatenate3[1] = rtb_Add4_d;
              rtb_MatrixConcatenate3[2] = rtb_Add3_f;
            } else {
              rtb_MatrixConcatenate3[0] = 0.0F;
              rtb_MatrixConcatenate3[1] = 0.0F;
              rtb_MatrixConcatenate3[2] = 1.0F;
            }

            /* End of Switch: '<S122>/Switch' */
            rtb_Subtract3_bq = rtb_MatrixConcatenate3[0] /
              rtb_MatrixConcatenate3[2];
            rtb_Add4_d = rtb_MatrixConcatenate3[1] / rtb_MatrixConcatenate3[2];
          }

          /* Saturate: '<S124>/Saturation' incorporates:
           *  Constant: '<S120>/Constant'
           */
          if (FMS_PARAM.MC_STICK_SENS > 1.0F) {
            rtb_Saturation_n = 1.0F;
          } else if (FMS_PARAM.MC_STICK_SENS < 0.0F) {
            rtb_Saturation_n = 0.0F;
          } else {
            rtb_Saturation_n = FMS_PARAM.MC_STICK_SENS;
          }

          /* End of Saturate: '<S124>/Saturation' */

          /* Product: '<S124>/Multiply8' incorporates:
           *  Constant: '<S124>/Constant1'
           *  Constant: '<S124>/const1'
           *  Sum: '<S124>/Subtract8'
           */
          rtb_Switch2_m = (1.5F - rtb_Saturation_n) * 0.04F;

          /* Product: '<S124>/Multiply1' incorporates:
           *  DiscreteIntegrator: '<S120>/Integrator'
           */
          rtb_Gain_hc = FMS_DW.Integrator_DSTATE[0] * rtb_Switch2_m;
          rtb_Sum_ff[0] = rtb_Gain_hc;
          rtb_Subtract3_bq = (FMS_DW.Integrator1_DSTATE[0] -
                              FMS_PARAM.MC_VEL_XY_LIM * rtb_Subtract3_bq) +
            rtb_Gain_hc;

          /* Product: '<S124>/Multiply1' incorporates:
           *  DiscreteIntegrator: '<S120>/Integrator'
           *  DiscreteIntegrator: '<S120>/Integrator1'
           *  Gain: '<S112>/Gain6'
           *  Sum: '<S120>/Subtract'
           *  Sum: '<S124>/Add'
           */
          rtb_Gain_hc = FMS_DW.Integrator_DSTATE[1] * rtb_Switch2_m;

          /* Sum: '<S124>/Add' incorporates:
           *  DiscreteIntegrator: '<S120>/Integrator1'
           *  Gain: '<S112>/Gain6'
           *  Sum: '<S120>/Subtract'
           */
          rtb_Add4_d = (FMS_DW.Integrator1_DSTATE[1] - FMS_PARAM.MC_VEL_XY_LIM *
                        rtb_Add4_d) + rtb_Gain_hc;

          /* Product: '<S124>/Multiply7' incorporates:
           *  Constant: '<S124>/Constant'
           *  Constant: '<S124>/const'
           *  Sum: '<S124>/Subtract7'
           */
          rtb_Saturation_n = (0.5F + rtb_Saturation_n) * 588.36F;

          /* Product: '<S124>/Multiply' incorporates:
           *  Math: '<S124>/Square'
           */
          rtb_Switch2_m = rtb_Switch2_m * rtb_Switch2_m * rtb_Saturation_n;

          /* Signum: '<S124>/Sign' */
          if (rtb_Subtract3_bq < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else if (rtb_Subtract3_bq > 0.0F) {
            rtb_Add3_f = 1.0F;
          } else {
            rtb_Add3_f = rtb_Subtract3_bq;
          }

          /* Sum: '<S124>/Add2' incorporates:
           *  Abs: '<S124>/Abs'
           *  Gain: '<S124>/Gain'
           *  Gain: '<S124>/Gain1'
           *  Product: '<S124>/Multiply2'
           *  Product: '<S124>/Multiply3'
           *  Signum: '<S124>/Sign'
           *  Sqrt: '<S124>/Sqrt'
           *  Sum: '<S124>/Add1'
           *  Sum: '<S124>/Subtract'
           */
          rtb_Integrator1_a = (sqrtf((8.0F * fabsf(rtb_Subtract3_bq) +
            rtb_Switch2_m) * rtb_Switch2_m) - rtb_Switch2_m) * 0.5F * rtb_Add3_f
            + rtb_Sum_ff[0];

          /* Sum: '<S124>/Add3' incorporates:
           *  Signum: '<S124>/Sign'
           */
          rtb_Add3_f = rtb_Subtract3_bq + rtb_Switch2_m;

          /* Sum: '<S124>/Subtract1' incorporates:
           *  Signum: '<S124>/Sign'
           */
          rtb_MathFunction_f_idx_1 = rtb_Subtract3_bq - rtb_Switch2_m;

          /* Signum: '<S124>/Sign1' */
          if (rtb_Add3_f < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else {
            if (rtb_Add3_f > 0.0F) {
              rtb_Add3_f = 1.0F;
            }
          }

          /* Signum: '<S124>/Sign2' */
          if (rtb_MathFunction_f_idx_1 < 0.0F) {
            rtb_MathFunction_f_idx_1 = -1.0F;
          } else {
            if (rtb_MathFunction_f_idx_1 > 0.0F) {
              rtb_MathFunction_f_idx_1 = 1.0F;
            }
          }

          /* Sum: '<S124>/Add5' incorporates:
           *  Gain: '<S124>/Gain2'
           *  Product: '<S124>/Multiply4'
           *  Signum: '<S124>/Sign'
           *  Sum: '<S124>/Add2'
           *  Sum: '<S124>/Add4'
           *  Sum: '<S124>/Subtract2'
           */
          rtb_Integrator1_a += ((rtb_Subtract3_bq - rtb_Integrator1_a) +
                                rtb_Sum_ff[0]) * ((rtb_Add3_f -
            rtb_MathFunction_f_idx_1) * 0.5F);

          /* SignalConversion: '<S112>/OutportBufferForuv_cmd_mPs' incorporates:
           *  DiscreteIntegrator: '<S120>/Integrator1'
           */
          FMS_B.Merge[0] = FMS_DW.Integrator1_DSTATE[0];

          /* Update for DiscreteIntegrator: '<S120>/Integrator1' incorporates:
           *  DiscreteIntegrator: '<S120>/Integrator'
           */
          FMS_DW.Integrator1_DSTATE[0] += 0.004F * FMS_DW.Integrator_DSTATE[0];

          /* Signum: '<S124>/Sign4' incorporates:
           *  Sum: '<S124>/Subtract3'
           */
          rtb_Add3_f = rtb_Integrator1_a - rtb_Switch2_m;

          /* Signum: '<S124>/Sign3' incorporates:
           *  Sum: '<S124>/Add6'
           */
          rtb_Subtract3_bq = rtb_Integrator1_a + rtb_Switch2_m;

          /* Signum: '<S124>/Sign5' */
          if (rtb_Integrator1_a < 0.0F) {
            rtb_MathFunction_f_idx_1 = -1.0F;
          } else if (rtb_Integrator1_a > 0.0F) {
            rtb_MathFunction_f_idx_1 = 1.0F;
          } else {
            rtb_MathFunction_f_idx_1 = rtb_Integrator1_a;
          }

          /* Signum: '<S124>/Sign3' */
          if (rtb_Subtract3_bq < 0.0F) {
            rtb_Subtract3_bq = -1.0F;
          } else {
            if (rtb_Subtract3_bq > 0.0F) {
              rtb_Subtract3_bq = 1.0F;
            }
          }

          /* Signum: '<S124>/Sign4' */
          if (rtb_Add3_f < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else {
            if (rtb_Add3_f > 0.0F) {
              rtb_Add3_f = 1.0F;
            }
          }

          /* Signum: '<S124>/Sign6' */
          if (rtb_Integrator1_a < 0.0F) {
            rtb_Sum_k_tmp = -1.0F;
          } else if (rtb_Integrator1_a > 0.0F) {
            rtb_Sum_k_tmp = 1.0F;
          } else {
            rtb_Sum_k_tmp = rtb_Integrator1_a;
          }

          /* Update for DiscreteIntegrator: '<S120>/Integrator' incorporates:
           *  Gain: '<S124>/Gain3'
           *  Gain: '<S124>/Gain4'
           *  Product: '<S124>/Divide'
           *  Product: '<S124>/Multiply5'
           *  Product: '<S124>/Multiply6'
           *  Sum: '<S124>/Subtract4'
           *  Sum: '<S124>/Subtract5'
           *  Sum: '<S124>/Subtract6'
           */
          FMS_DW.Integrator_DSTATE[0] += ((rtb_Integrator1_a / rtb_Switch2_m -
            rtb_MathFunction_f_idx_1) * -rtb_Saturation_n * ((rtb_Subtract3_bq -
            rtb_Add3_f) * 0.5F) - rtb_Sum_k_tmp * rtb_Saturation_n) * 0.004F;

          /* Signum: '<S124>/Sign' */
          if (rtb_Add4_d < 0.0F) {
            rtb_MathFunction_f_idx_1 = -1.0F;
          } else if (rtb_Add4_d > 0.0F) {
            rtb_MathFunction_f_idx_1 = 1.0F;
          } else {
            rtb_MathFunction_f_idx_1 = rtb_Add4_d;
          }

          /* Sum: '<S124>/Add2' incorporates:
           *  Abs: '<S124>/Abs'
           *  Gain: '<S124>/Gain'
           *  Gain: '<S124>/Gain1'
           *  Product: '<S124>/Multiply2'
           *  Product: '<S124>/Multiply3'
           *  Sqrt: '<S124>/Sqrt'
           *  Sum: '<S124>/Add1'
           *  Sum: '<S124>/Subtract'
           */
          rtb_Integrator1_a = (sqrtf((8.0F * fabsf(rtb_Add4_d) + rtb_Switch2_m) *
            rtb_Switch2_m) - rtb_Switch2_m) * 0.5F * rtb_MathFunction_f_idx_1 +
            rtb_Gain_hc;

          /* Sum: '<S124>/Add3' */
          rtb_Add3_f = rtb_Add4_d + rtb_Switch2_m;

          /* Sum: '<S124>/Subtract1' */
          rtb_MathFunction_f_idx_1 = rtb_Add4_d - rtb_Switch2_m;

          /* Signum: '<S124>/Sign1' */
          if (rtb_Add3_f < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else {
            if (rtb_Add3_f > 0.0F) {
              rtb_Add3_f = 1.0F;
            }
          }

          /* Signum: '<S124>/Sign2' */
          if (rtb_MathFunction_f_idx_1 < 0.0F) {
            rtb_MathFunction_f_idx_1 = -1.0F;
          } else {
            if (rtb_MathFunction_f_idx_1 > 0.0F) {
              rtb_MathFunction_f_idx_1 = 1.0F;
            }
          }

          /* Sum: '<S124>/Add5' incorporates:
           *  Gain: '<S124>/Gain2'
           *  Product: '<S124>/Multiply4'
           *  Sum: '<S124>/Add4'
           *  Sum: '<S124>/Subtract2'
           */
          rtb_Integrator1_a += ((rtb_Add4_d - rtb_Integrator1_a) + rtb_Gain_hc) *
            ((rtb_Add3_f - rtb_MathFunction_f_idx_1) * 0.5F);

          /* SignalConversion: '<S112>/OutportBufferForuv_cmd_mPs' incorporates:
           *  DiscreteIntegrator: '<S120>/Integrator1'
           */
          FMS_B.Merge[1] = FMS_DW.Integrator1_DSTATE[1];

          /* Update for DiscreteIntegrator: '<S120>/Integrator1' incorporates:
           *  DiscreteIntegrator: '<S120>/Integrator'
           */
          FMS_DW.Integrator1_DSTATE[1] += 0.004F * FMS_DW.Integrator_DSTATE[1];

          /* Signum: '<S124>/Sign4' incorporates:
           *  Sum: '<S124>/Subtract3'
           */
          rtb_Add3_f = rtb_Integrator1_a - rtb_Switch2_m;

          /* Signum: '<S124>/Sign3' incorporates:
           *  Sum: '<S124>/Add6'
           */
          rtb_Subtract3_bq = rtb_Integrator1_a + rtb_Switch2_m;

          /* Signum: '<S124>/Sign5' */
          if (rtb_Integrator1_a < 0.0F) {
            rtb_MathFunction_f_idx_1 = -1.0F;
          } else if (rtb_Integrator1_a > 0.0F) {
            rtb_MathFunction_f_idx_1 = 1.0F;
          } else {
            rtb_MathFunction_f_idx_1 = rtb_Integrator1_a;
          }

          /* Signum: '<S124>/Sign3' */
          if (rtb_Subtract3_bq < 0.0F) {
            rtb_Subtract3_bq = -1.0F;
          } else {
            if (rtb_Subtract3_bq > 0.0F) {
              rtb_Subtract3_bq = 1.0F;
            }
          }

          /* Signum: '<S124>/Sign4' */
          if (rtb_Add3_f < 0.0F) {
            rtb_Add3_f = -1.0F;
          } else {
            if (rtb_Add3_f > 0.0F) {
              rtb_Add3_f = 1.0F;
            }
          }

          /* Signum: '<S124>/Sign6' */
          if (rtb_Integrator1_a < 0.0F) {
            rtb_Sum_k_tmp = -1.0F;
          } else if (rtb_Integrator1_a > 0.0F) {
            rtb_Sum_k_tmp = 1.0F;
          } else {
            rtb_Sum_k_tmp = rtb_Integrator1_a;
          }

          /* Update for DiscreteIntegrator: '<S120>/Integrator' incorporates:
           *  Gain: '<S124>/Gain3'
           *  Gain: '<S124>/Gain4'
           *  Product: '<S124>/Divide'
           *  Product: '<S124>/Multiply5'
           *  Product: '<S124>/Multiply6'
           *  Sum: '<S124>/Subtract4'
           *  Sum: '<S124>/Subtract5'
           *  Sum: '<S124>/Subtract6'
           */
          FMS_DW.Integrator_DSTATE[1] += ((rtb_Integrator1_a / rtb_Switch2_m -
            rtb_MathFunction_f_idx_1) * -rtb_Saturation_n * ((rtb_Subtract3_bq -
            rtb_Add3_f) * 0.5F) - rtb_Sum_k_tmp * rtb_Saturation_n) * 0.004F;

          /* End of Outputs for SubSystem: '<S109>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S109>/Switch Case' */

        /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
        /* Switch: '<S83>/Switch' incorporates:
         *  Constant: '<S83>/Constant'
         *  Saturate: '<S86>/Saturation1'
         *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy7Inport1'
         */
        if (FMS_B.Compare) {
          rtb_Add3_f = 0.5F;
        } else if (FMS_B.Merge_l > FMS_PARAM.MC_VEL_Z_LIM) {
          /* Saturate: '<S86>/Saturation1' */
          rtb_Add3_f = FMS_PARAM.MC_VEL_Z_LIM;
        } else if (FMS_B.Merge_l < -FMS_PARAM.MC_VEL_Z_LIM) {
          /* Saturate: '<S86>/Saturation1' */
          rtb_Add3_f = -FMS_PARAM.MC_VEL_Z_LIM;
        } else {
          /* Saturate: '<S86>/Saturation1' */
          rtb_Add3_f = FMS_B.Merge_l;
        }

        /* End of Switch: '<S83>/Switch' */
        /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

        /* SwitchCase: '<S97>/Switch Case' incorporates:
         *  Inport: '<Root>/INS_Out'
         *  Inport: '<Root>/Pilot_Cmd'
         *  SignalConversion: '<S31>/Signal Copy1'
         *  SignalConversion: '<S31>/Signal Copy2'
         */
        rtPrevAction = FMS_DW.SwitchCase_ActiveSubsystem_bu;
        FMS_DW.SwitchCase_ActiveSubsystem_bu = -1;
        switch (rtb_state_c) {
         case MotionState_Hold:
          FMS_DW.SwitchCase_ActiveSubsystem_bu = 0;
          break;

         case MotionState_Brake:
         case MotionState_Move:
          FMS_DW.SwitchCase_ActiveSubsystem_bu = 1;
          break;
        }

        switch (FMS_DW.SwitchCase_ActiveSubsystem_bu) {
         case 0:
          if (FMS_DW.SwitchCase_ActiveSubsystem_bu != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S97>/Hold Control' incorporates:
             *  ActionPort: '<S99>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S97>/Switch Case' */
            FMS_HoldControl_kp_Reset(&FMS_DW.HoldControl_h2);

            /* End of SystemReset for SubSystem: '<S97>/Hold Control' */
          }

          /* Outputs for IfAction SubSystem: '<S97>/Hold Control' incorporates:
           *  ActionPort: '<S99>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_HoldControl_k(FMS_U.INS_Out.psi, &FMS_B.Merge_e,
                            &FMS_DW.HoldControl_h2);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S97>/Hold Control' */
          break;

         case 1:
          if (FMS_DW.SwitchCase_ActiveSubsystem_bu != rtPrevAction) {
            /* SystemReset for IfAction SubSystem: '<S97>/Move Control' incorporates:
             *  ActionPort: '<S100>/Action Port'
             */
            /* SystemReset for SwitchCase: '<S97>/Switch Case' */
            FMS_MoveControl_ie_Reset(&FMS_DW.MoveControl_m1);

            /* End of SystemReset for SubSystem: '<S97>/Move Control' */
          }

          /* Outputs for IfAction SubSystem: '<S97>/Move Control' incorporates:
           *  ActionPort: '<S100>/Action Port'
           */
          /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
          FMS_MoveControl_k(FMS_U.Pilot_Cmd.stick_yaw, &FMS_B.Merge_e,
                            &FMS_DW.MoveControl_m1);

          /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
          /* End of Outputs for SubSystem: '<S97>/Move Control' */
          break;
        }

        /* End of SwitchCase: '<S97>/Switch Case' */

        /* Outport: '<Root>/FMS_Out' incorporates:
         *  BusAssignment: '<S43>/Bus Assignment'
         *  Constant: '<S43>/Constant'
         */
        FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

        /* BusAssignment: '<S43>/Bus Assignment' incorporates:
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion_b;
        FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1_o;
        FMS_Y.FMS_Out.ctrl_mode = FMS_ConstB.DataTypeConversion2;

        /* Saturate: '<S97>/Saturation' */
        if (FMS_B.Merge_e > FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S43>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = FMS_PARAM.MC_YAWRATE_LIM;
        } else if (FMS_B.Merge_e < -FMS_PARAM.MC_YAWRATE_LIM) {
          /* BusAssignment: '<S43>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = -FMS_PARAM.MC_YAWRATE_LIM;
        } else {
          /* BusAssignment: '<S43>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.psi_rate_cmd = FMS_B.Merge_e;
        }

        /* End of Saturate: '<S97>/Saturation' */

        /* Saturate: '<S109>/Saturation1' */
        if (FMS_B.Merge[0] > FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S43>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = FMS_PARAM.MC_VEL_XY_LIM;
        } else if (FMS_B.Merge[0] < -FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S43>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = -FMS_PARAM.MC_VEL_XY_LIM;
        } else {
          /* BusAssignment: '<S43>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.u_cmd = FMS_B.Merge[0];
        }

        if (FMS_B.Merge[1] > FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S43>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = FMS_PARAM.MC_VEL_XY_LIM;
        } else if (FMS_B.Merge[1] < -FMS_PARAM.MC_VEL_XY_LIM) {
          /* BusAssignment: '<S43>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = -FMS_PARAM.MC_VEL_XY_LIM;
        } else {
          /* BusAssignment: '<S43>/Bus Assignment' incorporates:
           *  Outport: '<Root>/FMS_Out'
           */
          FMS_Y.FMS_Out.v_cmd = FMS_B.Merge[1];
        }

        /* End of Saturate: '<S109>/Saturation1' */

        /* BusAssignment: '<S43>/Bus Assignment' incorporates:
         *  Outport: '<Root>/FMS_Out'
         */
        FMS_Y.FMS_Out.w_cmd = rtb_Add3_f;

        /* End of Outputs for SubSystem: '<S36>/Position' */
        break;

       case 4:
        /* Outputs for IfAction SubSystem: '<S36>/Unknown' incorporates:
         *  ActionPort: '<S45>/Action Port'
         */
        /* Outport: '<Root>/FMS_Out' */
        FMS_Unknown(&FMS_Y.FMS_Out, &FMS_ConstB.Unknown_i);

        /* End of Outputs for SubSystem: '<S36>/Unknown' */
        break;
      }

      /* End of SwitchCase: '<S36>/Switch Case' */
      /* End of Outputs for SubSystem: '<S32>/Assist' */
      break;

     case 3:
      /* Outputs for IfAction SubSystem: '<S32>/Manual' incorporates:
       *  ActionPort: '<S38>/Action Port'
       */
      /* Outport: '<Root>/FMS_Out' incorporates:
       *  BusAssignment: '<S38>/Bus Assignment'
       *  Constant: '<S38>/Constant'
       */
      FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

      /* BusAssignment: '<S38>/Bus Assignment' incorporates:
       *  Constant: '<S38>/Constant2'
       *  Outport: '<Root>/FMS_Out'
       */
      FMS_Y.FMS_Out.reset = 1U;
      FMS_Y.FMS_Out.status = FMS_ConstB.DataTypeConversion;
      FMS_Y.FMS_Out.state = FMS_ConstB.DataTypeConversion1;

      /* End of Outputs for SubSystem: '<S32>/Manual' */
      break;

     case 4:
      /* Outputs for IfAction SubSystem: '<S32>/Unknown' incorporates:
       *  ActionPort: '<S40>/Action Port'
       */
      /* Outport: '<Root>/FMS_Out' */
      FMS_Unknown(&FMS_Y.FMS_Out, &FMS_ConstB.Unknown);

      /* End of Outputs for SubSystem: '<S32>/Unknown' */
      break;
    }

    /* End of SwitchCase: '<S32>/Switch Case' */
    /* End of Outputs for SubSystem: '<S30>/Arm' */
    break;
  }

  /* End of SwitchCase: '<S30>/Switch Case' */

  /* DataTypeConversion: '<S33>/Data Type Conversion' incorporates:
   *  Outport: '<Root>/FMS_Out'
   */
  FMS_Y.FMS_Out.mode = (uint8_T)FMS_B.target_mode;

  /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
  /* Sum: '<S33>/Sum' incorporates:
   *  Constant: '<S33>/Constant'
   *  Outport: '<Root>/FMS_Out'
   *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy5Inport1'
   */
  FMS_Y.FMS_Out.wp_current = (uint8_T)(FMS_B.wp_index - 1);

  /* End of Outputs for SubSystem: '<S5>/FMS_Input' */

  /* BusAssignment: '<S33>/Bus Assignment' incorporates:
   *  DataStoreRead: '<S33>/Data Store Read'
   *  DiscreteIntegrator: '<S502>/Discrete-Time Integrator'
   *  Outport: '<Root>/FMS_Out'
   *  SignalConversion: '<S31>/TmpSignal ConversionAtSignal Copy4Inport1'
   */
  FMS_Y.FMS_Out.timestamp = FMS_DW.DiscreteTimeIntegrator_DSTATE_g;

  /* Outputs for Atomic SubSystem: '<S5>/FMS_Input' */
  FMS_Y.FMS_Out.wp_consume = FMS_B.wp_consume;

  /* End of Outputs for SubSystem: '<S5>/FMS_Input' */
  FMS_Y.FMS_Out.home[0] = FMS_DW.home[0];
  FMS_Y.FMS_Out.home[1] = FMS_DW.home[1];
  FMS_Y.FMS_Out.home[2] = FMS_DW.home[2];
  FMS_Y.FMS_Out.home[3] = FMS_DW.home[3];
  FMS_Y.FMS_Out.error = FMS_B.Add;

  /* RelationalOperator: '<S18>/Compare' incorporates:
   *  Constant: '<S18>/Constant'
   */
  rtb_FixPtRelationalOperator_me = (rtb_DataTypeConversion1_m == FMS_Cmd_SetHome);

  /* Outputs for Triggered SubSystem: '<S14>/SetHome' incorporates:
   *  TriggerPort: '<S21>/Trigger'
   */
  if (rtb_FixPtRelationalOperator_me && (FMS_PrevZCX.SetHome_Trig_ZCE !=
       POS_ZCSIG)) {
    /* DataStoreWrite: '<S21>/Data Store Write' incorporates:
     *  Inport: '<Root>/GCS_Cmd'
     */
    FMS_DW.home[0] = FMS_U.GCS_Cmd.param[0];
    FMS_DW.home[1] = FMS_U.GCS_Cmd.param[1];
    FMS_DW.home[2] = FMS_U.GCS_Cmd.param[2];
    FMS_DW.home[3] = FMS_U.GCS_Cmd.param[3];
  }

  FMS_PrevZCX.SetHome_Trig_ZCE = rtb_FixPtRelationalOperator_me;

  /* End of Outputs for SubSystem: '<S14>/SetHome' */

  /* Update for UnitDelay: '<S19>/Delay Input1' incorporates:
   *  Inport: '<Root>/Pilot_Cmd'
   *
   * Block description for '<S19>/Delay Input1':
   *
   *  Store in Global RAM
   */
  FMS_DW.DelayInput1_DSTATE = FMS_U.Pilot_Cmd.cmd_1;

  /* Update for UnitDelay: '<S20>/Delay Input1' incorporates:
   *  Inport: '<Root>/GCS_Cmd'
   *
   * Block description for '<S20>/Delay Input1':
   *
   *  Store in Global RAM
   */
  FMS_DW.DelayInput1_DSTATE_p = FMS_U.GCS_Cmd.cmd_1;

  /* Update for UnitDelay: '<S17>/Delay Input1' incorporates:
   *  Inport: '<Root>/Pilot_Cmd'
   *
   * Block description for '<S17>/Delay Input1':
   *
   *  Store in Global RAM
   */
  FMS_DW.DelayInput1_DSTATE_a = FMS_U.Pilot_Cmd.timestamp;

  /* Update for DiscreteIntegrator: '<S13>/Discrete-Time Integrator1' incorporates:
   *  Constant: '<S13>/Constant1'
   */
  rtb_Saturation_n = (real32_T)FMS_DW.DiscreteTimeIntegrator1_DSTAT_b +
    (real32_T)FMS_EXPORT.period;
  if (rtb_Saturation_n < 4.2949673E+9F) {
    FMS_DW.DiscreteTimeIntegrator1_DSTAT_b = (uint32_T)rtb_Saturation_n;
  } else {
    FMS_DW.DiscreteTimeIntegrator1_DSTAT_b = MAX_uint32_T;
  }

  /* End of Update for DiscreteIntegrator: '<S13>/Discrete-Time Integrator1' */

  /* Update for UnitDelay: '<S24>/Delay Input1' incorporates:
   *  Inport: '<Root>/GCS_Cmd'
   *
   * Block description for '<S24>/Delay Input1':
   *
   *  Store in Global RAM
   */
  FMS_DW.DelayInput1_DSTATE_f = FMS_U.GCS_Cmd.mode;

  /* Update for UnitDelay: '<S25>/Delay Input1' incorporates:
   *  Inport: '<Root>/GCS_Cmd'
   *
   * Block description for '<S25>/Delay Input1':
   *
   *  Store in Global RAM
   */
  FMS_DW.DelayInput1_DSTATE_d = FMS_U.GCS_Cmd.timestamp;

  /* Update for UnitDelay: '<S26>/Delay Input1' incorporates:
   *  Inport: '<Root>/Pilot_Cmd'
   *
   * Block description for '<S26>/Delay Input1':
   *
   *  Store in Global RAM
   */
  FMS_DW.DelayInput1_DSTATE_h = FMS_U.Pilot_Cmd.timestamp;

  /* Update for DiscreteIntegrator: '<S3>/Discrete-Time Integrator' incorporates:
   *  Constant: '<S3>/Constant'
   */
  FMS_DW.DiscreteTimeIntegrator_DSTATE += 0.004F;
  if (FMS_DW.DiscreteTimeIntegrator_DSTATE >= 65535.0F) {
    FMS_DW.DiscreteTimeIntegrator_DSTATE = 65535.0F;
  } else {
    if (FMS_DW.DiscreteTimeIntegrator_DSTATE <= 0.0F) {
      FMS_DW.DiscreteTimeIntegrator_DSTATE = 0.0F;
    }
  }

  /* End of Update for DiscreteIntegrator: '<S3>/Discrete-Time Integrator' */

  /* Update for DiscreteIntegrator: '<S3>/Discrete-Time Integrator1' incorporates:
   *  Constant: '<S3>/Constant'
   */
  FMS_DW.DiscreteTimeIntegrator1_DSTATE += 0.004F;
  if (FMS_DW.DiscreteTimeIntegrator1_DSTATE >= 65535.0F) {
    FMS_DW.DiscreteTimeIntegrator1_DSTATE = 65535.0F;
  } else {
    if (FMS_DW.DiscreteTimeIntegrator1_DSTATE <= 0.0F) {
      FMS_DW.DiscreteTimeIntegrator1_DSTATE = 0.0F;
    }
  }

  /* End of Update for DiscreteIntegrator: '<S3>/Discrete-Time Integrator1' */

  /* Update for DiscreteIntegrator: '<S519>/Discrete-Time Integrator5' incorporates:
   *  Gain: '<S519>/Gain'
   *  Sum: '<S519>/Sum5'
   */
  FMS_DW.DiscreteTimeIntegrator5_IC_LOAD = 0U;
  FMS_DW.DiscreteTimeIntegrator5_DSTATE[0] += (rtb_Multiply_ft[0] -
    FMS_DW.DiscreteTimeIntegrator5_DSTATE[0]) * 2.0F * 0.004F;
  FMS_DW.DiscreteTimeIntegrator5_DSTATE[1] += (rtb_Multiply_ft[1] -
    FMS_DW.DiscreteTimeIntegrator5_DSTATE[1]) * 2.0F * 0.004F;
  FMS_DW.DiscreteTimeIntegrator5_DSTATE[2] += (rtb_Multiply_ft[2] -
    FMS_DW.DiscreteTimeIntegrator5_DSTATE[2]) * 2.0F * 0.004F;

  /* Update for DiscreteIntegrator: '<S521>/Discrete-Time Integrator5' incorporates:
   *  Gain: '<S521>/Gain'
   *  Sum: '<S521>/Sum5'
   */
  FMS_DW.DiscreteTimeIntegrator5_IC_LO_a = 0U;
  FMS_DW.DiscreteTimeIntegrator5_DSTAT_d += ((real32_T)rtb_Divide_dr -
    FMS_DW.DiscreteTimeIntegrator5_DSTAT_d) * 10.0F * 0.004F;

  /* Update for DiscreteIntegrator: '<S520>/Discrete-Time Integrator5' incorporates:
   *  Gain: '<S520>/Gain'
   *  Sum: '<S520>/Sum5'
   */
  FMS_DW.DiscreteTimeIntegrator5_IC_LO_g = 0U;
  FMS_DW.DiscreteTimeIntegrator5_DSTAT_k += (rtb_Divide_l_idx_2 -
    FMS_DW.DiscreteTimeIntegrator5_DSTAT_k) * 10.0F * 0.004F;

  /* Update for UnitDelay: '<S10>/Delay Input1' incorporates:
   *  Inport: '<Root>/Auto_Cmd'
   *
   * Block description for '<S10>/Delay Input1':
   *
   *  Store in Global RAM
   */
  FMS_DW.DelayInput1_DSTATE_c = FMS_U.Auto_Cmd.timestamp;

  /* Update for DiscreteIntegrator: '<S1>/Discrete-Time Integrator' incorporates:
   *  Constant: '<S1>/Constant'
   */
  rtb_Saturation_n = (real32_T)FMS_DW.DiscreteTimeIntegrator_DSTATE_b +
    (real32_T)FMS_EXPORT.period;
  if (rtb_Saturation_n < 4.2949673E+9F) {
    FMS_DW.DiscreteTimeIntegrator_DSTATE_b = (uint32_T)rtb_Saturation_n;
  } else {
    FMS_DW.DiscreteTimeIntegrator_DSTATE_b = MAX_uint32_T;
  }

  /* End of Update for DiscreteIntegrator: '<S1>/Discrete-Time Integrator' */

  /* Update for Delay: '<S11>/Delay' */
  FMS_DW.Delay_DSTATE_o = rtb_Switch_ga;

  /* Update for DiscreteIntegrator: '<S502>/Discrete-Time Integrator' incorporates:
   *  Constant: '<S502>/Constant'
   */
  FMS_DW.DiscreteTimeIntegrator_DSTATE_g += FMS_EXPORT.period;
}

/* Model initialize function */
void FMS_init(void)
{
  /* Registration code */

  /* initialize error status */
  rtmSetErrorStatus(FMS_M, (NULL));

  /* block I/O */
  (void) memset(((void *) &FMS_B), 0,
                sizeof(B_FMS_T));

  {
    FMS_B.state = VehicleState_None;
    FMS_B.target_mode = PilotMode_None;
    FMS_B.Switch1_c = FMS_Cmd_None;
  }

  /* states (dwork) */
  (void) memset((void *)&FMS_DW, 0,
                sizeof(DW_FMS_T));

  /* external inputs */
  (void)memset(&FMS_U, 0, sizeof(ExtU_FMS_T));

  /* external outputs */
  FMS_Y.FMS_Out = FMS_rtZFMS_Out_Bus;

  /* Start for SwitchCase: '<S30>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem = -1;

  /* Start for IfAction SubSystem: '<S30>/Arm' */
  /* Start for SwitchCase: '<S32>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_b = -1;

  /* Start for IfAction SubSystem: '<S32>/SubMode' */
  /* Start for SwitchCase: '<S39>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_at = -1;

  /* Start for IfAction SubSystem: '<S39>/Return' */
  /* Start for SwitchCase: '<S450>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_g = -1;

  /* Start for SwitchCase: '<S440>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_ld = -1;

  /* End of Start for SubSystem: '<S39>/Return' */

  /* Start for IfAction SubSystem: '<S39>/Hold' */
  /* Start for SwitchCase: '<S384>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_p = -1;

  /* Start for SwitchCase: '<S362>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_pp = -1;

  /* Start for SwitchCase: '<S372>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_bn = -1;

  /* End of Start for SubSystem: '<S39>/Hold' */
  /* End of Start for SubSystem: '<S32>/SubMode' */

  /* Start for IfAction SubSystem: '<S32>/Auto' */
  /* Start for SwitchCase: '<S37>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_i = -1;

  /* Start for IfAction SubSystem: '<S37>/Mission' */
  /* Start for Resettable SubSystem: '<S152>/Mission_SubSystem' */
  /* Start for SwitchCase: '<S203>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_ai = -1;

  /* Start for SwitchCase: '<S193>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_e = -1;

  /* End of Start for SubSystem: '<S152>/Mission_SubSystem' */
  /* End of Start for SubSystem: '<S37>/Mission' */
  /* End of Start for SubSystem: '<S32>/Auto' */

  /* Start for IfAction SubSystem: '<S32>/Assist' */
  /* Start for SwitchCase: '<S36>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_f = -1;

  /* Start for IfAction SubSystem: '<S36>/Stabilize' */
  /* Start for SwitchCase: '<S140>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_fs = -1;

  /* End of Start for SubSystem: '<S36>/Stabilize' */

  /* Start for IfAction SubSystem: '<S36>/Altitude' */
  /* Start for SwitchCase: '<S51>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_m = -1;

  /* Start for SwitchCase: '<S71>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_mn = -1;

  /* End of Start for SubSystem: '<S36>/Altitude' */

  /* Start for IfAction SubSystem: '<S36>/Position' */
  /* Start for SwitchCase: '<S86>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_a = -1;

  /* Start for SwitchCase: '<S109>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_l = -1;

  /* Start for SwitchCase: '<S97>/Switch Case' */
  FMS_DW.SwitchCase_ActiveSubsystem_bu = -1;

  /* End of Start for SubSystem: '<S36>/Position' */
  /* End of Start for SubSystem: '<S32>/Assist' */
  /* End of Start for SubSystem: '<S30>/Arm' */
  FMS_PrevZCX.SetHome_Trig_ZCE = POS_ZCSIG;
  FMS_PrevZCX.Delay_Reset_ZCE_l = UNINITIALIZED_ZCSIG;
  FMS_PrevZCX.Delay_Reset_ZCE = UNINITIALIZED_ZCSIG;
  FMS_PrevZCX.Mission_SubSystem_Reset_ZCE = POS_ZCSIG;

  /* InitializeConditions for DiscreteIntegrator: '<S519>/Discrete-Time Integrator5' */
  FMS_DW.DiscreteTimeIntegrator5_IC_LOAD = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S521>/Discrete-Time Integrator5' */
  FMS_DW.DiscreteTimeIntegrator5_IC_LO_a = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S520>/Discrete-Time Integrator5' */
  FMS_DW.DiscreteTimeIntegrator5_IC_LO_g = 1U;

  /* SystemInitialize for Chart: '<Root>/SafeMode' */
  FMS_DW.is_Mode = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_active_c1_FMS = 0U;

  /* SystemInitialize for Chart: '<Root>/FMS State Machine' */
  initialize_msg_local_queues_for();
  FMS_DW.sfEvent = -1;
  FMS_DW.is_active_Combo_Stick = 0U;
  FMS_DW.is_Combo_Stick = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_active_Command_Listener = 0U;
  FMS_DW.is_Command_Listener = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_active_Lost_Return = 0U;
  FMS_DW.is_Lost_Return = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_active_Vehicle = 0U;
  FMS_DW.is_Vehicle = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_Arm = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_Assist = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_Auto = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_Mission = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_Offboard = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_Manual = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.is_SubMode = FMS_IN_NO_ACTIVE_CHILD_h;
  FMS_DW.temporalCounter_i1 = 0U;
  FMS_DW.is_active_c11_FMS = 0U;
  FMS_DW.M_msgReservedData = FMS_Cmd_None;
  FMS_DW.prep_takeoff = 0.0;
  FMS_DW.bl = false;
  FMS_DW.br = false;
  FMS_DW.prep_mission_takeoff = 0.0;
  FMS_B.wp_consume = 0U;
  FMS_B.wp_index = 1U;
  FMS_DW.chartAbsoluteTimeCounter = 0;

  /* SystemInitialize for IfAction SubSystem: '<S30>/Arm' */
  /* SystemInitialize for IfAction SubSystem: '<S32>/SubMode' */
  /* SystemInitialize for IfAction SubSystem: '<S39>/Takeoff' */
  /* InitializeConditions for Delay: '<S499>/cur_waypoint' */
  FMS_DW.icLoad_j1 = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S495>/Integrator1' */
  FMS_DW.Integrator1_DSTATE_a = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S495>/Integrator' */
  FMS_DW.Integrator_DSTATE_m = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S39>/Takeoff' */

  /* SystemInitialize for IfAction SubSystem: '<S39>/Land' */
  /* InitializeConditions for DiscreteIntegrator: '<S400>/Integrator1' */
  FMS_DW.Integrator1_DSTATE_j = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S400>/Integrator' */
  FMS_DW.Integrator_DSTATE_d = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S39>/Land' */

  /* SystemInitialize for IfAction SubSystem: '<S39>/Return' */
  /* InitializeConditions for DiscreteIntegrator: '<S433>/Discrete-Time Integrator' */
  FMS_DW.DiscreteTimeIntegrator_DSTATE_m = 0U;

  /* InitializeConditions for Delay: '<S431>/Delay1' */
  FMS_DW.Delay1_DSTATE_b = false;

  /* InitializeConditions for Delay: '<S431>/Delay' */
  FMS_DW.icLoad_l = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S432>/Acceleration_Speed' */
  FMS_DW.Acceleration_Speed_DSTATE_j = 0.0F;
  FMS_DW.Acceleration_Speed_PrevResetS_j = 0;

  /* InitializeConditions for DiscreteIntegrator: '<S479>/Discrete-Time Integrator' */
  FMS_DW.l1_heading_e = 0.0F;
  FMS_DW.DiscreteTimeIntegrator_PrevRe_e = 0;

  /* InitializeConditions for Delay: '<S409>/Delay' */
  FMS_DW.icLoad_j = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S412>/Integrator1' */
  FMS_DW.Integrator1_IC_LOADING_j = 1U;

  /* InitializeConditions for Delay: '<S408>/Delay' */
  FMS_DW.icLoad_c = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S412>/Integrator' */
  FMS_DW.Integrator_DSTATE_b = 0.0F;

  /* SystemInitialize for Chart: '<S451>/Motion State' */
  FMS_MotionState_Init(&FMS_DW.sf_MotionState);

  /* SystemInitialize for IfAction SubSystem: '<S450>/Hold Control' */
  FMS_HoldControl_c_Init(&FMS_DW.HoldControl_m);

  /* End of SystemInitialize for SubSystem: '<S450>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S450>/Move Control' */
  FMS_MoveControl_l_Init(&FMS_DW.MoveControl_j);

  /* End of SystemInitialize for SubSystem: '<S450>/Move Control' */

  /* SystemInitialize for Merge: '<S450>/Merge' */
  FMS_B.Merge_a[0] = 0.0F;
  FMS_B.Merge_a[1] = 0.0F;

  /* SystemInitialize for Chart: '<S441>/Motion Status' */
  FMS_MotionStatus_Init(&FMS_DW.sf_MotionStatus);

  /* SystemInitialize for IfAction SubSystem: '<S440>/Hold Control' */
  FMS_HoldControl_Init(&FMS_DW.HoldControl);

  /* End of SystemInitialize for SubSystem: '<S440>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S440>/Move Control' */
  FMS_MoveControl_Init(&FMS_DW.MoveControl);

  /* End of SystemInitialize for SubSystem: '<S440>/Move Control' */

  /* SystemInitialize for Merge: '<S440>/Merge' */
  FMS_B.Merge_jj = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S39>/Return' */

  /* SystemInitialize for IfAction SubSystem: '<S39>/Hold' */
  /* SystemInitialize for Chart: '<S363>/Motion Status' */
  FMS_MotionStatus_Init(&FMS_DW.sf_MotionStatus_j);

  /* SystemInitialize for Chart: '<S373>/Motion State' */
  FMS_DW.temporalCounter_i1_a = 0U;
  FMS_DW.is_active_c15_FMS = 0U;
  FMS_DW.is_c15_FMS = FMS_IN_NO_ACTIVE_CHILD_h;

  /* SystemInitialize for Chart: '<S385>/Motion State' */
  FMS_MotionState_Init(&FMS_DW.sf_MotionState_g);

  /* SystemInitialize for IfAction SubSystem: '<S384>/Hold Control' */
  FMS_HoldControl_c_Init(&FMS_DW.HoldControl_f);

  /* End of SystemInitialize for SubSystem: '<S384>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S384>/Move Control' */
  FMS_MoveControl_l_Init(&FMS_DW.MoveControl_i);

  /* End of SystemInitialize for SubSystem: '<S384>/Move Control' */

  /* SystemInitialize for Merge: '<S384>/Merge' */
  FMS_B.Merge_o[0] = 0.0F;
  FMS_B.Merge_o[1] = 0.0F;

  /* SystemInitialize for IfAction SubSystem: '<S362>/Hold Control' */
  FMS_HoldControl_Init(&FMS_DW.HoldControl_n);

  /* End of SystemInitialize for SubSystem: '<S362>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S362>/Move Control' */
  FMS_MoveControl_Init(&FMS_DW.MoveControl_n);

  /* End of SystemInitialize for SubSystem: '<S362>/Move Control' */

  /* SystemInitialize for Merge: '<S362>/Merge' */
  FMS_B.Merge_ey = 0.0F;

  /* SystemInitialize for IfAction SubSystem: '<S372>/Hold Control' */
  FMS_HoldControl_e_Init(&FMS_DW.HoldControl_k);

  /* End of SystemInitialize for SubSystem: '<S372>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S372>/Move Control' */
  /* InitializeConditions for DiscreteIntegrator: '<S381>/Integrator1' */
  FMS_DW.Integrator1_DSTATE_k = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S381>/Integrator' */
  FMS_DW.Integrator_DSTATE_h = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S372>/Move Control' */

  /* SystemInitialize for Merge: '<S372>/Merge' */
  FMS_B.Merge_n1 = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S39>/Hold' */
  /* End of SystemInitialize for SubSystem: '<S32>/SubMode' */

  /* SystemInitialize for IfAction SubSystem: '<S32>/Auto' */
  /* SystemInitialize for IfAction SubSystem: '<S37>/Mission' */
  /* InitializeConditions for UnitDelay: '<S155>/Delay Input1'
   *
   * Block description for '<S155>/Delay Input1':
   *
   *  Store in Global RAM
   */
  FMS_DW.DelayInput1_DSTATE_pe = 0U;

  /* SystemInitialize for Resettable SubSystem: '<S152>/Mission_SubSystem' */
  /* InitializeConditions for DiscreteIntegrator: '<S180>/Discrete-Time Integrator' */
  FMS_DW.DiscreteTimeIntegrator_DSTATE_k = 0U;

  /* InitializeConditions for Delay: '<S178>/Delay1' */
  FMS_DW.Delay1_DSTATE = false;

  /* InitializeConditions for Delay: '<S178>/Delay' */
  FMS_DW.icLoad_h = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S179>/Acceleration_Speed' */
  FMS_DW.Acceleration_Speed_DSTATE = 0.0F;
  FMS_DW.Acceleration_Speed_PrevResetSta = 0;

  /* InitializeConditions for DiscreteIntegrator: '<S232>/Discrete-Time Integrator' */
  FMS_DW.l1_heading = 0.0F;
  FMS_DW.DiscreteTimeIntegrator_PrevRese = 0;

  /* InitializeConditions for Delay: '<S160>/Delay' */
  FMS_DW.icLoad_k = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S162>/Integrator1' */
  FMS_DW.Integrator1_IC_LOADING = 1U;

  /* InitializeConditions for DiscreteIntegrator: '<S162>/Integrator' */
  FMS_DW.Integrator_DSTATE_i = 0.0F;

  /* SystemInitialize for Chart: '<S204>/Motion State' */
  FMS_MotionState_Init(&FMS_DW.sf_MotionState_n);

  /* SystemInitialize for IfAction SubSystem: '<S203>/Hold Control' */
  FMS_HoldControl_c_Init(&FMS_DW.HoldControl_d);

  /* End of SystemInitialize for SubSystem: '<S203>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S203>/Move Control' */
  FMS_MoveControl_l_Init(&FMS_DW.MoveControl_c);

  /* End of SystemInitialize for SubSystem: '<S203>/Move Control' */

  /* SystemInitialize for Merge: '<S203>/Merge' */
  FMS_B.Merge_n[0] = 0.0F;
  FMS_B.Merge_n[1] = 0.0F;

  /* SystemInitialize for Chart: '<S194>/Motion Status' */
  FMS_MotionStatus_Init(&FMS_DW.sf_MotionStatus_jt);

  /* SystemInitialize for IfAction SubSystem: '<S193>/Hold Control' */
  FMS_HoldControl_Init(&FMS_DW.HoldControl_a);

  /* End of SystemInitialize for SubSystem: '<S193>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S193>/Move Control' */
  FMS_MoveControl_Init(&FMS_DW.MoveControl_m);

  /* End of SystemInitialize for SubSystem: '<S193>/Move Control' */

  /* SystemInitialize for Merge: '<S193>/Merge' */
  FMS_B.Merge_e3 = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S152>/Mission_SubSystem' */
  /* End of SystemInitialize for SubSystem: '<S37>/Mission' */
  /* End of SystemInitialize for SubSystem: '<S32>/Auto' */

  /* SystemInitialize for IfAction SubSystem: '<S32>/Assist' */
  /* SystemInitialize for IfAction SubSystem: '<S36>/Stabilize' */
  /* InitializeConditions for DiscreteIntegrator: '<S134>/Integrator1' */
  FMS_DW.Integrator1_DSTATE_d = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S134>/Integrator' */
  FMS_DW.Integrator_DSTATE_o = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S135>/Integrator1' */
  FMS_DW.Integrator1_DSTATE_h = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S135>/Integrator' */
  FMS_DW.Integrator_DSTATE_c2 = 0.0F;

  /* SystemInitialize for Chart: '<S141>/Motion State' */
  FMS_MotionState_l_Init(&FMS_DW.sf_MotionState_e);

  /* SystemInitialize for IfAction SubSystem: '<S140>/Hold Control' */
  FMS_HoldControl_e_Init(&FMS_DW.HoldControl_h);

  /* End of SystemInitialize for SubSystem: '<S140>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S140>/Move Control' */
  FMS_MoveControl_o_Init(&FMS_DW.MoveControl_k);

  /* End of SystemInitialize for SubSystem: '<S140>/Move Control' */

  /* SystemInitialize for Merge: '<S140>/Merge' */
  FMS_B.Merge_j = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S36>/Stabilize' */

  /* SystemInitialize for IfAction SubSystem: '<S36>/Altitude' */
  /* InitializeConditions for DiscreteIntegrator: '<S65>/Integrator1' */
  FMS_DW.Integrator1_DSTATE_n = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S65>/Integrator' */
  FMS_DW.Integrator_DSTATE_c = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S66>/Integrator1' */
  FMS_DW.Integrator1_DSTATE_p = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S66>/Integrator' */
  FMS_DW.Integrator_DSTATE_l = 0.0F;

  /* SystemInitialize for Chart: '<S52>/Motion Status' */
  FMS_MotionStatus_o_Init(&FMS_DW.sf_MotionStatus_b);

  /* SystemInitialize for IfAction SubSystem: '<S51>/Hold Control' */
  FMS_HoldControl_Init(&FMS_DW.HoldControl_k2);

  /* End of SystemInitialize for SubSystem: '<S51>/Hold Control' */

  /* SystemInitialize for Merge: '<S51>/Merge' */
  FMS_B.Merge_lf = 0.0F;

  /* SystemInitialize for Chart: '<S72>/Motion State' */
  FMS_MotionState_l_Init(&FMS_DW.sf_MotionState_b);

  /* SystemInitialize for IfAction SubSystem: '<S71>/Hold Control' */
  FMS_HoldControl_e_Init(&FMS_DW.HoldControl_hb);

  /* End of SystemInitialize for SubSystem: '<S71>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S71>/Move Control' */
  FMS_MoveControl_o_Init(&FMS_DW.MoveControl_o);

  /* End of SystemInitialize for SubSystem: '<S71>/Move Control' */

  /* SystemInitialize for Merge: '<S71>/Merge' */
  FMS_B.Merge_h = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S36>/Altitude' */

  /* SystemInitialize for IfAction SubSystem: '<S36>/Position' */
  /* SystemInitialize for Chart: '<S87>/Motion Status' */
  FMS_MotionStatus_o_Init(&FMS_DW.sf_MotionStatus_h);

  /* SystemInitialize for IfAction SubSystem: '<S86>/Hold Control' */
  FMS_HoldControl_Init(&FMS_DW.HoldControl_c);

  /* End of SystemInitialize for SubSystem: '<S86>/Hold Control' */

  /* SystemInitialize for Chart: '<S98>/Motion State' */
  FMS_MotionState_l_Init(&FMS_DW.sf_MotionState_l);

  /* SystemInitialize for Chart: '<S110>/Motion State' */
  FMS_DW.temporalCounter_i1_i = 0U;
  FMS_DW.is_active_c16_FMS = 0U;
  FMS_DW.is_c16_FMS = FMS_IN_NO_ACTIVE_CHILD_h;

  /* SystemInitialize for IfAction SubSystem: '<S109>/Hold Control' */
  /* InitializeConditions for Delay: '<S111>/Delay' */
  FMS_DW.icLoad = 1U;

  /* End of SystemInitialize for SubSystem: '<S109>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S109>/Move Control' */
  /* InitializeConditions for DiscreteIntegrator: '<S120>/Integrator1' */
  FMS_DW.Integrator1_DSTATE[0] = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S120>/Integrator' */
  FMS_DW.Integrator_DSTATE[0] = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S109>/Move Control' */

  /* SystemInitialize for Merge: '<S109>/Merge' */
  FMS_B.Merge[0] = 0.0F;

  /* SystemInitialize for IfAction SubSystem: '<S109>/Move Control' */
  /* InitializeConditions for DiscreteIntegrator: '<S120>/Integrator1' */
  FMS_DW.Integrator1_DSTATE[1] = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S120>/Integrator' */
  FMS_DW.Integrator_DSTATE[1] = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S109>/Move Control' */

  /* SystemInitialize for Merge: '<S109>/Merge' */
  FMS_B.Merge[1] = 0.0F;

  /* SystemInitialize for Merge: '<S86>/Merge' */
  FMS_B.Merge_l = 0.0F;

  /* SystemInitialize for IfAction SubSystem: '<S97>/Hold Control' */
  FMS_HoldControl_e_Init(&FMS_DW.HoldControl_h2);

  /* End of SystemInitialize for SubSystem: '<S97>/Hold Control' */

  /* SystemInitialize for IfAction SubSystem: '<S97>/Move Control' */
  FMS_MoveControl_o_Init(&FMS_DW.MoveControl_m1);

  /* End of SystemInitialize for SubSystem: '<S97>/Move Control' */

  /* SystemInitialize for Merge: '<S97>/Merge' */
  FMS_B.Merge_e = 0.0F;

  /* End of SystemInitialize for SubSystem: '<S36>/Position' */
  /* End of SystemInitialize for SubSystem: '<S32>/Assist' */
  /* End of SystemInitialize for SubSystem: '<S30>/Arm' */
}

/* Model terminate function */
void FMS_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
