#ifndef SUP01_CAR0__VISIBILITY_CONTROL_H_
#define SUP01_CAR0__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define SUP01_CAR0_EXPORT __attribute__ ((dllexport))
    #define SUP01_CAR0_IMPORT __attribute__ ((dllimport))
  #else
    #define SUP01_CAR0_EXPORT __declspec(dllexport)
    #define SUP01_CAR0_IMPORT __declspec(dllimport)
  #endif
  #ifdef SUP01_CAR0_BUILDING_LIBRARY
    #define SUP01_CAR0_PUBLIC SUP01_CAR0_EXPORT
  #else
    #define SUP01_CAR0_PUBLIC SUP01_CAR0_IMPORT
  #endif
  #define SUP01_CAR0_PUBLIC_TYPE SUP01_CAR0_PUBLIC
  #define SUP01_CAR0_LOCAL
#else
  #define SUP01_CAR0_EXPORT __attribute__ ((visibility("default")))
  #define SUP01_CAR0_IMPORT
  #if __GNUC__ >= 4
    #define SUP01_CAR0_PUBLIC __attribute__ ((visibility("default")))
    #define SUP01_CAR0_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define SUP01_CAR0_PUBLIC
    #define SUP01_CAR0_LOCAL
  #endif
  #define SUP01_CAR0_PUBLIC_TYPE
#endif
#endif  // SUP01_CAR0__VISIBILITY_CONTROL_H_
// Generated 09-Aug-2023 11:12:41
 