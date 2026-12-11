#ifndef SUBPUB02__VISIBILITY_CONTROL_H_
#define SUBPUB02__VISIBILITY_CONTROL_H_
#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define SUBPUB02_EXPORT __attribute__ ((dllexport))
    #define SUBPUB02_IMPORT __attribute__ ((dllimport))
  #else
    #define SUBPUB02_EXPORT __declspec(dllexport)
    #define SUBPUB02_IMPORT __declspec(dllimport)
  #endif
  #ifdef SUBPUB02_BUILDING_LIBRARY
    #define SUBPUB02_PUBLIC SUBPUB02_EXPORT
  #else
    #define SUBPUB02_PUBLIC SUBPUB02_IMPORT
  #endif
  #define SUBPUB02_PUBLIC_TYPE SUBPUB02_PUBLIC
  #define SUBPUB02_LOCAL
#else
  #define SUBPUB02_EXPORT __attribute__ ((visibility("default")))
  #define SUBPUB02_IMPORT
  #if __GNUC__ >= 4
    #define SUBPUB02_PUBLIC __attribute__ ((visibility("default")))
    #define SUBPUB02_LOCAL  __attribute__ ((visibility("hidden")))
  #else
    #define SUBPUB02_PUBLIC
    #define SUBPUB02_LOCAL
  #endif
  #define SUBPUB02_PUBLIC_TYPE
#endif
#endif  // SUBPUB02__VISIBILITY_CONTROL_H_
// Generated 17-Nov-2022 09:14:10
 