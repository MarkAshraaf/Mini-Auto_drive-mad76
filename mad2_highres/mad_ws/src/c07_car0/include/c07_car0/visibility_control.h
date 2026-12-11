#ifndef C07_CAR0__VISIBILITY_CONTROL_H_
#define C07_CAR0__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define C07_CAR0_EXPORT __attribute__ ((dllexport))
    #define C07_CAR0_IMPORT __attribute__ ((dllimport))
  #else
    #define C07_CAR0_EXPORT __declspec(dllexport)
    #define C07_CAR0_IMPORT __declspec(dllimport)
  #endif
  #ifdef C07_CAR0_BUILDING_LIBRARY
    #define C07_CAR0_PUBLIC C07_CAR0_EXPORT
  #else
    #define C07_CAR0_PUBLIC C07_CAR0_IMPORT
  #endif
  #define C07_CAR0_PUBLIC_TYPE C07_CAR0_PUBLIC
  #define C07_CAR0_LOCAL
#else
  #define C07_CAR0_EXPORT __attribute__ ((visibility("default")))
  #define C07_CAR0_IMPORT
  #if __GNUC__ >= 4
    #define C07_CAR0_PUBLIC __attribute__ ((visibility("default")))
    #define C07_CAR0_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define C07_CAR0_PUBLIC
    #define C07_CAR0_LOCAL
  #endif
  #define C07_CAR0_PUBLIC_TYPE
#endif
#endif  // C07_CAR0__VISIBILITY_CONTROL_H_
// Generated 09-May-2024 11:20:01
 