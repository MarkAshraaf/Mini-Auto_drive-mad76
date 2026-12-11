#ifndef L01_FT__VISIBILITY_CONTROL_H_
#define L01_FT__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define L01_FT_EXPORT __attribute__ ((dllexport))
    #define L01_FT_IMPORT __attribute__ ((dllimport))
  #else
    #define L01_FT_EXPORT __declspec(dllexport)
    #define L01_FT_IMPORT __declspec(dllimport)
  #endif
  #ifdef L01_FT_BUILDING_LIBRARY
    #define L01_FT_PUBLIC L01_FT_EXPORT
  #else
    #define L01_FT_PUBLIC L01_FT_IMPORT
  #endif
  #define L01_FT_PUBLIC_TYPE L01_FT_PUBLIC
  #define L01_FT_LOCAL
#else
  #define L01_FT_EXPORT __attribute__ ((visibility("default")))
  #define L01_FT_IMPORT
  #if __GNUC__ >= 4
    #define L01_FT_PUBLIC __attribute__ ((visibility("default")))
    #define L01_FT_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define L01_FT_PUBLIC
    #define L01_FT_LOCAL
  #endif
  #define L01_FT_PUBLIC_TYPE
#endif
#endif  // L01_FT__VISIBILITY_CONTROL_H_
// Generated 09-Aug-2023 11:14:18
 