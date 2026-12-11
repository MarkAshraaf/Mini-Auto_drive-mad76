#ifndef GATE0__VISIBILITY_CONTROL_H_
#define GATE0__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define GATE0_EXPORT __attribute__ ((dllexport))
    #define GATE0_IMPORT __attribute__ ((dllimport))
  #else
    #define GATE0_EXPORT __declspec(dllexport)
    #define GATE0_IMPORT __declspec(dllimport)
  #endif
  #ifdef GATE0_BUILDING_LIBRARY
    #define GATE0_PUBLIC GATE0_EXPORT
  #else
    #define GATE0_PUBLIC GATE0_IMPORT
  #endif
  #define GATE0_PUBLIC_TYPE GATE0_PUBLIC
  #define GATE0_LOCAL
#else
  #define GATE0_EXPORT __attribute__ ((visibility("default")))
  #define GATE0_IMPORT
  #if __GNUC__ >= 4
    #define GATE0_PUBLIC __attribute__ ((visibility("default")))
    #define GATE0_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define GATE0_PUBLIC
    #define GATE0_LOCAL
  #endif
  #define GATE0_PUBLIC_TYPE
#endif
#endif  // GATE0__VISIBILITY_CONTROL_H_
// Generated 09-Aug-2023 11:13:24
 