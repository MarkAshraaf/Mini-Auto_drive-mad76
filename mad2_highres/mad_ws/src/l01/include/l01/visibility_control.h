#ifndef L01__VISIBILITY_CONTROL_H_
#define L01__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define L01_EXPORT __attribute__ ((dllexport))
    #define L01_IMPORT __attribute__ ((dllimport))
  #else
    #define L01_EXPORT __declspec(dllexport)
    #define L01_IMPORT __declspec(dllimport)
  #endif
  #ifdef L01_BUILDING_LIBRARY
    #define L01_PUBLIC L01_EXPORT
  #else
    #define L01_PUBLIC L01_IMPORT
  #endif
  #define L01_PUBLIC_TYPE L01_PUBLIC
  #define L01_LOCAL
#else
  #define L01_EXPORT __attribute__ ((visibility("default")))
  #define L01_IMPORT
  #if __GNUC__ >= 4
    #define L01_PUBLIC __attribute__ ((visibility("default")))
    #define L01_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define L01_PUBLIC
    #define L01_LOCAL
  #endif
  #define L01_PUBLIC_TYPE
#endif
#endif  // L01__VISIBILITY_CONTROL_H_
// Generated 11-Feb-2024 11:00:18
 