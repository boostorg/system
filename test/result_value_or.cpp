// Copyright 2017, 2021, 2022, 2026 Peter Dimov.
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/system/result.hpp>
#include <boost/core/lightweight_test.hpp>
#include <system_error>

using namespace boost::system;

struct X
{
    int v_;

    X( int v ): v_( v ) {}

    X( X const& ) = delete;
    X& operator=( X const& ) = delete;

    X( X&& ) = default;
    X& operator=( X&& ) = default;
};

struct Y
{
};

struct E
{
};

BOOST_NORETURN void throw_exception_from_error( Y const&, boost::source_location const& )
{
    throw E();
}

struct E2
{
};

int main()
{
    {
        result<int> r;

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), 0 );
    }

    {
        result<int> const r;

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), 0 );
    }

    {
        BOOST_TEST_EQ( result<int>().value_or( {} ), 0 );
        BOOST_TEST_EQ( result<int>().value_or( -1 ), 0 );
    }

    {
        result<int> r( 1 );

        BOOST_TEST_EQ( r.value_or( {} ), 1 );
        BOOST_TEST_EQ( r.value_or( -1 ), 1 );
    }

    {
        result<int> const r( 1 );

        BOOST_TEST_EQ( r.value_or( {} ), 1 );
        BOOST_TEST_EQ( r.value_or( -1 ), 1 );
    }

    {
        BOOST_TEST_EQ( result<int>( 1 ).value_or( {} ), 1 );
        BOOST_TEST_EQ( result<int>( 1 ).value_or( -1 ), 1 );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int> r( ec );

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), -1 );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int> const r( ec );

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), -1 );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        BOOST_TEST_EQ( result<int>( ec ).value_or( {} ), 0 );
        BOOST_TEST_EQ( result<int>( ec ).value_or( -1 ), -1 );
    }

    {
        auto ec = make_error_code( std::errc::invalid_argument );

        result<int, std::error_code> const r( ec );

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), -1 );
    }

    {
        result<int, errc::errc_t> const r( in_place_error, errc::invalid_argument );

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), -1 );
    }

    {
        result<int, std::errc> const r( std::errc::invalid_argument );

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), -1 );
    }

    {
        BOOST_TEST_EQ( result<X>( 1 ).value_or( {-1} ).v_, 1 );
    }

    {
        auto ec = Y();

#if defined(BOOST_GCC) && (BOOST_GCC >= 130000 && BOOST_GCC < 150000) && defined(__SANITIZE_ADDRESS__)
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif

        BOOST_TEST_EQ( (result<X, Y>( ec ).value_or( {-1} ).v_), -1 );

#if defined(BOOST_GCC) && (BOOST_GCC >= 130000 && BOOST_GCC < 150000) && defined(__SANITIZE_ADDRESS__)
# pragma GCC diagnostic pop
#endif
    }

    //

    {
        int x1 = 1;

        result<int&> r( x1 );

        BOOST_TEST_EQ( r.value_or( {} ), 1 );
        BOOST_TEST_EQ( r.value_or( -1 ), 1 );
    }

    {
        int x1 = 1;

        result<int&> const r( x1 );

        BOOST_TEST_EQ( r.value_or( {} ), 1 );
        BOOST_TEST_EQ( r.value_or( -1 ), 1 );
    }

    {
        int x1 = 1;

        BOOST_TEST_EQ( result<int&>( x1 ).value_or( {} ), 1 );
        BOOST_TEST_EQ( result<int&>( x1 ).value_or( -1 ), 1 );
    }

    {
        int x1 = 1;

        result<int const&> r( x1 );

        BOOST_TEST_EQ( r.value_or( {} ), 1 );
        BOOST_TEST_EQ( r.value_or( -1 ), 1 );
    }

    {
        int x1 = 1;

        result<int const&> const r( x1 );

        BOOST_TEST_EQ( r.value_or( {} ), 1 );
        BOOST_TEST_EQ( r.value_or( -1 ), 1 );
    }

    {
        int x1 = 1;

        BOOST_TEST_EQ( result<int const&>( x1 ).value_or( {} ), 1 );
        BOOST_TEST_EQ( result<int const&>( x1 ).value_or( -1 ), 1 );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int&> r( ec );

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), -1 );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int&> const r( ec );

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), -1 );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        BOOST_TEST_EQ( result<int&>( ec ).value_or( {} ), 0 );
        BOOST_TEST_EQ( result<int&>( ec ).value_or( -1 ), -1 );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int const&> r( ec );

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), -1 );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int const&> const r( ec );

        BOOST_TEST_EQ( r.value_or( {} ), 0 );
        BOOST_TEST_EQ( r.value_or( -1 ), -1 );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        BOOST_TEST_EQ( result<int const&>( ec ).value_or( {} ), 0 );
        BOOST_TEST_EQ( result<int const&>( ec ).value_or( -1 ), -1 );
    }

    //

    return boost::report_errors();
}
