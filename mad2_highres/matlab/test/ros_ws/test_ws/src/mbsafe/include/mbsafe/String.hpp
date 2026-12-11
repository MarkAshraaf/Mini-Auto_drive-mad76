/**
  * MODBAS
  * mbsafe
  * String formatting
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MBSAFE_STRING_HPP_
#define MBSAFE_STRING_HPP_

#include <cstdio>
#include <string>
#include <cassert>

namespace mbsafe
{

class String
{
public:

  template< typename... Args >
  static std::string sprintf( const char* format, Args... args )
  {
    int length = std::snprintf( nullptr, 0, format, args... );
    assert( length >= 0 );

    char* buf = new char[length + 1];
    std::snprintf( buf, length + 1, format, args... );

    std::string str( buf );
    delete[] buf;
    return str;
  }

};

}

#endif
