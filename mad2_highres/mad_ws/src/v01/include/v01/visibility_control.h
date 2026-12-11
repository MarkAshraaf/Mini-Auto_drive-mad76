#ifndef V01__VISIBILITY_CONTROL_H_
#define V01__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define V01_EXPORT __attribute__ ((dllexport))
    #define V01_IMPORT __attribute__ ((dllimport))
  #else
    #define V01_EXPORT __declspec(dllexport)
    #define V01_IMPORT __declspec(dllimport)
  #endif
  #ifdef V01_BUILDING_LIBRARY
    #define V01_PUBLIC V01_EXPORT
  #else
    #define V01_PUBLIC V01_IMPORT
  #endif
  #define V01_PUBLIC_TYPE V01_PUBLIC
  #define V01_LOCAL
#else
  #define V01_EXPORT __attribute__ ((visibility("default")))
  #define V01_IMPORT
  #if __GNUC__ >= 4
    #define V01_PUBLIC __attribute__ ((visibility("default")))
    #define V01_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define V01_PUBLIC
    #define V01_LOCAL
  #endif
  #define V01_PUBLIC_TYPE
#endif
#endif  // V01__VISIBILITY_CONTROL_H_
// Generated 11-Feb-2024 11:00:08
 