//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Planner_types.h
//
// Code generated for Simulink model 'Planner'.
//
// Model version                  : 1.532
// Simulink Coder version         : 9.3 (R2020a) 18-Nov-2019
// C/C++ source code generated on : Fri Sep 25 13:52:58 2020
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_Planner_types_h_
#define RTW_HEADER_Planner_types_h_
#include "rtwtypes.h"

// Model Code Variants
#ifndef DEFINED_TYPEDEF_FOR_MANEUVER_
#define DEFINED_TYPEDEF_FOR_MANEUVER_

typedef struct {
  real_T vmax;
  uint8_T type;
  real_T xManeuverEnd;
  uint32_T lapCount;
  boolean_T disableLaneMonitor;
  boolean_T isnew;
} MANEUVER;

#endif

#ifndef DEFINED_TYPEDEF_FOR_SPLINE_
#define DEFINED_TYPEDEF_FOR_SPLINE_

typedef struct {
  uint32_T breakslen;
  real_T points[2904];
  real_T coefs[7744];
  uint32_T segments[968];
  boolean_T periodic;
} SPLINE;

#endif

#ifndef DEFINED_TYPEDEF_FOR_CAROUTPUTSEXT_
#define DEFINED_TYPEDEF_FOR_CAROUTPUTSEXT_

typedef struct {
  real_T s1;
  real_T s2;
  real_T psi;
  real_T beta;
  real_T v;
  real_T x;
  uint8_T time;
} CAROUTPUTSEXT;

#endif

#ifndef DEFINED_TYPEDEF_FOR_CARINPUTS_
#define DEFINED_TYPEDEF_FOR_CARINPUTS_

typedef struct {
  uint8_T cmd;
  real_T pedals;
  real_T steering;
} CARINPUTS;

#endif

#ifndef DEFINED_TYPEDEF_FOR_DRIVEMANEUVER_
#define DEFINED_TYPEDEF_FOR_DRIVEMANEUVER_

typedef struct {
  real_T vmax;
  uint8_T type;
  real_T xManeuverEnd;
  uint32_T lapCount;
  boolean_T disableLaneMonitor;
  boolean_T isnew;
  uint32_T breakslen;
  real_T points[2904];
  real_T coefs[7744];
  uint32_T segments[968];
  boolean_T periodic;
} DRIVEMANEUVER;

#endif

#ifndef DEFINED_TYPEDEF_FOR_OCCUPANCYGRID_
#define DEFINED_TYPEDEF_FOR_OCCUPANCYGRID_

typedef struct {
  real_T resolution;
  boolean_T grid[15000];
} OCCUPANCYGRID;

#endif

#ifndef DEFINED_TYPEDEF_FOR_struct_QuZu2udJQRJfbu8RxOtQVE_
#define DEFINED_TYPEDEF_FOR_struct_QuZu2udJQRJfbu8RxOtQVE_

typedef struct {
  real_T long_min;
  real_T long_max;
  real_T long_step;
  real_T lat_min;
  real_T lat_max;
  real_T lat_step;
  real_T time_min;
  real_T time_max;
  real_T time_step;
  real_T DeviationOffset;
  real_T MaxAcceleration;
  real_T TimeResolution;
  real_T NumSegments;
  real_T MaxCurvature;
} struct_QuZu2udJQRJfbu8RxOtQVE;

#endif

// Custom Type definition for MATLAB Function: '<S1>/MATLAB Function'
#ifndef struct_tag_s9q8dwG2YVta1ZicsfWMdlG
#define struct_tag_s9q8dwG2YVta1ZicsfWMdlG

struct tag_s9q8dwG2YVta1ZicsfWMdlG
{
  real_T Time;
  real_T Deviation;
  real_T ArcLength;
  real_T LateralSmoothness;
  real_T LongitudinalSmoothness;
};

#endif                                 //struct_tag_s9q8dwG2YVta1ZicsfWMdlG

#ifndef typedef_s9q8dwG2YVta1ZicsfWMdlG_Plann_T
#define typedef_s9q8dwG2YVta1ZicsfWMdlG_Plann_T

typedef struct tag_s9q8dwG2YVta1ZicsfWMdlG s9q8dwG2YVta1ZicsfWMdlG_Plann_T;

#endif                                 //typedef_s9q8dwG2YVta1ZicsfWMdlG_Plann_T

#ifndef struct_tag_so98qpifSnYm6To5Rt59xhG
#define struct_tag_so98qpifSnYm6To5Rt59xhG

struct tag_so98qpifSnYm6To5Rt59xhG
{
  real_T MaxCurvature;
  real_T MaxAcceleration;
};

