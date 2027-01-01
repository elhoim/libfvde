/*
 * Library compression type test program
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../libfvde/libfvde_compression.h"
#include "../libfvde/libfvde_definitions.h"
#include "../libfvde/libfvde_deflate.h"

uint8_t fvde_test_compression_deflate_compressed_data1[ 24 ] = {
	0x78, 0x9c, 0x63, 0x60, 0x64, 0x62, 0x66, 0x61, 0x65, 0x63, 0xe7, 0xe0, 0xe4, 0xe2, 0xe6, 0xe1,
	0xe5, 0xe3, 0x07, 0x00, 0x02, 0xb8, 0x00, 0x79 };

uint8_t fvde_test_compression_uncompressed_data1[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests the libfvde_decompress_data function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_decompress_data(
     void )
{
	uint8_t uncompressed_data[ 16 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	uncompressed_data_size = 16;

	result = libfvde_decompress_data(
	          fvde_test_compression_deflate_compressed_data1,
	          24,
	          LIBFVDE_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 16 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          uncompressed_data,
	          fvde_test_compression_uncompressed_data1,
	          16 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	uncompressed_data_size = 16;

	result = libfvde_decompress_data(
	          NULL,
	          24,
	          LIBFVDE_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

/* TODO check if this test is correct
 */
	result = libfvde_decompress_data(
	          uncompressed_data,
	          16,
	          LIBFVDE_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvde_decompress_data(
	          fvde_test_compression_deflate_compressed_data1,
	          24,
	          -1,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvde_decompress_data(
	          fvde_test_compression_deflate_compressed_data1,
	          24,
	          LIBFVDE_COMPRESSION_METHOD_DEFLATE,
	          NULL,
	          &uncompressed_data_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvde_decompress_data(
	          fvde_test_compression_deflate_compressed_data1,
	          24,
	          LIBFVDE_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfvde_decompress_data function with data and buffers that cannot be decompressed
 * Returns 1 if successful or 0 if not
 */
int fvde_test_decompress_data_failures(
     void )
{
	uint8_t damaged_data[ 8 ] = {
		0x78, 0x9c, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };
	uint8_t uncompressed_data[ 16 ];

	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int result                    = 0;

#if ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_UNCOMPRESS ) ) || defined( ZLIB_DLL )

	/* Test a target buffer that is too small
	 */
	uncompressed_data_size = 8;

	result = libfvde_decompress_data(
	          fvde_test_compression_deflate_compressed_data1,
	          24,
	          LIBFVDE_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 16 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_UNCOMPRESS ) ) || defined( ZLIB_DLL ) */

	/* Test damaged compressed data
	 */
	uncompressed_data_size = 16;

	result = libfvde_decompress_data(
	          damaged_data,
	          8,
	          LIBFVDE_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

#if ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_UNCOMPRESS ) ) || defined( ZLIB_DLL )

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (size_t) 0 );

#endif /* ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_UNCOMPRESS ) ) || defined( ZLIB_DLL ) */

	libcerror_error_free(
	 &error );

#if defined( HAVE_FVDE_TEST_MEMORY )

	/* Test decompression with insufficient memory
	 */
	uncompressed_data_size                = 16;
	fvde_test_malloc_attempts_before_fail = 0;

	result = libfvde_decompress_data(
	          fvde_test_compression_deflate_compressed_data1,
	          24,
	          LIBFVDE_COMPRESSION_METHOD_DEFLATE,
	          uncompressed_data,
	          &uncompressed_data_size,
	          &error );

	if( fvde_test_malloc_attempts_before_fail != -1 )
	{
		fvde_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_FVDE_TEST_MEMORY )

/* Tests the libfvde_deflate_decompress_zlib function with failing memory functions
 * The test is part of this program since it requires the memory test functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_deflate_decompress_memory_failures(
     void )
{
	/* A dynamic Huffman, fixed Huffman and stored block
	 */
	uint8_t dynamic_block[ 14 ] = {
		0x05, 0xc0, 0x01, 0x05, 0x00, 0x00, 0x00, 0x00, 0xa0, 0xad, 0xfd, 0x3f, 0x51, 0x02 };
	uint8_t fixed_block[ 3 ]  = { 0x4b, 0x04, 0x00 };
	uint8_t stored_block[ 6 ] = { 0x01, 0x01, 0x00, 0xfe, 0xff, 0x61 };

	uint8_t uncompressed_data[ 16 ];

	const uint8_t *streams[ 3 ];

	size_t stream_sizes[ 3 ]      = { 14, 3, 6 };
	libcerror_error_t *error      = NULL;
	size_t uncompressed_data_size = 0;
	int has_failed                = 0;
	int memory_function           = 0;
	int result                    = 0;
	int stream_index              = 0;
	int test_number               = 0;

	streams[ 0 ] = dynamic_block;
	streams[ 1 ] = fixed_block;
	streams[ 2 ] = stored_block;

	for( stream_index = 0;
	     stream_index < 4;
	     stream_index++ )
	{
		for( memory_function = 0;
		     memory_function < FVDE_TEST_MEMORY_NUMBER_OF_FUNCTIONS;
		     memory_function++ )
		{
			for( test_number = 0;
			     test_number < 64;
			     test_number++ )
			{
				uncompressed_data_size = 16;

				fvde_test_memory_set_attempts_before_fail(
				 memory_function,
				 test_number );

				if( stream_index == 0 )
				{
					result = libfvde_deflate_decompress_zlib(
					          fvde_test_compression_deflate_compressed_data1,
					          24,
					          uncompressed_data,
					          &uncompressed_data_size,
					          &error );
				}
				else
				{
					result = libfvde_deflate_decompress(
					          streams[ stream_index - 1 ],
					          stream_sizes[ stream_index - 1 ],
					          uncompressed_data,
					          &uncompressed_data_size,
					          &error );
				}

				has_failed = fvde_test_memory_reset_attempts_before_fail(
				              memory_function );

				if( error != NULL )
				{
					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					libcerror_error_free(
					 &error );
				}
				else
				{
					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( has_failed == 0 )
				{
					break;
				}
			}
		}
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FVDE_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FVDE_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FVDE_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FVDE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FVDE_TEST_UNREFERENCED_PARAMETER( argc )
	FVDE_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

	FVDE_TEST_RUN(
	 "libfvde_decompress_data",
	 fvde_test_decompress_data );

	FVDE_TEST_RUN(
	 "libfvde_decompress_data_failures",
	 fvde_test_decompress_data_failures );

#if defined( HAVE_FVDE_TEST_MEMORY )

	FVDE_TEST_RUN(
	 "libfvde_deflate_decompress_memory_failures",
	 fvde_test_deflate_decompress_memory_failures );

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

