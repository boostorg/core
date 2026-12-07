// Test for boost/core/bit.hpp (bit_ceil)
//
// Copyright 2020 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/core/bit.hpp>
#include <boost/core/lightweight_test.hpp>
#include <boost/core/detail/splitmix64.hpp>
#include <boost/cstdint.hpp>
#include <limits>

template<class T> void test_bit_ceil( T x )
{
    if( !boost::core::has_single_bit( x ) )
    {
        x = static_cast<T>( x >> 1 );
    }

    T y = boost::core::bit_ceil( x );

    BOOST_TEST( boost::core::has_single_bit( y ) );
    BOOST_TEST_GE( +y, +x );

    if( x == 0 )
    {
        BOOST_TEST_EQ( y, 1 );
    }
    else
    {
        BOOST_TEST_LT( y >> 1, +x );
    }
}

#if defined(__SIZEOF_INT128__)

void test_bit_ceil( __uint128_t x )
{
    typedef __uint128_t T;

    if( !boost::core::has_single_bit( x ) )
    {
        x = static_cast<T>( x >> 1 );
    }

    T y = boost::core::bit_ceil( x );

    BOOST_TEST( boost::core::has_single_bit( y ) );
    BOOST_TEST( y >= x );

    if( x == 0 )
    {
        BOOST_TEST( y == 1 );
    }
    else
    {
        BOOST_TEST( ( y >> 1 ) < x );
    }
}

#endif

template<class T> void test_bit_ceil2()
{
    test_bit_ceil( static_cast<T>( 0 ) );

    for( int i = 0; i < boost::core::detail::numeric_limits<T>::digits; ++i )
    {
        T x = static_cast<T>( T(1) << i );

        test_bit_ceil( x );
        test_bit_ceil( static_cast<T>( x | x >> 1 ) );
        test_bit_ceil( static_cast<T>( x | x >> 1 | x >> 2 ) );
    }
}

int main()
{
    {
        test_bit_ceil2<unsigned char>();
        test_bit_ceil2<unsigned short>();
        test_bit_ceil2<unsigned int>();
        test_bit_ceil2<unsigned long>();
        test_bit_ceil2<boost::ulong_long_type>();
#if defined(__SIZEOF_INT128__)
        test_bit_ceil2<__uint128_t>();
#endif
    }

    boost::detail::splitmix64 rng;

    for( int i = 0; i < 1000; ++i )
    {
        boost::uint64_t x = rng();

        test_bit_ceil( static_cast<unsigned char>( x ) );
        test_bit_ceil( static_cast<unsigned short>( x ) );
        test_bit_ceil( static_cast<unsigned int>( x ) );
        test_bit_ceil( static_cast<unsigned long>( x ) );
        test_bit_ceil( static_cast<boost::ulong_long_type>( x ) );
    }

#if defined(__SIZEOF_INT128__)

    for( int i = 0; i < 1000; ++i )
    {
        boost::uint64_t x1 = rng();
        boost::uint64_t x2 = rng();

        test_bit_ceil( static_cast<__uint128_t>( x1 ) );
        test_bit_ceil( static_cast<__uint128_t>( x1 ) << 64 | x2 );
    }

#endif

    return boost::report_errors();
}
