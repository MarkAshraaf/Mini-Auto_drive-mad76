#ifndef C01_CAR1__VISIBILITY_CONTROL_H_
#define C01_CAR1__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define C01_CAR1_EXPORT __attribute__ ((dllexport))
    #define C01_CAR1_IMPORT __attribute__ ((dllimport))
  #else
    #define C01_CAR1_EXPORT __declspec(dllexport)
    #define C01_CAR1_IMPORT __declspec(dllimport)
  #endif
  #ifdef C01_CAR1_BUILDING_LIBRARY
    #define C01_CAR1_PUBLIC C01_CAR1_EXPORT
  #else
    #define C01_CAR1_PUBLIC C01_CAR1_IMPORT
  #endif
  #define C01_CAR1_PUBLIC_TYPE C01_CAR1_PUBLIC
  #define C01_CAR1_LOCAL
#else
  #define C01_CAR1_EXPORT __attribute__ ((visibility("default")))
  #define C01_CAR1_IMPORT
  #if __GNUC__ >= 4
    #define C01_CAR1_PUBLIC __attribute__ ((visibility("default")))
    #define C01_CAR1_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define C01_CAR1_PUBLIC
    #define C01_CAR1_LOCAL
  #endif
  #define C01_CAR1_PUBLIC_TYPE
#endif
#endif  // C01_CAR1__VISIBILITY_CONTROL_H_
// Generated 11-Feb-2024 10:59:04
 