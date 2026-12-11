#ifndef C42_RACE_LOCATE__VISIBILITY_CONTROL_H_
#define C42_RACE_LOCATE__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define C42_RACE_LOCATE_EXPORT __attribute__ ((dllexport))
    #define C42_RACE_LOCATE_IMPORT __attribute__ ((dllimport))
  #else
    #define C42_RACE_LOCATE_EXPORT __declspec(dllexport)
    #define C42_RACE_LOCATE_IMPORT __declspec(dllimport)
  #endif
  #ifdef C42_RACE_LOCATE_BUILDING_LIBRARY
    #define C42_RACE_LOCATE_PUBLIC C42_RACE_LOCATE_EXPORT
  #else
    #define C42_RACE_LOCATE_PUBLIC C42_RACE_LOCATE_IMPORT
  #endif
  #define C42_RACE_LOCATE_PUBLIC_TYPE C42_RACE_LOCATE_PUBLIC
  #define C42_RACE_LOCATE_LOCAL
#else
  #define C42_RACE_LOCATE_EXPORT __attribute__ ((visibility("default")))
  #define C42_RACE_LOCATE_IMPORT
  #if __GNUC__ >= 4
    #define C42_RACE_LOCATE_PUBLIC __attribute__ ((visibility("default")))
    #define C42_RACE_LOCATE_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define C42_RACE_LOCATE_PUBLIC
    #define C42_RACE_LOCATE_LOCAL
  #endif
  #define C42_RACE_LOCATE_PUBLIC_TYPE
#endif
#endif  // C42_RACE_LOCATE__VISIBILITY_CONTROL_H_
// Generated 11-Jun-2025 16:13:29
 