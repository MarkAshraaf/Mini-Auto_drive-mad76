#ifndef V01_FT__VISIBILITY_CONTROL_H_
#define V01_FT__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define V01_FT_EXPORT __attribute__ ((dllexport))
    #define V01_FT_IMPORT __attribute__ ((dllimport))
  #else
    #define V01_FT_EXPORT __declspec(dllexport)
    #define V01_FT_IMPORT __declspec(dllimport)
  #endif
  #ifdef V01_FT_BUILDING_LIBRARY
    #define V01_FT_PUBLIC V01_FT_EXPORT
  #else
    #define V01_FT_PUBLIC V01_FT_IMPORT
  #endif
  #define V01_FT_PUBLIC_TYPE V01_FT_PUBLIC
  #define V01_FT_LOCAL
#else
  #define V01_FT_EXPORT __attribute__ ((visibility("default")))
  #define V01_FT_IMPORT
  #if __GNUC__ >= 4
    #define V01_FT_PUBLIC __attribute__ ((visibility("default")))
    #define V01_FT_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define V01_FT_PUBLIC
    #define V01_FT_LOCAL
  #endif
  #define V01_FT_PUBLIC_TYPE
#endif
#endif  // V01_FT__VISIBILITY_CONTROL_H_
// Generated 09-Aug-2023 11:14:05
 