#ifndef C46_RACE_OBSACTION__VISIBILITY_CONTROL_H_
#define C46_RACE_OBSACTION__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define C46_RACE_OBSACTION_EXPORT __attribute__ ((dllexport))
    #define C46_RACE_OBSACTION_IMPORT __attribute__ ((dllimport))
  #else
    #define C46_RACE_OBSACTION_EXPORT __declspec(dllexport)
    #define C46_RACE_OBSACTION_IMPORT __declspec(dllimport)
  #endif
  #ifdef C46_RACE_OBSACTION_BUILDING_LIBRARY
    #define C46_RACE_OBSACTION_PUBLIC C46_RACE_OBSACTION_EXPORT
  #else
    #define C46_RACE_OBSACTION_PUBLIC C46_RACE_OBSACTION_IMPORT
  #endif
  #define C46_RACE_OBSACTION_PUBLIC_TYPE C46_RACE_OBSACTION_PUBLIC
  #define C46_RACE_OBSACTION_LOCAL
#else
  #define C46_RACE_OBSACTION_EXPORT __attribute__ ((visibility("default")))
  #define C46_RACE_OBSACTION_IMPORT
  #if __GNUC__ >= 4
    #define C46_RACE_OBSACTION_PUBLIC __attribute__ ((visibility("default")))
    #define C46_RACE_OBSACTION_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define C46_RACE_OBSACTION_PUBLIC
    #define C46_RACE_OBSACTION_LOCAL
  #endif
  #define C46_RACE_OBSACTION_PUBLIC_TYPE
#endif
#endif  // C46_RACE_OBSACTION__VISIBILITY_CONTROL_H_
// Generated 27-Oct-2025 08:36:47
 