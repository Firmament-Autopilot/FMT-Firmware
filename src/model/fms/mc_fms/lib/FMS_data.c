/*
 * File: FMS_data.c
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

/* Invariant block signals (default storage) */
const ConstB_FMS_T FMS_ConstB = {
  1.9966471893352524,                  /* '<S335>/Sum' */
  0.0066943799901413165,               /* '<S335>/Multiply3' */
  0.99330562000985867,                 /* '<S335>/Sum4' */
  0.0,                                 /* '<S334>/deg2rad2' */
  0.0,                                 /* '<S337>/SinCos' */
  1.0,                                 /* '<S337>/SinCos' */

  { 0.0F, 0.0F, 1.0F },                /* '<S115>/Vector Concatenate3' */

  { 0.0F, 0.0F, 1.0F },                /* '<S239>/Vector Concatenate3' */

  { 0.0F, 0.0F, 1.0F },                /* '<S189>/Vector Concatenate3' */
  0.616850317F,                        /* '<S168>/Square' */
  0.645964146F,                        /* '<S168>/Multiply' */
  -1.04719758F,                        /* '<S168>/Gain4' */

  { 0.0F, 0.0F, 1.0F },                /* '<S325>/Vector Concatenate3' */

  { 0.0F, 0.0F, 1.0F },                /* '<S326>/Vector Concatenate3' */

  { 0.0F, 0.0F, 1.0F },                /* '<S321>/Vector Concatenate3' */

  { 0.0F, 0.0F, 1.0F },                /* '<S329>/Vector Concatenate3' */

  { 0.0F, 0.0F, 1.0F },                /* '<S255>/Vector Concatenate3' */

  { 0.0F, 0.0F, 1.0F },                /* '<S257>/Vector Concatenate3' */

  { 0.0F, 0.0F, 1.0F },                /* '<S351>/Vector Concatenate3' */

  { 0.0F, 0.0F, 1.0F },                /* '<S353>/Vector Concatenate3' */
  0.0004F,                             /* '<S382>/Square' */
  0.00628318498F,                      /* '<S382>/Multiply' */
  -15.707963F,                         /* '<S382>/Gain4' */

  { 0.0F, 0.0F, 1.0F },                /* '<S486>/Vector Concatenate3' */

  { 0.0F, 1.0F },                      /* synthesized block */

  { 0.0F, 1.0F },                      /* '<S422>/Math Function' */
  1.0F,                                /* '<S422>/Sum of Elements' */
  1.0F,                                /* '<S422>/Math Function1' */

  { 0.0F, 0.0F },                      /* '<S422>/Product' */

  { 0.0F, 1.0F, 1.0F },                /* '<S422>/Switch' */

  { 0.0F, 1.0F },                      /* '<S422>/Divide' */
  0.616850317F,                        /* '<S418>/Square' */
  0.645964146F,                        /* '<S418>/Multiply' */
  -1.04719758F,                        /* '<S418>/Gain4' */

  { 0.0F, 0.0F, 1.0F },                /* '<S405>/Vector Concatenate3' */
  0.122499995F,                        /* '<S401>/Square' */
  1.20123494F,                         /* '<S401>/Multiply' */
  -9.806F,                             /* '<S401>/Gain4' */

  { 0.0F, 0.0F, 1.0F },                /* '<S500>/Vector Concatenate3' */
  0.122499995F,                        /* '<S496>/Square' */
  1.20123494F,                         /* '<S496>/Multiply' */
  -9.806F,                             /* '<S496>/Gain4' */
  1U,                                  /* '<S38>/Data Type Conversion' */
  12U,                                 /* '<S38>/Data Type Conversion1' */
  3U,                                  /* '<S43>/Data Type Conversion' */
  10U,                                 /* '<S43>/Data Type Conversion1' */
  5U,                                  /* '<S43>/Data Type Conversion2' */
  3U,                                  /* '<S42>/Data Type Conversion1' */
  9U,                                  /* '<S42>/Data Type Conversion2' */
  4U,                                  /* '<S42>/Data Type Conversion3' */
  3U,                                  /* '<S44>/Data Type Conversion' */
  8U,                                  /* '<S44>/Data Type Conversion1' */
  3U,                                  /* '<S44>/Data Type Conversion2' */
  3U,                                  /* '<S41>/Data Type Conversion' */
  7U,                                  /* '<S41>/Data Type Conversion1' */
  2U,                                  /* '<S41>/Data Type Conversion2' */
  3U,                                  /* '<S156>/Data Type Conversion' */
  4U,                                  /* '<S156>/Data Type Conversion1' */
  5U,                                  /* '<S156>/Data Type Conversion2' */
  3U,                                  /* '<S153>/Data Type Conversion' */
  3U,                                  /* '<S153>/Data Type Conversion1' */
  6U,                                  /* '<S153>/Data Type Conversion2' */
  3U,                                  /* '<S354>/Data Type Conversion' */
  6U,                                  /* '<S354>/Data Type Conversion1' */
  5U,                                  /* '<S354>/Data Type Conversion2' */
  3U,                                  /* '<S356>/Data Type Conversion' */
  16U,                                 /* '<S356>/Data Type Conversion1' */
  5U,                                  /* '<S356>/Data Type Conversion2' */
  3U,                                  /* '<S355>/Data Type Conversion' */
  15U,                                 /* '<S355>/Data Type Conversion1' */
  5U,                                  /* '<S355>/Data Type Conversion2' */
  3U,                                  /* '<S357>/Data Type Conversion' */
  17U,                                 /* '<S357>/Data Type Conversion1' */
  5U,                                  /* '<S357>/Data Type Conversion2' */
  2U,                                  /* '<S35>/Data Type Conversion2' */
  2U,                                  /* '<S35>/Data Type Conversion1' */
  1U,                                  /* '<S34>/Data Type Conversion' */
  1U,                                  /* '<S34>/Data Type Conversion1' */

  /* Start of '<S6>/Vehicle.Arm.Auto.Mission.LLA2FLAT' */
  {
    1.9966471893352524,                /* '<S508>/Sum' */
    0.0066943799901413165,             /* '<S508>/Multiply3' */
    0.99330562000985867                /* '<S508>/Sum4' */
  }
  ,

  /* End of '<S6>/Vehicle.Arm.Auto.Mission.LLA2FLAT' */

  /* Start of '<S32>/Unknown' */
  {
    1U,                                /* '<S40>/Data Type Conversion' */
    1U                                 /* '<S40>/Data Type Conversion1' */
  }
  ,

  /* End of '<S32>/Unknown' */

  /* Start of '<S36>/Unknown' */
  {
    1U,                                /* '<S45>/Data Type Conversion' */
    1U                                 /* '<S45>/Data Type Conversion1' */
  }
  ,

  /* End of '<S36>/Unknown' */

  /* Start of '<S37>/Unknown' */
  {
    1U,                                /* '<S154>/Data Type Conversion' */
    1U                                 /* '<S154>/Data Type Conversion1' */
  }
  ,

  /* End of '<S37>/Unknown' */

  /* Start of '<S203>/Move Control' */
  {
    0.00250000018F,                    /* '<S214>/Square' */
    0.14709F,                          /* '<S214>/Multiply' */
    -58.836F                           /* '<S214>/Gain4' */
  }
  ,

  /* End of '<S203>/Move Control' */

  /* Start of '<S203>/Hold Control' */
  {
    { 0.0F, 0.0F, 1.0F }               /* '<S210>/Vector Concatenate3' */
  }
  ,

  /* End of '<S203>/Hold Control' */

  /* Start of '<S193>/Move Control' */
  {
    0.00250000018F,                    /* '<S201>/Square' */
    0.196120009F,                      /* '<S201>/Multiply' */
    -78.448F                           /* '<S201>/Gain4' */
  }
  ,

  /* End of '<S193>/Move Control' */

  /* Start of '<S39>/Unknown' */
  {
    1U,                                /* '<S358>/Data Type Conversion' */
    1U                                 /* '<S358>/Data Type Conversion1' */
  }
  ,

  /* End of '<S39>/Unknown' */

  /* Start of '<S384>/Move Control' */
  {
    0.00250000018F,                    /* '<S395>/Square' */
    0.14709F,                          /* '<S395>/Multiply' */
    -58.836F                           /* '<S395>/Gain4' */
  }
  ,

  /* End of '<S384>/Move Control' */

  /* Start of '<S384>/Hold Control' */
  {
    { 0.0F, 0.0F, 1.0F }               /* '<S391>/Vector Concatenate3' */
  }
  ,

  /* End of '<S384>/Hold Control' */

  /* Start of '<S362>/Move Control' */
  {
    0.00250000018F,                    /* '<S370>/Square' */
    0.196120009F,                      /* '<S370>/Multiply' */
    -78.448F                           /* '<S370>/Gain4' */
  }
  ,

  /* End of '<S362>/Move Control' */

  /* Start of '<S450>/Move Control' */
  {
    0.00250000018F,                    /* '<S461>/Square' */
    0.14709F,                          /* '<S461>/Multiply' */
    -58.836F                           /* '<S461>/Gain4' */
  }
  ,

  /* End of '<S450>/Move Control' */

  /* Start of '<S450>/Hold Control' */
  {
    { 0.0F, 0.0F, 1.0F }               /* '<S457>/Vector Concatenate3' */
  }
  ,

  /* End of '<S450>/Hold Control' */

  /* Start of '<S440>/Move Control' */
  {
    0.00250000018F,                    /* '<S448>/Square' */
    0.196120009F,                      /* '<S448>/Multiply' */
    -78.448F                           /* '<S448>/Gain4' */
  }
  /* End of '<S440>/Move Control' */
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
