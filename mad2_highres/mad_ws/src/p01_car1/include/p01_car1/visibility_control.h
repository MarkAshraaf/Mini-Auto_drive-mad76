#ifndef P01_CAR1__VISIBILITY_CONTROL_H_
#define P01_CAR1__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define P01_CAR1_EXPORT __attribute__ ((dllexport))
    #define P01_CAR1_IMPORT __attribute__ ((dllimport))
  #else
    #define P01_CAR1_EXPORT __declspec(dllexport)
    #define P01_CAR1_IMPORT __declspec(dllimport)
  #endif
  #ifdef P01_CAR1_BUILDING_LIBRARY
    #define P01_CAR1_PUBLIC P01_CAR1_EXPORT
  #else
    #define P01_CAR1_PUBLIC P01_CAR1_IMPORT
  #endif
  #define P01_CAR1_PUBLIC_TYPE P01_CAR1_PUBLIC
  #define P01_CAR1_LOCAL
#else
  #define P01_CAR1_EXPORT __attribute__ ((visibility("default")))
  #define P01_CAR1_IMPORT
  #if __GNUC__ >= 4
    #define P01_CAR1_PUBLIC __attribute__ ((visibility("default")))
    #define P01_CAR1_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define P01_CAR1_PUBLIC
    #define P01_CAR1_LOCAL
  #endif
  #define P01_CAR1_PUBLIC_TYPE
#endif
#endif  // P01_CAR1__VISIBILITY_CONTROL_H_
// Generated 11-Feb-2024 10:59:58
 