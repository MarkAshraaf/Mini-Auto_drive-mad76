#ifndef P02_CAR0_FT__VISIBILITY_CONTROL_H_
#define P02_CAR0_FT__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define P02_CAR0_FT_EXPORT __attribute__ ((dllexport))
    #define P02_CAR0_FT_IMPORT __attribute__ ((dllimport))
  #else
    #define P02_CAR0_FT_EXPORT __declspec(dllexport)
    #define P02_CAR0_FT_IMPORT __declspec(dllimport)
  #endif
  #ifdef P02_CAR0_FT_BUILDING_LIBRARY
    #define P02_CAR0_FT_PUBLIC P02_CAR0_FT_EXPORT
  #else
    #define P02_CAR0_FT_PUBLIC P02_CAR0_FT_IMPORT
  #endif
  #define P02_CAR0_FT_PUBLIC_TYPE P02_CAR0_FT_PUBLIC
  #define P02_CAR0_FT_LOCAL
#else
  #define P02_CAR0_FT_EXPORT __attribute__ ((visibility("default")))
  #define P02_CAR0_FT_IMPORT
  #if __GNUC__ >= 4
    #define P02_CAR0_FT_PUBLIC __attribute__ ((visibility("default")))
    #define P02_CAR0_FT_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define P02_CAR0_FT_PUBLIC
    #define P02_CAR0_FT_LOCAL
  #endif
  #define P02_CAR0_FT_PUBLIC_TYPE
#endif
#endif  // P02_CAR0_FT__VISIBILITY_CONTROL_H_
// Generated 09-Aug-2023 11:11:26
 