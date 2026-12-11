#ifndef GATE1__VISIBILITY_CONTROL_H_
#define GATE1__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define GATE1_EXPORT __attribute__ ((dllexport))
    #define GATE1_IMPORT __attribute__ ((dllimport))
  #else
    #define GATE1_EXPORT __declspec(dllexport)
    #define GATE1_IMPORT __declspec(dllimport)
  #endif
  #ifdef GATE1_BUILDING_LIBRARY
    #define GATE1_PUBLIC GATE1_EXPORT
  #else
    #define GATE1_PUBLIC GATE1_IMPORT
  #endif
  #define GATE1_PUBLIC_TYPE GATE1_PUBLIC
  #define GATE1_LOCAL
#else
  #define GATE1_EXPORT __attribute__ ((visibility("default")))
  #define GATE1_IMPORT
  #if __GNUC__ >= 4
    #define GATE1_PUBLIC __attribute__ ((visibility("default")))
    #define GATE1_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define GATE1_PUBLIC
    #define GATE1_LOCAL
  #endif
  #define GATE1_PUBLIC_TYPE
#endif
#endif  // GATE1__VISIBILITY_CONTROL_H_
// Generated 09-Aug-2023 11:13:49
 