/*
 * Tools info_handle type test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_function_hooks.h"
#include "fvde_test_getopt.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../libfvde/libfvde_io_handle.h"
#include "../libfvde/libfvde_physical_volume.h"
#include "../libfvde/libfvde_physical_volume_descriptor.h"
#include "../libfvde/libfvde_volume.h"
#include "../libfvde/libfvde_volume_header.h"
#include "../fvdetools/info_handle.h"

uint8_t fvde_test_tools_info_handle_uuid[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

/* Tests the fvdetools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = fvdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "65536" ),
	          6,
	          &value_64bit,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 65536 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fvdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+128" ),
	          5,
	          &value_64bit,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 128 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fvdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-1" ),
	          3,
	          &value_64bit,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) -1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = fvdetools_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          6,
	          &value_64bit,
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

	result = fvdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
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

	result = fvdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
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

	result = fvdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345678901234567890123" ),
	          24,
	          &value_64bit,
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

	result = fvdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12x3" ),
	          5,
	          &value_64bit,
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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
	          1,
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	info_handle = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FVDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          1,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVDE_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			FVDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with memset failing
		 */
		fvde_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          1,
		          &error );

		if( fvde_test_memset_attempts_before_fail != -1 )
		{
			fvde_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVDE_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			FVDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_info_handle_free(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle setter and signal_abort functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_info_handle_setters(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases with NULL handle
	 */
	result = info_handle_signal_abort(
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

	result = info_handle_set_key(
	          NULL,
	          _SYSTEM_STRING( "000102030405060708090a0b0c0d0e0f" ),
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

	result = info_handle_set_password(
	          NULL,
	          _SYSTEM_STRING( "password" ),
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

	result = info_handle_set_recovery_password(
	          NULL,
	          _SYSTEM_STRING( "recovery" ),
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

	result = info_handle_set_encrypted_root_plist(
	          NULL,
	          _SYSTEM_STRING( "test.plist" ),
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

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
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

	/* Initialize handle
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_key
	 */
	result = info_handle_set_key(
	          info_handle,
	          _SYSTEM_STRING( "0001" ),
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

	result = info_handle_set_key(
	          info_handle,
	          _SYSTEM_STRING( "zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz" ),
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

	result = info_handle_set_key(
	          info_handle,
	          _SYSTEM_STRING( "000102030405060708090a0b0c0d0e0f" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_password
	 */
	result = info_handle_set_password(
	          info_handle,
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

	result = info_handle_set_password(
	          info_handle,
	          _SYSTEM_STRING( "password" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_recovery_password
	 */
	result = info_handle_set_recovery_password(
	          info_handle,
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

	result = info_handle_set_recovery_password(
	          info_handle,
	          _SYSTEM_STRING( "recovery" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_encrypted_root_plist
	 */
	result = info_handle_set_encrypted_root_plist(
	          info_handle,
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

	result = info_handle_set_encrypted_root_plist(
	          info_handle,
	          _SYSTEM_STRING( "test.plist" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_volume_offset
	 */
	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "invalid" ),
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

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "512" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open, info_handle_close and fprint error cases
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_info_handle_open_and_fprint_errors(
     void )
{
	system_character_t *filenames[ 1 ];

	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	filenames[ 0 ] = _SYSTEM_STRING( "fvde_test_info_handle_nonexistent" );

	/* Test error cases with NULL handle
	 */
	result = info_handle_open(
	          NULL,
	          filenames,
	          1,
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

	result = info_handle_close(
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

	result = info_handle_uuid_value_fprint(
	          NULL,
	          "UUID",
	          fvde_test_tools_info_handle_uuid,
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

	result = info_handle_physical_volume_fprint(
	          NULL,
	          0,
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

	result = info_handle_logical_volume_fprint(
	          NULL,
	          0,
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

	result = info_handle_volume_fprint(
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

	/* Initialize handle and redirect notify stream
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = file_stream_open(
	                 "fvde_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	/* Test open with invalid number_of_filenames
	 */
	result = info_handle_open(
	          info_handle,
	          filenames,
	          0,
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

	/* Test open with non-existent file
	 */
	result = info_handle_open(
	          info_handle,
	          filenames,
	          1,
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

	/* Test open with non-existent encrypted root plist
	 */
	result = info_handle_set_encrypted_root_plist(
	          info_handle,
	          _SYSTEM_STRING( "fvde_test_info_handle_nonexistent.plist" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_open(
	          info_handle,
	          filenames,
	          1,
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

	/* Test close without open
	 */
	result = info_handle_close(
	          info_handle,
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

	/* Test uuid_value_fprint regular and error cases
	 */
	result = info_handle_uuid_value_fprint(
	          info_handle,
	          "Identifier",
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

	result = info_handle_uuid_value_fprint(
	          info_handle,
	          "Identifier",
	          fvde_test_tools_info_handle_uuid,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test physical/logical/volume fprint with NULL volume objects
	 */
	result = info_handle_physical_volume_fprint(
	          info_handle,
	          0,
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

	result = info_handle_logical_volume_fprint(
	          info_handle,
	          0,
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

	result = info_handle_volume_fprint(
	          info_handle,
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle functions with a source volume
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_info_handle_with_source(
     system_character_t *source )
{
	system_character_t *filenames[ 2 ];

	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

#if defined( FVDE_TEST_RWLOCK_HOOKS ) || defined( HAVE_FVDE_TEST_MEMORY )
	int has_failed  = 0;
	int test_number = 0;
#endif

	filenames[ 0 ] = source;
	filenames[ 1 ] = _SYSTEM_STRING( "fvde_test_info_handle_nonexistent2" );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = file_stream_open(
	                 "fvde_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	result = info_handle_set_key(
	          info_handle,
	          _SYSTEM_STRING( "000102030405060708090a0b0c0d0e0f" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_password(
	          info_handle,
	          _SYSTEM_STRING( "testpass" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_recovery_password(
	          info_handle,
	          _SYSTEM_STRING( "AAAA-BBBB-CCCC-DDDD-EEEE-FFFF" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening with 2 filenames
	 */
	result = info_handle_open(
	          info_handle,
	          filenames,
	          2,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_close(
	          info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening single source volume
	 */
	result = info_handle_open(
	          info_handle,
	          &source,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test double open fails
	 */
	result = info_handle_open(
	          info_handle,
	          &source,
	          1,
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

	/* Test signal_abort while volume is open
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test volume_fprint
	 */
	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( FVDE_TEST_RWLOCK_HOOKS )

	/* Test volume_fprint with failing read/write locks
	 */
	has_failed = 1;

	for( test_number = 0;
	     has_failed != 0;
	     test_number++ )
	{
		fvde_test_rwlock_set_attempts_before_fail(
		 0,
		 test_number );

		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		has_failed = fvde_test_rwlock_reset_attempts_before_fail(
		              0 );

		if( has_failed != 0 )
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
	}
#endif /* defined( FVDE_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_FVDE_TEST_MEMORY )

	/* Test volume_fprint with failing malloc
	 */
	has_failed = 1;

	for( test_number = 0;
	     has_failed != 0;
	     test_number++ )
	{
		fvde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		has_failed = (int) ( fvde_test_malloc_attempts_before_fail == -1 );

		fvde_test_malloc_attempts_before_fail = -1;

		if( has_failed != 0 )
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
	}
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	/* Test free closing an open info handle
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests the info_handle functions with internal values of the volume objects
 * that are missing or not common
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_info_handle_internal_values(
     void )
{
	system_character_t *filenames[ 1 ] = { _SYSTEM_STRING( "fvde_test_info_handle_nonexistent" ) };
	char buffer[ 2048 ];

	FILE *notify_stream                                              = NULL;
	info_handle_t *info_handle                                       = NULL;
	libcerror_error_t *error                                         = NULL;
	libfvde_internal_volume_t *internal_volume                       = NULL;
	libfvde_io_handle_t *io_handle                                   = NULL;
	libfvde_physical_volume_descriptor_t *physical_volume_descriptor = NULL;
	libfvde_physical_volume_t *physical_volume                       = NULL;
	libfvde_volume_header_t *volume_header                           = NULL;
	size_t read_count                                                = 0;
	int result                                                       = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_initialize(
	          &( info_handle->volume ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfvde_internal_volume_t *) info_handle->volume;

	/* Test signal abort with a volume without an IO handle
	 */
	io_handle                  = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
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

	internal_volume->io_handle = io_handle;
	io_handle                  = NULL;

	/* Test open when the volume is already set
	 */
	result = info_handle_open(
	          info_handle,
	          filenames,
	          1,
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

	result = libfvde_volume_free(
	          &( info_handle->volume ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test printing volumes of a physical volume without an encryption method
	 */
	notify_stream = file_stream_open(
	                 "fvde_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	result = libfvde_volume_header_initialize(
	          &volume_header,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	volume_header->physical_volume_size = 1000;

	result = libfvde_physical_volume_descriptor_initialize(
	          &physical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_physical_volume_initialize(
	          &physical_volume,
	          volume_header,
	          physical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_physical_volume_fprint(
	          info_handle,
	          0,
	          physical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = stdout;

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	notify_stream = file_stream_open(
	                 "fvde_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_READ );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	read_count = file_stream_read(
	              notify_stream,
	              buffer,
	              2047 );

	buffer[ read_count ] = 0;

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 narrow_string_search_string(
	  buffer,
	  "(1000 bytes)",
	  read_count ) );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 narrow_string_search_string(
	  buffer,
	  "Unknown\n",
	  read_count ) );

	/* Clean up
	 */
	result = libfvde_physical_volume_free(
	          &physical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_physical_volume_descriptor_free(
	          &physical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_header_free(
	          &volume_header,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( physical_volume != NULL )
	{
		libfvde_physical_volume_free(
		 &physical_volume,
		 NULL );
	}
	if( physical_volume_descriptor != NULL )
	{
		libfvde_physical_volume_descriptor_free(
		 &physical_volume_descriptor,
		 NULL );
	}
	if( volume_header != NULL )
	{
		libfvde_volume_header_free(
		 &volume_header,
		 NULL );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfvde_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) && defined( HAVE_FVDE_TEST_MEMORY )

/* Tests the info_handle functions with a failing memory_set
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_info_handle_memory_set_failures(
     void )
{
	libcerror_error_t *error     = NULL;
	info_handle_t *info_handle   = NULL;
	int result                   = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fvde_test_memset_attempts_before_fail = 0;

	result = info_handle_set_key(
	          info_handle,
	          _SYSTEM_STRING( "000102030405060708090a0b0c0d0e0f" ),
	          &error );

	if( fvde_test_memset_attempts_before_fail != -1 )
	{
		fvde_test_memset_attempts_before_fail = -1;
	}
	else
	{
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

	}
	libcerror_error_free(
	 &error );

	/* Test free with a failing memory_set
	 */
	fvde_test_memset_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
	          &error );

	if( fvde_test_memset_attempts_before_fail != -1 )
	{
		fvde_test_memset_attempts_before_fail = -1;
	}
	else
	{
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

	}
	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) && defined( HAVE_FVDE_TEST_MEMORY ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = fvde_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "e:k:o:p:r:u" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'e':
			case (system_integer_t) 'k':
			case (system_integer_t) 'o':
			case (system_integer_t) 'p':
			case (system_integer_t) 'r':
			case (system_integer_t) 'u':
				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	FVDE_TEST_RUN(
	 "fvdetools_system_string_copy_from_64_bit_in_decimal",
	 fvde_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal );

	FVDE_TEST_RUN(
	 "info_handle_initialize",
	 fvde_test_tools_info_handle_initialize );

	FVDE_TEST_RUN(
	 "info_handle_free",
	 fvde_test_tools_info_handle_free );

	FVDE_TEST_RUN(
	 "info_handle_setters",
	 fvde_test_tools_info_handle_setters );

	FVDE_TEST_RUN(
	 "info_handle_open_and_fprint_errors",
	 fvde_test_tools_info_handle_open_and_fprint_errors );

	if( source != NULL )
	{
		FVDE_TEST_RUN_WITH_ARGS(
		 "info_handle_with_source",
		 fvde_test_tools_info_handle_with_source,
		 source );
	}
#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

	FVDE_TEST_RUN(
	 "info_handle_internal_values",
	 fvde_test_tools_info_handle_internal_values );

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) && defined( HAVE_FVDE_TEST_MEMORY )

	FVDE_TEST_RUN(
	 "info_handle_memory_set_failures",
	 fvde_test_tools_info_handle_memory_set_failures );

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) && defined( HAVE_FVDE_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