#endif                                 //struct_tag_so98qpifSnYm6To5Rt59xhG

#ifndef typedef_so98qpifSnYm6To5Rt59xhG_Plann_T
#define typedef_so98qpifSnYm6To5Rt59xhG_Plann_T

typedef struct tag_so98qpifSnYm6To5Rt59xhG so98qpifSnYm6To5Rt59xhG_Plann_T;

#endif                                 //typedef_so98qpifSnYm6To5Rt59xhG_Plann_T

#ifndef struct_tag_Gzlo7aauJY9TwWK0Bg0K7G
#define struct_tag_Gzlo7aauJY9TwWK0Bg0K7G

struct tag_Gzlo7aauJY9TwWK0Bg0K7G
{
  int32_T __dummy;
};

#endif                                 //struct_tag_Gzlo7aauJY9TwWK0Bg0K7G

#ifndef typedef_stateSpaceSE2_Planner_T
#define typedef_stateSpaceSE2_Planner_T

typedef struct tag_Gzlo7aauJY9TwWK0Bg0K7G stateSpaceSE2_Planner_T;

#endif                                 //typedef_stateSpaceSE2_Planner_T

#ifndef struct_emxArray_boolean_T
#define struct_emxArray_boolean_T

struct emxArray_boolean_T
{
  boolean_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 //struct_emxArray_boolean_T

#ifndef typedef_emxArray_boolean_T_Planner_T
#define typedef_emxArray_boolean_T_Planner_T

typedef struct emxArray_boolean_T emxArray_boolean_T_Planner_T;

#endif                                 //typedef_emxArray_boolean_T_Planner_T

#ifndef struct_emxArray_real_T
#define struct_emxArray_real_T

struct emxArray_real_T
{
  real_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 //struct_emxArray_real_T

#ifndef typedef_emxArray_real_T_Planner_T
#define typedef_emxArray_real_T_Planner_T

typedef struct emxArray_real_T emxArray_real_T_Planner_T;

#endif                                 //typedef_emxArray_real_T_Planner_T

// Custom Type definition for MATLAB Function: '<S1>/MATLAB Function'
#ifndef struct_tag_5o3TTXhvGmcFoCqAuLVwJE
#define struct_tag_5o3TTXhvGmcFoCqAuLVwJE

struct tag_5o3TTXhvGmcFoCqAuLVwJE
{
  emxArray_real_T_Planner_T *Longitudinal;
  emxArray_real_T_Planner_T *Lateral;
  emxArray_real_T_Planner_T *Time;
  real_T Speed;
  real_T Acceleration;
};

#endif                                 //struct_tag_5o3TTXhvGmcFoCqAuLVwJE

#ifndef typedef_s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T
#define typedef_s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T

typedef struct tag_5o3TTXhvGmcFoCqAuLVwJE s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T;

#endif                                 //typedef_s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T

#ifndef struct_tag_UFqnYN6OvTO8OMeXhu2SDG
#define struct_tag_UFqnYN6OvTO8OMeXhu2SDG

struct tag_UFqnYN6OvTO8OMeXhu2SDG
{
  emxArray_real_T_Planner_T *ReferencePathPoints;
};

#endif                                 //struct_tag_UFqnYN6OvTO8OMeXhu2SDG

#ifndef typedef_c_nav_algs_internal_FrenetRef_T
#define typedef_c_nav_algs_internal_FrenetRef_T

typedef struct tag_UFqnYN6OvTO8OMeXhu2SDG c_nav_algs_internal_FrenetRef_T;

#endif                                 //typedef_c_nav_algs_internal_FrenetRef_T

#ifndef struct_tag_tjj9IZq4AOoQfzydmX1oIE
#define struct_tag_tjj9IZq4AOoQfzydmX1oIE

struct tag_tjj9IZq4AOoQfzydmX1oIE
{
  real_T TimeResolution;
  s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T TerminalStates;
  c_nav_algs_internal_FrenetRef_T *ReferencePathObject;
  s9q8dwG2YVta1ZicsfWMdlG_Plann_T Weights;
  real_T NumSegments;
  real_T DeviationOffset;
};

#endif                                 //struct_tag_tjj9IZq4AOoQfzydmX1oIE

#ifndef typedef_nav_algs_internal_FrenetSampl_T
#define typedef_nav_algs_internal_FrenetSampl_T

typedef struct tag_tjj9IZq4AOoQfzydmX1oIE nav_algs_internal_FrenetSampl_T;

#endif                                 //typedef_nav_algs_internal_FrenetSampl_T

// Custom Type definition for MATLAB Function: '<S1>/MATLAB Function'
#ifndef struct_tag_fNpIsTsLKOZRc4A1kkk1CG
#define struct_tag_fNpIsTsLKOZRc4A1kkk1CG

struct tag_fNpIsTsLKOZRc4A1kkk1CG
{
  emxArray_real_T_Planner_T *f1;
};

#endif                                 //struct_tag_fNpIsTsLKOZRc4A1kkk1CG

#ifndef typedef_cell_wrap_39_Planner_T
#define typedef_cell_wrap_39_Planner_T

typedef struct tag_fNpIsTsLKOZRc4A1kkk1CG cell_wrap_39_Planner_T;

#endif                                 //typedef_cell_wrap_39_Planner_T

#ifndef struct_emxArray_uint32_T
#define struct_emxArray_uint32_T

struct emxArray_uint32_T
{
  uint32_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 //struct_emxArray_uint32_T

#ifndef typedef_emxArray_uint32_T_Planner_T
#define typedef_emxArray_uint32_T_Planner_T

typedef struct emxArray_uint32_T emxArray_uint32_T_Planner_T;

#endif                                 //typedef_emxArray_uint32_T_Planner_T

#ifndef struct_emxArray_int32_T
#define struct_emxArray_int32_T

struct emxArray_int32_T
{
  int32_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 //struct_emxArray_int32_T

#ifndef typedef_emxArray_int32_T_Planner_T
#define typedef_emxArray_int32_T_Planner_T

typedef struct emxArray_int32_T emxArray_int32_T_Planner_T;

#endif                                 //typedef_emxArray_int32_T_Planner_T

#ifndef struct_emxArray_char_T
#define struct_emxArray_char_T

struct emxArray_char_T
{
  char_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 //struct_emxArray_char_T

#ifndef typedef_emxArray_char_T_Planner_T
#define typedef_emxArray_char_T_Planner_T

typedef struct emxArray_char_T emxArray_char_T_Planner_T;

#endif                                 //typedef_emxArray_char_T_Planner_T

#ifndef struct_emxArray_int8_T
#define struct_emxArray_int8_T

struct emxArray_int8_T
{
  int8_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 //struct_emxArray_int8_T

#ifndef typedef_emxArray_int8_T_Planner_T
#define typedef_emxArray_int8_T_Planner_T

typedef struct emxArray_int8_T emxArray_int8_T_Planner_T;

#endif                                 //typedef_emxArray_int8_T_Planner_T

#ifndef struct_tag_gP3wMOphQ0xrW17K3vh59C
#define struct_tag_gP3wMOphQ0xrW17K3vh59C

struct tag_gP3wMOphQ0xrW17K3vh59C
{
  emxArray_real_T_Planner_T *f1;
};

#endif                                 //struct_tag_gP3wMOphQ0xrW17K3vh59C

#ifndef typedef_cell_wrap_40_Planner_T
#define typedef_cell_wrap_40_Planner_T

typedef struct tag_gP3wMOphQ0xrW17K3vh59C cell_wrap_40_Planner_T;

#endif                                 //typedef_cell_wrap_40_Planner_T

// Custom Type definition for MATLAB Function: '<S1>/MATLAB Function'
#ifndef struct_tag_Ak5x4P5HnLNNzJrKjuTtsG
#define struct_tag_Ak5x4P5HnLNNzJrKjuTtsG

struct tag_Ak5x4P5HnLNNzJrKjuTtsG
{
  real_T Head[2];
  real_T Size[2];
};

#endif                                 //struct_tag_Ak5x4P5HnLNNzJrKjuTtsG

#ifndef typedef_c_matlabshared_autonomous_int_T
#define typedef_c_matlabshared_autonomous_int_T

typedef struct tag_Ak5x4P5HnLNNzJrKjuTtsG c_matlabshared_autonomous_int_T;

#endif                                 //typedef_c_matlabshared_autonomous_int_T

#ifndef struct_tag_J9EWjdYNKCyUVUom27ZizB
#define struct_tag_J9EWjdYNKCyUVUom27ZizB

struct tag_J9EWjdYNKCyUVUom27ZizB
{
  real_T Coefficients[6];
  real_T StartCondition[3];
  real_T EndCondition[3];
  real_T Variable;
};

#endif                                 //struct_tag_J9EWjdYNKCyUVUom27ZizB

#ifndef typedef_c_nav_algs_internal_QuinticQu_T
#define typedef_c_nav_algs_internal_QuinticQu_T

typedef struct tag_J9EWjdYNKCyUVUom27ZizB c_nav_algs_internal_QuinticQu_T;

#endif                                 //typedef_c_nav_algs_internal_QuinticQu_T

#ifndef struct_tag_bFZ8PDyBZFoRsxFk0SzZyD
#define struct_tag_bFZ8PDyBZFoRsxFk0SzZyD

struct tag_bFZ8PDyBZFoRsxFk0SzZyD
{
  boolean_T ConstVal;
  c_matlabshared_autonomous_int_T *Index;
  emxArray_boolean_T_Planner_T *Buffer;
};

#endif                                 //struct_tag_bFZ8PDyBZFoRsxFk0SzZyD

#ifndef typedef_d_matlabshared_autonomous_int_T
#define typedef_d_matlabshared_autonomous_int_T

typedef struct tag_bFZ8PDyBZFoRsxFk0SzZyD d_matlabshared_autonomous_int_T;

#endif                                 //typedef_d_matlabshared_autonomous_int_T

#ifndef struct_tag_Izv6UAdSrSvtEkKUzcaeDC
#define struct_tag_Izv6UAdSrSvtEkKUzcaeDC

struct tag_Izv6UAdSrSvtEkKUzcaeDC
{
  real_T Resolution;
  real_T GridSize[2];
  real_T GridOriginInLocal[2];
  real_T LocalOriginInWorld[2];
  real_T Width;
  real_T Height;
  c_matlabshared_autonomous_int_T Index;
  d_matlabshared_autonomous_int_T Buffer;
  boolean_T DefaultValueInternal;
  boolean_T HasParent;
};

#endif                                 //struct_tag_Izv6UAdSrSvtEkKUzcaeDC

#ifndef typedef_binaryOccupancyMap_Planner_T
#define typedef_binaryOccupancyMap_Planner_T

typedef struct tag_Izv6UAdSrSvtEkKUzcaeDC binaryOccupancyMap_Planner_T;

#endif                                 //typedef_binaryOccupancyMap_Planner_T

// Custom Type definition for MATLAB Function: '<S1>/MATLAB Function'
#ifndef struct_tag_fhzYLGPfn7BCotWpMIpy4B
#define struct_tag_fhzYLGPfn7BCotWpMIpy4B

struct tag_fhzYLGPfn7BCotWpMIpy4B
{
  emxArray_real_T_Planner_T *Trajectory;
  real_T Cost;
  real_T MaxAcceleration;
  real_T MaxCurvature;
  real_T Feasible[4];
};

#endif                                 //struct_tag_fhzYLGPfn7BCotWpMIpy4B

#ifndef typedef_s_fhzYLGPfn7BCotWpMIpy4B_Plan_T
#define typedef_s_fhzYLGPfn7BCotWpMIpy4B_Plan_T

typedef struct tag_fhzYLGPfn7BCotWpMIpy4B s_fhzYLGPfn7BCotWpMIpy4B_Plan_T;

#endif                                 //typedef_s_fhzYLGPfn7BCotWpMIpy4B_Plan_T

#ifndef struct_emxArray_tag_fhzYLGPfn7BCotWpMI
#define struct_emxArray_tag_fhzYLGPfn7BCotWpMI

struct emxArray_tag_fhzYLGPfn7BCotWpMI
{
  s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 //struct_emxArray_tag_fhzYLGPfn7BCotWpMI

#ifndef typedef_emxArray_s_fhzYLGPfn7BCotWpMI_T
#define typedef_emxArray_s_fhzYLGPfn7BCotWpMI_T

typedef struct emxArray_tag_fhzYLGPfn7BCotWpMI emxArray_s_fhzYLGPfn7BCotWpMI_T;

#endif                                 //typedef_emxArray_s_fhzYLGPfn7BCotWpMI_T

// Custom Type definition for MATLAB Function: '<S1>/MATLAB Function'
#ifndef struct_tag_eyutqFl1WcZsu8CcdBLtIE
#define struct_tag_eyutqFl1WcZsu8CcdBLtIE

struct tag_eyutqFl1WcZsu8CcdBLtIE
{
  stateSpaceSE2_Planner_T *StateSpace;
  binaryOccupancyMap_Planner_T *Map;
  real_T XYIndices[2];
  boolean_T SkipStateValidation;
  emxArray_boolean_T_Planner_T *ValidMatrix;
  real_T MapBounds[4];
};

#endif                                 //struct_tag_eyutqFl1WcZsu8CcdBLtIE

#ifndef typedef_validatorOccupancyMap_Planner_T
#define typedef_validatorOccupancyMap_Planner_T

typedef struct tag_eyutqFl1WcZsu8CcdBLtIE validatorOccupancyMap_Planner_T;

#endif                                 //typedef_validatorOccupancyMap_Planner_T

#ifndef struct_tag_2qehVlQZBBR59CVd1m8sU
#define struct_tag_2qehVlQZBBR59CVd1m8sU

struct tag_2qehVlQZBBR59CVd1m8sU
{
  so98qpifSnYm6To5Rt59xhG_Plann_T FeasibilityParameters;
  real_T NumSegments;
  emxArray_s_fhzYLGPfn7BCotWpMI_T *TrajectoryList;
  nav_algs_internal_FrenetSampl_T *SamplerObject;
  c_nav_algs_internal_FrenetRef_T *ReferencePathObject;
  validatorOccupancyMap_Planner_T *StateValidator;
  real_T BestTrajectoryIndex;
  real_T BestTrajectoryCost;
  s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T InternalTerminalStates;
  emxArray_real_T_Planner_T *InternalWaypoints;
};

#endif                                 //struct_tag_2qehVlQZBBR59CVd1m8sU

#ifndef typedef_trajectoryOptimalFrenet_Plann_T
#define typedef_trajectoryOptimalFrenet_Plann_T

typedef struct tag_2qehVlQZBBR59CVd1m8sU trajectoryOptimalFrenet_Plann_T;

#endif                                 //typedef_trajectoryOptimalFrenet_Plann_T

// Custom Type definition for MATLAB Function: '<S1>/MATLAB Function'
#ifndef struct_tag_szqnTJIHd2dpptWN9NLoEHF
#define struct_tag_szqnTJIHd2dpptWN9NLoEHF

struct tag_szqnTJIHd2dpptWN9NLoEHF
{
  real_T Cost;
  real_T MaxAcceleration;
  real_T MaxCurvature;
  real_T Feasible[4];
};

#endif                                 //struct_tag_szqnTJIHd2dpptWN9NLoEHF

#ifndef typedef_szqnTJIHd2dpptWN9NLoEHF_Plann_T
#define typedef_szqnTJIHd2dpptWN9NLoEHF_Plann_T

typedef struct tag_szqnTJIHd2dpptWN9NLoEHF szqnTJIHd2dpptWN9NLoEHF_Plann_T;

#endif                                 //typedef_szqnTJIHd2dpptWN9NLoEHF_Plann_T

#ifndef struct_emxArray_tag_szqnTJIHd2dpptWN9N
#define struct_emxArray_tag_szqnTJIHd2dpptWN9N

struct emxArray_tag_szqnTJIHd2dpptWN9N
{
  szqnTJIHd2dpptWN9NLoEHF_Plann_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 //struct_emxArray_tag_szqnTJIHd2dpptWN9N

#ifndef typedef_emxArray_szqnTJIHd2dpptWN9NLo_T
#define typedef_emxArray_szqnTJIHd2dpptWN9NLo_T

typedef struct emxArray_tag_szqnTJIHd2dpptWN9N emxArray_szqnTJIHd2dpptWN9NLo_T;

#endif                                 //typedef_emxArray_szqnTJIHd2dpptWN9NLo_T

#ifndef struct_emxArray_tag_J9EWjdYNKCyUVUom27
#define struct_emxArray_tag_J9EWjdYNKCyUVUom27

struct emxArray_tag_J9EWjdYNKCyUVUom27
{
  c_nav_algs_internal_QuinticQu_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 //struct_emxArray_tag_J9EWjdYNKCyUVUom27

#ifndef typedef_emxArray_c_nav_algs_internal__T
#define typedef_emxArray_c_nav_algs_internal__T

typedef struct emxArray_tag_J9EWjdYNKCyUVUom27 emxArray_c_nav_algs_internal__T;

#endif                                 //typedef_emxArray_c_nav_algs_internal__T

#ifndef typedef_emxArray_creal_T_Planner_T
#define typedef_emxArray_creal_T_Planner_T

typedef struct {
  creal_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
} emxArray_creal_T_Planner_T;

#endif                                 //typedef_emxArray_creal_T_Planner_T

#ifndef struct_tag_BMhwijt9Vm1qwE93ETsjSC
#define struct_tag_BMhwijt9Vm1qwE93ETsjSC

struct tag_BMhwijt9Vm1qwE93ETsjSC
{
  emxArray_creal_T_Planner_T *f1;
};

#endif                                 //struct_tag_BMhwijt9Vm1qwE93ETsjSC

#ifndef typedef_cell_wrap_38_Planner_T
#define typedef_cell_wrap_38_Planner_T

typedef struct tag_BMhwijt9Vm1qwE93ETsjSC cell_wrap_38_Planner_T;

#endif                                 //typedef_cell_wrap_38_Planner_T
#endif                                 // RTW_HEADER_Planner_types_h_

//
// File trailer for generated code.
//
// [EOF]
//
