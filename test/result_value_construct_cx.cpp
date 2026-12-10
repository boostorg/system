// Copyright 2017, 2021, 2026 Peter Dimov.
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/system/result.hpp>
#include <boost/config.hpp>
#include <boost/config/workaround.hpp>
#include <boost/config/pragma_message.hpp>
#include <boost/static_assert.hpp>

#if !defined(BOOST_SYSTEM_HAS_CONSTEXPR)

BOOST_PRAGMA_MESSAGE("Skipping constexpr test, BOOST_SYSTEM_HAS_CONSTEXPR isn't defined")

#else

using namespace boost::system;

int main()
{
    {
        constexpr result<int> r( 0 );

        BOOST_STATIC_ASSERT( r.has_value() );
        BOOST_STATIC_ASSERT( !r.has_error() );

        BOOST_STATIC_ASSERT( r.value() == 0 );
        BOOST_STATIC_ASSERT( *r == 0 );

        BOOST_STATIC_ASSERT( r.value_or( -1 ) == 0 );
        BOOST_STATIC_ASSERT( r.error_or( {} ) == error_code() );
    }

    {
        constexpr result<int> r( in_place_value, 1 );

        BOOST_STATIC_ASSERT( r.has_value() );
        BOOST_STATIC_ASSERT( !r.has_error() );

        BOOST_STATIC_ASSERT( r.value() == 1 );
        BOOST_STATIC_ASSERT( *r == 1 );

        BOOST_STATIC_ASSERT( r.value_or( -1 ) == 1 );
        BOOST_STATIC_ASSERT( r.error_or( {} ) == error_code() );
    }

    {
        constexpr result<void> r( in_place_value );

        BOOST_STATIC_ASSERT( r.has_value() );
        BOOST_STATIC_ASSERT( !r.has_error() );

        BOOST_STATIC_ASSERT( r.error_or( {} ) == error_code() );
    }

#if !BOOST_WORKAROUND(BOOST_MSVC, < 1960)

    {
        static int x = 1;
        constexpr result<int&> r( x );

        BOOST_STATIC_ASSERT( r.has_value() );
        BOOST_STATIC_ASSERT( !r.has_error() );

        BOOST_STATIC_ASSERT( &r.value() == &x );
        BOOST_STATIC_ASSERT( &*r == &x );

        BOOST_STATIC_ASSERT( r.error_or( {} ) == error_code() );
    }

    {
        static constexpr int x = 1;
        constexpr result<int const&> r( x );

        BOOST_STATIC_ASSERT( r.has_value() );
        BOOST_STATIC_ASSERT( !r.has_error() );

        BOOST_STATIC_ASSERT( &r.value() == &x );
        BOOST_STATIC_ASSERT( &*r == &x );

        BOOST_STATIC_ASSERT( r.value() == 1 );
        BOOST_STATIC_ASSERT( *r == 1 );

        BOOST_STATIC_ASSERT( r.value_or( -1 ) == 1 );
        BOOST_STATIC_ASSERT( r.error_or( {} ) == error_code() );
    }

#endif
}

#endif
