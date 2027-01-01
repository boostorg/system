// Copyright 2027 Peter Dimov.
// Distributed under the Boost Software License, Version 1.0.
// http://www.boost.org/LICENSE_1_0.txt

#include <boost/system/error_code.hpp>
#include <boost/system/error_condition.hpp>
#include <boost/core/lightweight_test.hpp>
#include <boost/config.hpp>
#include <boost/config/pragma_message.hpp>
#include <vector>
#include <map>
#include <tuple>

#if !defined(BOOST_NO_CXX20_HDR_FORMAT)
# include <format>
#endif

#if !( defined(__cpp_lib_format_ranges) && __cpp_lib_format_ranges >= 202207L )

BOOST_PRAGMA_MESSAGE( "Test skipped, because __cpp_lib_format_ranges is not >= 202207L" )
int main() {}

#elif defined(_LIBCPP_VERSION) && _LIBCPP_VERSION < 190000

BOOST_PRAGMA_MESSAGE( "Test skipped, because _LIBCPP_VERSION < 190000" )
int main() {}

#else

namespace sys = boost::system;

int main()
{
    {
        BOOST_TEST_EQ( std::format( "{:?}", sys::error_code() ), "\"system:0\"" );
        BOOST_TEST_EQ( std::format( "{}", std::vector<sys::error_code>( 1 ) ), "[\"system:0\"]" );
        BOOST_TEST_EQ( std::format( "{}", std::tuple<sys::error_code>() ), "(\"system:0\")" );
        BOOST_TEST_EQ( std::format( "{}", std::map<int, sys::error_code>{ { 1, {} } } ), "{1: \"system:0\"}" );
        BOOST_TEST_EQ( std::format( "{}", std::map<sys::error_code, int>{ { {}, 1 } } ), "{\"system:0\": 1}" );
    }

    {
        BOOST_TEST_EQ( std::format( "{:?}", sys::error_condition() ), "\"cond:generic:0\"" );
        BOOST_TEST_EQ( std::format( "{}", std::vector<sys::error_condition>( 1 ) ), "[\"cond:generic:0\"]" );
        BOOST_TEST_EQ( std::format( "{}", std::tuple<sys::error_condition>() ), "(\"cond:generic:0\")" );
        BOOST_TEST_EQ( std::format( "{}", std::map<int, sys::error_condition>{ { 1, {} } } ), "{1: \"cond:generic:0\"}" );
        BOOST_TEST_EQ( std::format( "{}", std::map<sys::error_condition, int>{ { {}, 1 } } ), "{\"cond:generic:0\": 1}" );
    }

    return boost::report_errors();
}

#endif // __cpp_lib_format_ranges
