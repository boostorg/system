// Copyright 2017, 2021, 2026 Peter Dimov.
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/system/result.hpp>
#include <boost/core/lightweight_test.hpp>
#include <string>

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

int main()
{
    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int> r;

        BOOST_TEST_EQ( r.error_or( {} ), error_code() );
        BOOST_TEST_EQ( r.error_or( ec ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int> const r;

        BOOST_TEST_EQ( r.error_or( {} ), error_code() );
        BOOST_TEST_EQ( r.error_or( ec ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        BOOST_TEST_EQ( result<int>().error_or( {} ), error_code() );
        BOOST_TEST_EQ( result<int>().error_or( ec ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int> r( 1 );

        BOOST_TEST_EQ( r.error_or( {} ), error_code() );
        BOOST_TEST_EQ( r.error_or( ec ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int> const r( 1 );

        BOOST_TEST_EQ( r.error_or( {} ), error_code() );
        BOOST_TEST_EQ( r.error_or( ec ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        BOOST_TEST_EQ( result<int>( 1 ).error_or( {} ), error_code() );
        BOOST_TEST_EQ( result<int>( 1 ).error_or( ec ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );
        auto ec2 = make_error_code( errc::not_enough_memory );

        result<int> r( ec );

        BOOST_TEST_EQ( r.error_or( {} ), ec );
        BOOST_TEST_EQ( r.error_or( ec2 ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );
        auto ec2 = make_error_code( errc::not_enough_memory );

        result<int> const r( ec );

        BOOST_TEST_EQ( r.error_or( {} ), ec );
        BOOST_TEST_EQ( r.error_or( ec2 ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );
        auto ec2 = make_error_code( errc::not_enough_memory );

        BOOST_TEST_EQ( result<int>( ec ).error_or( {} ), ec );
        BOOST_TEST_EQ( result<int>( ec ).error_or( ec2 ), ec );
    }

    {
        BOOST_TEST_EQ( (result<std::string, X>( 1 ).error_or( {-1} ).v_), 1 );
    }

    {
        BOOST_TEST_EQ( (result<std::string, X>( "s" ).error_or( {-1} ).v_), -1 );
    }

    //

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<void> r;

        BOOST_TEST_EQ( r.error_or( {} ), error_code() );
        BOOST_TEST_EQ( r.error_or( ec ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<void> const r;

        BOOST_TEST_EQ( r.error_or( {} ), error_code() );
        BOOST_TEST_EQ( r.error_or( ec ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

#if defined(BOOST_GCC) && (BOOST_GCC >= 130000 && BOOST_GCC < 150000) && defined(__SANITIZE_ADDRESS__)
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif

        BOOST_TEST_EQ( result<void>().error_or( {} ), error_code() );
        BOOST_TEST_EQ( result<void>().error_or( ec ), ec );

#if defined(BOOST_GCC) && (BOOST_GCC >= 130000 && BOOST_GCC < 150000) && defined(__SANITIZE_ADDRESS__)
# pragma GCC diagnostic pop
#endif
    }

    {
        auto ec = make_error_code( errc::invalid_argument );
        auto ec2 = make_error_code( errc::not_enough_memory );

        result<void> r( ec );

        BOOST_TEST_EQ( r.error_or( {} ), ec );
        BOOST_TEST_EQ( r.error_or( ec2 ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );
        auto ec2 = make_error_code( errc::not_enough_memory );

        result<void> const r( ec );

        BOOST_TEST_EQ( r.error_or( {} ), ec );
        BOOST_TEST_EQ( r.error_or( ec2 ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );
        auto ec2 = make_error_code( errc::not_enough_memory );

        BOOST_TEST_EQ( result<void>( ec ).error_or( {} ), ec );
        BOOST_TEST_EQ( result<void>( ec ).error_or( ec2 ), ec );
    }

    //

    {
        int x1 = 1;

        auto ec = make_error_code( errc::invalid_argument );

        result<int&> r( x1 );

        BOOST_TEST_EQ( r.error_or( {} ), error_code() );
        BOOST_TEST_EQ( r.error_or( ec ), ec );
    }

    {
        int x1 = 1;

        auto ec = make_error_code( errc::invalid_argument );

        result<int&> const r( x1 );

        BOOST_TEST_EQ( r.error_or( {} ), error_code() );
        BOOST_TEST_EQ( r.error_or( ec ), ec );
    }

    {
        int x1 = 1;

        auto ec = make_error_code( errc::invalid_argument );

        BOOST_TEST_EQ( result<int&>( x1 ).error_or( {} ), error_code() );
        BOOST_TEST_EQ( result<int&>( x1 ).error_or( ec ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );
        auto ec2 = make_error_code( errc::not_enough_memory );

        result<int&> r( ec );

        BOOST_TEST_EQ( r.error_or( {} ), ec );
        BOOST_TEST_EQ( r.error_or( ec2 ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );
        auto ec2 = make_error_code( errc::not_enough_memory );

        result<int&> const r( ec );

        BOOST_TEST_EQ( r.error_or( {} ), ec );
        BOOST_TEST_EQ( r.error_or( ec2 ), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );
        auto ec2 = make_error_code( errc::not_enough_memory );

        BOOST_TEST_EQ( result<int&>( ec ).error_or( {} ), ec );
        BOOST_TEST_EQ( result<int&>( ec ).error_or( ec2 ), ec );
    }

    //

    return boost::report_errors();
}
