// Copyright 2017, 2021, 2026 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/system/result.hpp>
#include <boost/core/lightweight_test.hpp>
#include <string>

using namespace boost::system;

struct X
{
    int v_;

    explicit X( int v = 0 ): v_( v ) {}

    X( X const& ) = default;
    X& operator=( X const& ) = delete;
};

int main()
{
    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int> r( ec );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error(), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int> const r( ec );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error(), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        BOOST_TEST( result<int>( ec ).has_error() ) && BOOST_TEST_EQ( result<int>( ec ).unsafe_error(), ec );
    }

    {
        result<std::string, X> r( 1 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 1 );
    }

    {
        result<std::string, X> const r( 1 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 1 );
    }

    {
        BOOST_TEST(( result<std::string, X>( 1 ).has_error() )) && BOOST_TEST_EQ( (result<std::string, X>( 1 ).unsafe_error().v_), 1 );
    }

    //

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<void> r( ec );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error(), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<void> const r( ec );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error(), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        BOOST_TEST( result<void>( ec ).has_error() ) && BOOST_TEST_EQ( result<void>( ec ).unsafe_error(), ec );
    }

    //

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int&> r( ec );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error(), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        result<int&> const r( ec );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error(), ec );
    }

    {
        auto ec = make_error_code( errc::invalid_argument );

        BOOST_TEST( result<int&>( ec ).has_error() ) && BOOST_TEST_EQ( result<int&>( ec ).unsafe_error(), ec );
    }

    //

    return boost::report_errors();
}
