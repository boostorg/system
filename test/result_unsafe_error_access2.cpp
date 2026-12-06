// Copyright 2017, 2021, 2026 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#define BOOST_ENABLE_ASSERT_HANDLER

#include <boost/system/result.hpp>
#include <boost/core/lightweight_test.hpp>
#include <string>

struct assertion_failure
{
};

namespace boost
{

void assertion_failed( char const* /*expr*/, char const* /*function*/, char const* /*file*/, long /*line*/ )
{
    throw assertion_failure();
}

} // namespace boost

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
        result<int> r;

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        result<int> const r;

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        BOOST_TEST( !result<int>().has_error() );
        BOOST_TEST_THROWS( result<int>().unsafe_error(), assertion_failure );
    }

    {
        result<int> r( 1 );

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        result<int> const r( 1 );

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        BOOST_TEST( !result<int>( 1 ).has_error() );
        BOOST_TEST_THROWS( result<int>( 1 ).unsafe_error(), assertion_failure );
    }

    {
        result<std::string, X> r( "s" );

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        result<std::string, X> const r( "s" );

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        BOOST_TEST(( !result<std::string, X>( "s" ).has_error() ));
        BOOST_TEST_THROWS( (result<std::string, X>( "s" ).unsafe_error()), assertion_failure );
    }

    //

    {
        result<void> r;

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        result<void> const r;

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        BOOST_TEST( !result<void>().has_error() );
        BOOST_TEST_THROWS( result<void>().unsafe_error(), assertion_failure );
    }

    //

    {
        int x1 = 1;

        result<int&> r( x1 );

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        int x1 = 1;

        result<int&> const r( x1 );

        BOOST_TEST( !r.has_error() );
        BOOST_TEST_THROWS( r.unsafe_error(), assertion_failure );
    }

    {
        int x1 = 1;

        BOOST_TEST( !result<int&>( x1 ).has_error() );
        BOOST_TEST_THROWS( result<int&>( x1 ).unsafe_error(), assertion_failure );
    }

    //

    return boost::report_errors();
}
