#ifndef SUP01__VISIBILITY_CONTROL_H_
#define SUP01__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define SUP01_EXPORT __attribute__ ((dllexport))
    #define SUP01_IMPORT __attribute__ ((dllimport))
  #else
    #define SUP01_EXPORT __declspec(dllexport)
    #define SUP01_IMPORT __declspec(dllimport)
  #endif
  #ifdef SUP01_BUILDING_LIBRARY
    #define SUP01_PUBLIC SUP01_EXPORT
  #else
    #define SUP01_PUBLIC SUP01_IMPORT
  #endif
  #define SUP01_PUBLIC_TYPE SUP01_PUBLIC
  #define SUP01_LOCAL
#else
  #define SUP01_EXPORT __attribute__ ((visibility("default")))
  #define SUP01_IMPORT
  #if __GNUC__ >= 4
    #define SUP01_PUBLIC __attribute__ ((visibility("default")))
    #define SUP01_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define SUP01_PUBLIC
    #define SUP01_LOCAL
  #endif
  #define SUP01_PUBLIC_TYPE
#endif
#endif  // SUP01__VISIBILITY_CONTROL_H_
// Generated 24-Feb-2023 11:24:34
 