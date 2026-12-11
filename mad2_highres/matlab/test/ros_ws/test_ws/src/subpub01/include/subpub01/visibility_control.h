#ifndef SUBPUB01__VISIBILITY_CONTROL_H_
#define SUBPUB01__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define SUBPUB01_EXPORT __attribute__ ((dllexport))
    #define SUBPUB01_IMPORT __attribute__ ((dllimport))
  #else
    #define SUBPUB01_EXPORT __declspec(dllexport)
    #define SUBPUB01_IMPORT __declspec(dllimport)
  #endif
  #ifdef SUBPUB01_BUILDING_LIBRARY
    #define SUBPUB01_PUBLIC SUBPUB01_EXPORT
  #else
    #define SUBPUB01_PUBLIC SUBPUB01_IMPORT
  #endif
  #define SUBPUB01_PUBLIC_TYPE SUBPUB01_PUBLIC
  #define SUBPUB01_LOCAL
#else
  #define SUBPUB01_EXPORT __attribute__ ((visibility("default")))
  #define SUBPUB01_IMPORT
  #if __GNUC__ >= 4
    #define SUBPUB01_PUBLIC __attribute__ ((visibility("default")))
    #define SUBPUB01_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define SUBPUB01_PUBLIC
    #define SUBPUB01_LOCAL
  #endif
  #define SUBPUB01_PUBLIC_TYPE
#endif
#endif  // SUBPUB01__VISIBILITY_CONTROL_H_
// Generated 16-Nov-2022 15:02:22
 