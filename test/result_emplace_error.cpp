// Copyright 2017, 2021, 2022, 2026 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/system/result.hpp>
#include <boost/core/lightweight_test.hpp>
#include <cerrno>

using namespace boost::system;

struct X
{
    static int instances;

    X() { ++instances; }

    X( X const& ) = delete;
    X& operator=( X const& ) = delete;

    ~X() { --instances; }
};

int X::instances = 0;

struct Y
{
    static int instances;

    int v_;

    Y(): v_( 0 ) { ++instances; }
    explicit Y( int v ): v_( v ) { ++instances; }
    Y( int v1, int v2 ): v_( v1+v2 ) { ++instances; }
    Y( int v1, int v2, int v3 ): v_( v1+v2+v3 ) { ++instances; }

    Y( Y const& ) = delete; // { ++instances; }
    Y& operator=( Y const& ) = delete;

    ~Y() { --instances; }
};

int Y::instances = 0;

struct E
{
};

BOOST_NORETURN void throw_exception_from_error( Y const&, boost::source_location const& )
{
    throw E();
}

int main()
{
    BOOST_TEST_EQ( X::instances, 0 );
    BOOST_TEST_EQ( Y::instances, 0 );

    {
        result<X, Y> r;

        BOOST_TEST( r.has_value() );
        BOOST_TEST_EQ( X::instances, 1 );
        BOOST_TEST_EQ( Y::instances, 0 );

        r.emplace_error();

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 0 );
        BOOST_TEST_EQ( X::instances, 0 );
        BOOST_TEST_EQ( Y::instances, 1 );

        r.emplace_error( 1 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 1 );
        BOOST_TEST_EQ( X::instances, 0 );
        BOOST_TEST_EQ( Y::instances, 1 );

        r.emplace_error( 1, 2 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 3 );
        BOOST_TEST_EQ( X::instances, 0 );
        BOOST_TEST_EQ( Y::instances, 1 );

        r.emplace_error( 1, 2, 3 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 6 );
        BOOST_TEST_EQ( X::instances, 0 );
        BOOST_TEST_EQ( Y::instances, 1 );
    }

    {
        result<void, Y> r;

        BOOST_TEST( r.has_value() );
        BOOST_TEST_EQ( Y::instances, 0 );

        r.emplace_error();

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 0 );
        BOOST_TEST_EQ( Y::instances, 1 );

        r.emplace_error( 1 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 1 );
        BOOST_TEST_EQ( Y::instances, 1 );

        r.emplace_error( 1, 2 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 3 );
        BOOST_TEST_EQ( Y::instances, 1 );

        r.emplace_error( 1, 2, 3 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 6 );
        BOOST_TEST_EQ( Y::instances, 1 );
    }

    {
        X x;
        result<X&, Y> r( x );

        BOOST_TEST( r.has_value() );
        BOOST_TEST_EQ( X::instances, 1 );
        BOOST_TEST_EQ( Y::instances, 0 );

        r.emplace_error();

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 0 );
        BOOST_TEST_EQ( X::instances, 1 );
        BOOST_TEST_EQ( Y::instances, 1 );

        r.emplace_error( 1 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 1 );
        BOOST_TEST_EQ( X::instances, 1 );
        BOOST_TEST_EQ( Y::instances, 1 );

        r.emplace_error( 1, 2 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 3 );
        BOOST_TEST_EQ( X::instances, 1 );
        BOOST_TEST_EQ( Y::instances, 1 );

        r.emplace_error( 1, 2, 3 );

        BOOST_TEST( r.has_error() ) && BOOST_TEST_EQ( r.unsafe_error().v_, 6 );
        BOOST_TEST_EQ( X::instances, 1 );
        BOOST_TEST_EQ( Y::instances, 1 );
    }

    return boost::report_errors();
}
