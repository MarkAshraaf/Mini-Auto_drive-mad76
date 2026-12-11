#ifndef C02_CAR0_FT__VISIBILITY_CONTROL_H_
#define C02_CAR0_FT__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define C02_CAR0_FT_EXPORT __attribute__ ((dllexport))
    #define C02_CAR0_FT_IMPORT __attribute__ ((dllimport))
  #else
    #define C02_CAR0_FT_EXPORT __declspec(dllexport)
    #define C02_CAR0_FT_IMPORT __declspec(dllimport)
  #endif
  #ifdef C02_CAR0_FT_BUILDING_LIBRARY
    #define C02_CAR0_FT_PUBLIC C02_CAR0_FT_EXPORT
  #else
    #define C02_CAR0_FT_PUBLIC C02_CAR0_FT_IMPORT
  #endif
  #define C02_CAR0_FT_PUBLIC_TYPE C02_CAR0_FT_PUBLIC
  #define C02_CAR0_FT_LOCAL
#else
  #define C02_CAR0_FT_EXPORT __attribute__ ((visibility("default")))
  #define C02_CAR0_FT_IMPORT
  #if __GNUC__ >= 4
    #define C02_CAR0_FT_PUBLIC __attribute__ ((visibility("default")))
    #define C02_CAR0_FT_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define C02_CAR0_FT_PUBLIC
    #define C02_CAR0_FT_LOCAL
  #endif
  #define C02_CAR0_FT_PUBLIC_TYPE
#endif
#endif  // C02_CAR0_FT__VISIBILITY_CONTROL_H_
// Generated 09-Aug-2023 11:12:23
 