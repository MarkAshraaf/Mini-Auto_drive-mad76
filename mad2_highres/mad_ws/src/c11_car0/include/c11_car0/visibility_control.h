#ifndef C11_CAR0__VISIBILITY_CONTROL_H_
#define C11_CAR0__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define C11_CAR0_EXPORT __attribute__ ((dllexport))
    #define C11_CAR0_IMPORT __attribute__ ((dllimport))
  #else
    #define C11_CAR0_EXPORT __declspec(dllexport)
    #define C11_CAR0_IMPORT __declspec(dllimport)
  #endif
  #ifdef C11_CAR0_BUILDING_LIBRARY
    #define C11_CAR0_PUBLIC C11_CAR0_EXPORT
  #else
    #define C11_CAR0_PUBLIC C11_CAR0_IMPORT
  #endif
  #define C11_CAR0_PUBLIC_TYPE C11_CAR0_PUBLIC
  #define C11_CAR0_LOCAL
#else
  #define C11_CAR0_EXPORT __attribute__ ((visibility("default")))
  #define C11_CAR0_IMPORT
  #if __GNUC__ >= 4
    #define C11_CAR0_PUBLIC __attribute__ ((visibility("default")))
    #define C11_CAR0_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define C11_CAR0_PUBLIC
    #define C11_CAR0_LOCAL
  #endif
  #define C11_CAR0_PUBLIC_TYPE
#endif
#endif  // C11_CAR0__VISIBILITY_CONTROL_H_
// Generated 09-May-2024 12:22:48
 