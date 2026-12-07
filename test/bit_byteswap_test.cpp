// Test for boost/core/bit.hpp (byteswap)
//
// Copyright 2023, 2026 Peter Dimov
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#include <boost/core/bit.hpp>
#include <boost/core/lightweight_test.hpp>
#include <boost/cstdint.hpp>

int main()
{
    BOOST_TEST_EQ( boost::core::byteswap( (boost::int8_t)0x01 ), 0x01 );
    BOOST_TEST_EQ( boost::core::byteswap( (boost::uint8_t)0xF1 ), 0xF1 );

    BOOST_TEST_EQ( boost::core::byteswap( (boost::int16_t)0x0102 ), 0x0201 );
    BOOST_TEST_EQ( boost::core::byteswap( (boost::uint16_t)0xF1E2 ), 0xE2F1 );

    BOOST_TEST_EQ( boost::core::byteswap( (boost::int32_t)0x01020304 ), 0x04030201 );
    BOOST_TEST_EQ( boost::core::byteswap( (boost::uint32_t)0xF1E2D3C4u ), 0xC4D3E2F1u );

    BOOST_TEST_EQ( boost::core::byteswap( (boost::int64_t)0x01020304 << 32 | 0x05060708 ), (boost::int64_t)0x08070605 << 32 | 0x04030201 );
    BOOST_TEST_EQ( boost::core::byteswap( (boost::uint64_t)0xF1E2D3C4u << 32 | 0xB5A69788u ), (boost::uint64_t)0x8897A6B5u << 32 | 0xC4D3E2F1u );

#if defined(__SIZEOF_INT128__)

    {
        __int128_t x = static_cast<__int128_t>( 0x00010203 ) << 96 | static_cast<__int128_t>( 0x04050607 ) << 64 | static_cast<__int128_t>( 0x08090A0B ) << 32 | 0x0C0D0E0F;
        __int128_t y = static_cast<__int128_t>( 0x0F0E0D0C ) << 96 | static_cast<__int128_t>( 0x0B0A0908 ) << 64 | static_cast<__int128_t>( 0x07060504 ) << 32 | 0x03020100;

        BOOST_TEST( boost::core::byteswap( x ) == y );
        BOOST_TEST( boost::core::byteswap( y ) == x );
    }

    {
        __uint128_t x = static_cast<__uint128_t>( 0x00112233u ) << 96 | static_cast<__uint128_t>( 0x44556677u ) << 64 | static_cast<__uint128_t>( 0x8899AABBu ) << 32 | 0xCCDDEEFFu;
        __uint128_t y = static_cast<__uint128_t>( 0xFFEEDDCCu ) << 96 | static_cast<__uint128_t>( 0xBBAA9988u ) << 64 | static_cast<__uint128_t>( 0x77665544u ) << 32 | 0x33221100u;

        BOOST_TEST( boost::core::byteswap( x ) == y );
        BOOST_TEST( boost::core::byteswap( y ) == x );
    }

#endif

    return boost::report_errors();
}
