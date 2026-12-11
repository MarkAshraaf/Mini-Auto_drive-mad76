#ifndef SUBPUB__VISIBILITY_CONTROL_H_
#define SUBPUB__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define SUBPUB_EXPORT __attribute__ ((dllexport))
    #define SUBPUB_IMPORT __attribute__ ((dllimport))
  #else
    #define SUBPUB_EXPORT __declspec(dllexport)
    #define SUBPUB_IMPORT __declspec(dllimport)
  #endif
  #ifdef SUBPUB_BUILDING_LIBRARY
    #define SUBPUB_PUBLIC SUBPUB_EXPORT
  #else
    #define SUBPUB_PUBLIC SUBPUB_IMPORT
  #endif
  #define SUBPUB_PUBLIC_TYPE SUBPUB_PUBLIC
  #define SUBPUB_LOCAL
#else
  #define SUBPUB_EXPORT __attribute__ ((visibility("default")))
  #define SUBPUB_IMPORT
  #if __GNUC__ >= 4
    #define SUBPUB_PUBLIC __attribute__ ((visibility("default")))
    #define SUBPUB_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define SUBPUB_PUBLIC
    #define SUBPUB_LOCAL
  #endif
  #define SUBPUB_PUBLIC_TYPE
#endif
#endif  // SUBPUB__VISIBILITY_CONTROL_H_
// Generated 16-Nov-2022 10:34:27
 