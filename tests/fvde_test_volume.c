/*
 * Library volume type test program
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

#if !defined( LIBFVDE_DEPRECATED )
#define LIBFVDE_DEPRECATED
#endif

#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#include "fvde_test_file_io_handle.h"
#include "fvde_test_function_hooks.h"
#include "fvde_test_functions.h"
#include "fvde_test_getopt.h"
#include "fvde_test_libbfio.h"
#include "fvde_test_libcaes.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_synthetic_volume.h"
#include "fvde_test_unused.h"

#include "../libfvde/libfvde_checksum.h"
#include "../libfvde/libfvde_volume.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fvde_test_volume generate verbose output
#define FVDE_TEST_VOLUME_VERBOSE
 */

#define FVDE_TEST_VOLUME_READ_BUFFER_SIZE	4096

#if !defined( LIBFVDE_HAVE_BFIO )

LIBFVDE_EXTERN \
int libfvde_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBFVDE_EXTERN \
int libfvde_volume_open_file_io_handle(
     libfvde_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfvde_error_t **error );

LIBFVDE_EXTERN \
int libfvde_volume_open_physical_volume_files_file_io_pool(
     libfvde_volume_t *volume,
     libbfio_pool_t *file_io_pool,
     libfvde_error_t **error );

LIBFVDE_EXTERN \
int libfvde_volume_read_encrypted_root_plist_file_io_handle(
     libfvde_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     libfvde_error_t **error );

#endif /* !defined( LIBFVDE_HAVE_BFIO ) */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int fvde_test_volume_open_source(
     libfvde_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     const system_character_t *password,
     libcerror_error_t **error )
{
	static char *function = "fvde_test_volume_open_source";
	size_t string_length  = 0;
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libfvde_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libfvde_volume_set_utf16_password(
		          *volume,
		          (uint16_t *) password,
		          string_length,
		          error );
#else
		result = libfvde_volume_set_utf8_password(
		          *volume,
		          (uint8_t *) password,
		          string_length,
		          error );
#endif
		if( result != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
			 "%s: unable to set password.",
			 function );

			goto on_error;
		}
	}
	result = libfvde_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libfvde_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int fvde_test_volume_close_source(
     libfvde_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "fvde_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libfvde_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libfvde_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libfvde_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfvde_volume_t *volume        = NULL;
	int result                      = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_initialize(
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

	volume = (libfvde_volume_t *) 0x12345678UL;

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	volume = NULL;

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
		/* Test libfvde_volume_initialize with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = libfvde_volume_initialize(
		          &volume,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfvde_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
		/* Test libfvde_volume_initialize with memset failing
		 */
		fvde_test_memset_attempts_before_fail = test_number;

		result = libfvde_volume_initialize(
		          &volume,
		          &error );

		if( fvde_test_memset_attempts_before_fail != -1 )
		{
			fvde_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfvde_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_volume_free function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfvde_volume_free(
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

/* Tests the libfvde_volume_open function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open(
     const system_character_t *source,
     const system_character_t *password )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libfvde_volume_t *volume = NULL;
	size_t string_length     = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = fvde_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libfvde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libfvde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FVDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	/* Test open
	 */
	result = libfvde_volume_open(
	          volume,
	          narrow_source,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_open(
	          NULL,
	          narrow_source,
	          LIBFVDE_OPEN_READ,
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

	result = libfvde_volume_open(
	          volume,
	          NULL,
	          LIBFVDE_OPEN_READ,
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

	result = libfvde_volume_open(
	          volume,
	          narrow_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libfvde_volume_open(
	          volume,
	          narrow_source,
	          LIBFVDE_OPEN_READ,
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

	/* Clean up
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfvde_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_wide(
     const system_character_t *source,
     const system_character_t *password )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libfvde_volume_t *volume = NULL;
	size_t string_length     = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = fvde_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libfvde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libfvde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FVDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	/* Test open
	 */
	result = libfvde_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBFVDE_OPEN_READ,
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

	result = libfvde_volume_open_wide(
	          volume,
	          NULL,
	          LIBFVDE_OPEN_READ,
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

	result = libfvde_volume_open_wide(
	          volume,
	          wide_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libfvde_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFVDE_OPEN_READ,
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

	/* Clean up
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfvde_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_file_io_handle(
     const system_character_t *source,
     const system_character_t *password )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfvde_volume_t *volume         = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "source",
	 source );

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libfvde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libfvde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FVDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	/* Test open
	 */
	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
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

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFVDE_OPEN_READ,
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

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          -1,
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

	/* Test open when already opened
	 */
	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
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

	/* Clean up
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_volume_close function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfvde_volume_close(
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

/* Tests the libfvde_volume_open and libfvde_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_close(
     const system_character_t *source,
     const system_character_t *password )
{
	libcerror_error_t *error = NULL;
	libfvde_volume_t *volume = NULL;
	size_t string_length     = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libfvde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libfvde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FVDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfvde_volume_open_wide(
	          volume,
	          source,
	          LIBFVDE_OPEN_READ,
	          &error );
#else
	result = libfvde_volume_open(
	          volume,
	          source,
	          LIBFVDE_OPEN_READ,
	          &error );
#endif

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_close(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfvde_volume_open_wide(
	          volume,
	          source,
	          LIBFVDE_OPEN_READ,
	          &error );
#else
	result = libfvde_volume_open(
	          volume,
	          source,
	          LIBFVDE_OPEN_READ,
	          &error );
#endif

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_close(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_signal_abort(
     libfvde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfvde_volume_signal_abort(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_signal_abort(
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

/* Tests the libfvde_volume_is_locked function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_is_locked(
     libfvde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfvde_volume_is_locked(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_is_locked(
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

/* Tests the libfvde_volume_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_read_buffer(
     libfvde_volume_t *volume )
{
	uint8_t buffer[ FVDE_TEST_VOLUME_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libfvde_volume_get_logical_volume_size(
	          volume,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libfvde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = FVDE_TEST_VOLUME_READ_BUFFER_SIZE;

	if( size < FVDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libfvde_volume_read_buffer(
	              volume,
	              buffer,
	              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Set offset to size - 8
		 */
		offset = libfvde_volume_seek_offset(
		          volume,
		          -8,
		          SEEK_END,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) size - 8 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on size boundary
		 */
		read_count = libfvde_volume_read_buffer(
		              volume,
		              buffer,
		              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libfvde_volume_read_buffer(
		              volume,
		              buffer,
		              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libfvde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_size = size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		FVDE_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % FVDE_TEST_VOLUME_READ_BUFFER_SIZE;

#if defined( FVDE_TEST_VOLUME_VERBOSE )
		fprintf(
		 stdout,
		 "libfvde_volume_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libfvde_volume_read_buffer(
		              volume,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libfvde_volume_get_offset(
		          volume,
		          &offset,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_size -= read_count;

		if( remaining_size == 0 )
		{
			offset = libfvde_volume_seek_offset(
			          volume,
			          0,
			          SEEK_SET,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			FVDE_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_size = size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libfvde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libfvde_volume_read_buffer(
	              NULL,
	              buffer,
	              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfvde_volume_read_buffer(
	              volume,
	              NULL,
	              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfvde_volume_read_buffer(
	              volume,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FVDE_TEST_RWLOCK )

	/* Test libfvde_volume_read_buffer with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	fvde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libfvde_volume_read_buffer(
	              volume,
	              buffer,
	              FVDE_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( fvde_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fvde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfvde_volume_read_buffer with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	fvde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libfvde_volume_read_buffer(
	              volume,
	              buffer,
	              FVDE_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( fvde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FVDE_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfvde_volume_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_read_buffer_at_offset(
     libfvde_volume_t *volume )
{
	uint8_t buffer[ FVDE_TEST_VOLUME_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libfvde_volume_get_logical_volume_size(
	          volume,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = FVDE_TEST_VOLUME_READ_BUFFER_SIZE;

	if( size < FVDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libfvde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Read buffer on size boundary
		 */
		read_count = libfvde_volume_read_buffer_at_offset(
		              volume,
		              buffer,
		              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              size - 8,
		              &error );

		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libfvde_volume_read_buffer_at_offset(
		              volume,
		              buffer,
		              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              size + 8,
		              &error );

		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		FVDE_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		if( size > 0 )
		{
			read_offset = (off64_t) random_number % size;
		}
		read_size = (size_t) random_number % FVDE_TEST_VOLUME_READ_BUFFER_SIZE;

#if defined( FVDE_TEST_VOLUME_VERBOSE )
		fprintf(
		 stdout,
		 "libfvde_volume_read_buffer_at_offset: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libfvde_volume_read_buffer_at_offset(
		              volume,
		              buffer,
		              read_size,
		              read_offset,
		              &error );

		remaining_size = size - read_offset;

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libfvde_volume_get_offset(
		          volume,
		          &offset,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libfvde_volume_read_buffer_at_offset(
	              NULL,
	              buffer,
	              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfvde_volume_read_buffer_at_offset(
	              volume,
	              NULL,
	              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfvde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfvde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              -1,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FVDE_TEST_RWLOCK )

	/* Test libfvde_volume_read_buffer_at_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	fvde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libfvde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( fvde_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fvde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfvde_volume_read_buffer_at_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	fvde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libfvde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              FVDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( fvde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FVDE_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfvde_volume_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_seek_offset(
     libfvde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libfvde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_END,
	          &error );

	FVDE_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libfvde_volume_seek_offset(
	          volume,
	          1024,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libfvde_volume_seek_offset(
	          volume,
	          -512,
	          SEEK_CUR,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libfvde_volume_seek_offset(
	          volume,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libfvde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libfvde_volume_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfvde_volume_seek_offset(
	          volume,
	          -1,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libfvde_volume_seek_offset(
	          volume,
	          -1,
	          SEEK_CUR,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libfvde_volume_seek_offset(
	          volume,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FVDE_TEST_RWLOCK )

	/* Test libfvde_volume_seek_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	fvde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	offset = libfvde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	if( fvde_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		fvde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		FVDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfvde_volume_seek_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	fvde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	offset = libfvde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	if( fvde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		FVDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FVDE_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfvde_volume_get_offset function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_get_offset(
     libfvde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfvde_volume_get_offset(
	          volume,
	          &offset,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_get_offset(
	          NULL,
	          &offset,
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

	result = libfvde_volume_get_offset(
	          volume,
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

/* Tests the libfvde_volume_get_logical_volume_size function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_get_logical_volume_size(
     libfvde_volume_t *volume )
{
	libcerror_error_t *error     = NULL;
	size64_t logical_volume_size = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libfvde_volume_get_logical_volume_size(
	          volume,
	          &logical_volume_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_get_logical_volume_size(
	          NULL,
	          &logical_volume_size,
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

	result = libfvde_volume_get_logical_volume_size(
	          volume,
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

/* Tests the libfvde_volume_get_logical_volume_encryption_method function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_get_logical_volume_encryption_method(
     libfvde_volume_t *volume )
{
	libcerror_error_t *error                  = NULL;
	uint32_t logical_volume_encryption_method = 0;
	int result                                = 0;

	/* Test regular cases
	 */
	result = libfvde_volume_get_logical_volume_encryption_method(
	          volume,
	          &logical_volume_encryption_method,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_get_logical_volume_encryption_method(
	          NULL,
	          &logical_volume_encryption_method,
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

	result = libfvde_volume_get_logical_volume_encryption_method(
	          volume,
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

/* Tests the libfvde_volume_get_physical_volume_size function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_get_physical_volume_size(
     libfvde_volume_t *volume )
{
	libcerror_error_t *error      = NULL;
	size64_t physical_volume_size = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libfvde_volume_get_physical_volume_size(
	          volume,
	          &physical_volume_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_get_physical_volume_size(
	          NULL,
	          &physical_volume_size,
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

	result = libfvde_volume_get_physical_volume_size(
	          volume,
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

/* Tests the libfvde_volume_get_physical_volume_encryption_method function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_get_physical_volume_encryption_method(
     libfvde_volume_t *volume )
{
	libcerror_error_t *error                   = NULL;
	uint32_t physical_volume_encryption_method = 0;
	int result                                 = 0;

	/* Test regular cases
	 */
	result = libfvde_volume_get_physical_volume_encryption_method(
	          volume,
	          &physical_volume_encryption_method,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_get_physical_volume_encryption_method(
	          NULL,
	          &physical_volume_encryption_method,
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

	result = libfvde_volume_get_physical_volume_encryption_method(
	          volume,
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

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests libfvde_volume open, read, seek, getters, volume group, and close
 * using a synthetic in-memory CoreStorage image
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_synthetic_operations(
     void )
{
	uint8_t read_buffer[ 16 ];
	uint8_t uuid_data[ 16 ];

	libbfio_handle_t *file_io_handle           = NULL;
	libbfio_handle_t *pv_file_io_handle        = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libcerror_error_t *error                   = NULL;
	libfvde_logical_volume_t *logical_volume   = NULL;
	libfvde_physical_volume_t *physical_volume = NULL;
	libfvde_volume_group_t *volume_group       = NULL;
	libfvde_volume_t *volume                   = NULL;
	uint8_t *image_data                        = NULL;
	size64_t size                              = 0;
	ssize_t read_count                         = 0;
	off64_t offset                             = 0;
	uint32_t encryption_method                 = 0;
	int entry_index                            = 0;
	int number_of_volumes                      = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_create_image(
	          &image_data,
	          1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Open via libbfio_memory_range and libfvde_volume_open_file_io_handle
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          image_data,
	          65536,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test volume getters, I/O, and volume group API
	 */
	result = libfvde_volume_is_locked(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfvde_volume_get_logical_volume_size(
	          volume,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 4096 );

	result = libfvde_volume_get_logical_volume_encryption_method(
	          volume,
	          &encryption_method,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_get_logical_volume_identifier(
	          volume,
	          uuid_data,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_get_logical_volume_group_identifier(
	          volume,
	          uuid_data,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_get_physical_volume_size(
	          volume,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 65536 );

	result = libfvde_volume_get_physical_volume_encryption_method(
	          volume,
	          &encryption_method,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_get_physical_volume_identifier(
	          volume,
	          uuid_data,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test seek, get_offset, read_buffer, read_buffer_at_offset
	 */
	read_count = libfvde_volume_read_buffer_at_offset(
	              volume,
	              read_buffer,
	              16,
	              1024,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 'H' );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1 ]",
	 read_buffer[ 1 ],
	 (uint8_t) '+' );

	offset = libfvde_volume_seek_offset(
	          volume,
	          1024,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	result = libfvde_volume_get_offset(
	          volume,
	          &offset,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	read_count = libfvde_volume_read_buffer(
	              volume,
	              read_buffer,
	              16,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	/* Test libfvde_volume_open_physical_volume_files_file_io_pool and volume group
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &pv_file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          pv_file_io_handle,
	          image_data,
	          65536,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          pv_file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	pv_file_io_handle = NULL;

	result = libfvde_volume_open_physical_volume_files_file_io_pool(
	          volume,
	          file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfvde_volume_get_volume_group
	 */
	result = libfvde_volume_get_volume_group(
	          volume,
	          &volume_group,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_group",
	 volume_group );

	result = libfvde_volume_group_get_number_of_logical_volumes(
	          volume_group,
	          &number_of_volumes,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "number_of_volumes",
	 number_of_volumes,
	 1 );

	result = libfvde_volume_group_get_logical_volume_by_index(
	          volume_group,
	          0,
	          &logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_free(
	          &logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_group_get_physical_volume_by_index(
	          volume_group,
	          0,
	          &physical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_physical_volume_free(
	          &physical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_group_free(
	          &volume_group,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = libfvde_volume_signal_abort(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on identifier and volume_group getters
	 */
	result = libfvde_volume_get_logical_volume_identifier(
	          NULL,
	          uuid_data,
	          16,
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

	result = libfvde_volume_get_logical_volume_group_identifier(
	          NULL,
	          uuid_data,
	          16,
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

	result = libfvde_volume_get_physical_volume_identifier(
	          NULL,
	          uuid_data,
	          16,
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

	result = libfvde_volume_get_volume_group(
	          NULL,
	          &volume_group,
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

	/* Close and clean up
	 */
	result = libfvde_volume_close(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	image_data = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( physical_volume != NULL )
	{
		libfvde_physical_volume_free(
		 &physical_volume,
		 NULL );
	}
	if( logical_volume != NULL )
	{
		libfvde_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( volume_group != NULL )
	{
		libfvde_volume_group_free(
		 &volume_group,
		 NULL );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( pv_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &pv_file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Updates the checksum of the volume header in the image data
 * Returns 1 if successful or -1 on error
 */
int fvde_test_volume_update_header_checksum(
     uint8_t *image_data,
     libcerror_error_t **error )
{
	uint32_t checksum = 0;

	if( libfvde_checksum_calculate_weak_crc32(
	     &checksum,
	     &( image_data[ 8 ] ),
	     512 - 8,
	     0xffffffffUL,
	     error ) != 1 )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 image_data,
	 checksum );

	return( 1 );
}

/* Creates the image of the second physical volume from that of the first
 * Returns 1 if successful or -1 on error
 */
int fvde_test_volume_create_second_physical_volume_image(
     uint8_t **second_image_data,
     const uint8_t *image_data )
{
	*second_image_data = (uint8_t *) memory_allocate(
	                                  65536 );

	if( *second_image_data == NULL )
	{
		return( -1 );
	}
	if( ( memory_copy(
	       *second_image_data,
	       image_data,
	       65536 ) == NULL )
	 || ( fvde_test_synthetic_volume_set_second_physical_volume(
	       *second_image_data ) != 1 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the libfvde_volume functions with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_file_io_handle_failures(
     void )
{
	fvde_test_file_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle = NULL;
	libbfio_handle_t *pool_io_handle = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	libcerror_error_t *error         = NULL;
	libfvde_volume_t *volume         = NULL;
	uint8_t *image_data              = NULL;
	uint8_t *second_image_data       = NULL;
	void *memset_result              = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_create_image(
	          &image_data,
	          1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 &io_handle,
	                 0,
	                 sizeof( fvde_test_file_io_handle_t ) );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	io_handle.data      = image_data;
	io_handle.data_size = 65536;

	result = fvde_test_file_io_handle_initialize(
	          &file_io_handle,
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open with a file IO handle of which is open fails
	 */
	io_handle.fail_is_open = 1;

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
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

	io_handle.fail_is_open = 0;

	/* Test open with a file IO handle of which open fails
	 */
	io_handle.fail_open = 1;

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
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

	io_handle.fail_open = 0;

	/* Test open with unsupported access flags and missing file IO handle
	 */
	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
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

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_ACCESS_FLAG_READ | LIBFVDE_ACCESS_FLAG_WRITE,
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

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFVDE_OPEN_READ,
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

	/* Test close of a file IO handle opened by the library of which close fails
	 */
	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle.fail_close = 1;

	result = libfvde_volume_close(
	          volume,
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

	io_handle.fail_close = 0;

	/* Test open physical volume files with a pool of which the handle fails
	 * The volume group has 2 physical volumes so that the pool is needed to read it
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	image_data = NULL;

	result = fvde_test_synthetic_volume_create_image(
	          &image_data,
	          2 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fvde_test_volume_create_second_physical_volume_image(
	          &second_image_data,
	          image_data );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle.data = image_data;

	result = fvde_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          65536,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          2,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle.is_open = 0;

	result = fvde_test_file_io_handle_initialize(
	          &pool_io_handle,
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          pool_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	pool_io_handle = NULL;

	result = fvde_test_open_file_io_handle(
	          &pool_io_handle,
	          second_image_data,
	          65536,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          1,
	          pool_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	pool_io_handle = NULL;

	io_handle.fail_is_open = 1;

	result = libfvde_volume_open_physical_volume_files_file_io_pool(
	          volume,
	          file_io_pool,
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

	io_handle.fail_is_open = 0;
	io_handle.is_open      = 0;
	io_handle.fail_open    = 1;

	result = libfvde_volume_open_physical_volume_files_file_io_pool(
	          volume,
	          file_io_pool,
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

	io_handle.fail_open = 0;

	result = libfvde_volume_open_physical_volume_files_file_io_pool(
	          volume,
	          file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open physical volume files when already set
	 */
	result = libfvde_volume_open_physical_volume_files_file_io_pool(
	          volume,
	          file_io_pool,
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

	/* Clean up
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 second_image_data );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( pool_io_handle != NULL )
	{
		libbfio_handle_free(
		 &pool_io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( second_image_data != NULL )
	{
		memory_free(
		 second_image_data );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Tests opening physical volume files that do not match the metadata
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_mismatching_physical_volume_files(
     void )
{
	/* Offsets of the physical volume and volume group identifiers in the volume header
	 * and of a value that invalidates the checksum
	 */
	size_t test_offsets[ 3 ] = { 304, 320, 16 };

	libbfio_handle_t *file_io_handle     = NULL;
	libbfio_handle_t *pv_io_handle       = NULL;
	libbfio_pool_t *file_io_pool         = NULL;
	libcerror_error_t *error             = NULL;
	libfvde_volume_group_t *volume_group = NULL;
	libfvde_volume_t *volume             = NULL;
	uint8_t *image_data                  = NULL;
	uint8_t *second_image_data           = NULL;
	int number_of_handles                = 0;
	int number_of_physical_volumes       = 0;
	int result                           = 0;
	int test_number                      = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_create_image(
	          &image_data,
	          2 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fvde_test_volume_create_second_physical_volume_image(
	          &second_image_data,
	          image_data );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fvde_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          65536,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a different physical volume identifier, a different volume group identifier,
	 * a damaged volume header, a number of physical volumes that does not match
	 * and finally matching physical volume files
	 */
	for( test_number = 0;
	     test_number < 5;
	     test_number++ )
	{
		number_of_handles = 2;

		if( test_number < 3 )
		{
			second_image_data[ test_offsets[ test_number ] ] ^= 0xff;

			/* The checksum is not updated in the damaged volume header test
			 */
			if( test_number < 2 )
			{
				result = fvde_test_volume_update_header_checksum(
				          second_image_data,
				          &error );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
		else if( test_number == 3 )
		{
			number_of_handles = 1;
		}
		result = libbfio_pool_initialize(
		          &file_io_pool,
		          number_of_handles,
		          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fvde_test_open_file_io_handle(
		          &pv_io_handle,
		          image_data,
		          65536,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_pool_set_handle(
		          file_io_pool,
		          0,
		          pv_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		pv_io_handle = NULL;

		if( number_of_handles == 2 )
		{
			result = fvde_test_open_file_io_handle(
			          &pv_io_handle,
			          second_image_data,
			          65536,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libbfio_pool_set_handle(
			          file_io_pool,
			          1,
			          pv_io_handle,
			          LIBBFIO_OPEN_READ,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			pv_io_handle = NULL;
		}
		result = libfvde_volume_open_physical_volume_files_file_io_pool(
		          volume,
		          file_io_pool,
		          &error );

		if( test_number < 4 )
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

			result = libbfio_pool_free(
			          &file_io_pool,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		if( test_number < 3 )
		{
			second_image_data[ test_offsets[ test_number ] ] ^= 0xff;

			result = fvde_test_volume_update_header_checksum(
			          second_image_data,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	result = libfvde_volume_get_volume_group(
	          volume,
	          &volume_group,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_group_get_number_of_physical_volumes(
	          volume_group,
	          &number_of_physical_volumes,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "number_of_physical_volumes",
	 number_of_physical_volumes,
	 2 );

	result = libfvde_volume_group_free(
	          &volume_group,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 second_image_data );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_group != NULL )
	{
		libfvde_volume_group_free(
		 &volume_group,
		 NULL );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( pv_io_handle != NULL )
	{
		libbfio_handle_free(
		 &pv_io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( second_image_data != NULL )
	{
		memory_free(
		 second_image_data );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Tests the libfvde_volume functions that open a file by name
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_by_name(
     void )
{
	char *filenames[ 2 ]         = { "fvde_test_volume.raw", NULL };
	char *missing_filenames[ 1 ] = { "fvde_test_volume_missing.raw" };

	libcerror_error_t *error = NULL;
	libfvde_volume_t *volume = NULL;
	size64_t size            = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_write_file(
	          filenames[ 0 ],
	          1,
	          0,
	          0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test physical volume files before the volume is open
	 */
	result = libfvde_volume_open_physical_volume_files(
	          volume,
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

	result = libfvde_volume_open(
	          volume,
	          filenames[ 0 ],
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

	result = libfvde_volume_open(
	          volume,
	          "",
	          LIBFVDE_OPEN_READ,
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

	result = libfvde_volume_open(
	          volume,
	          filenames[ 0 ],
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_get_logical_volume_size(
	          volume,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 4096 );

	/* Test error cases
	 */
	result = libfvde_volume_open_physical_volume_files(
	          volume,
	          filenames,
	          2,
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

	result = libfvde_volume_open_physical_volume_files(
	          volume,
	          missing_filenames,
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

	result = libfvde_volume_open_physical_volume_files(
	          volume,
	          &( filenames[ 1 ] ),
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

	result = libfvde_volume_open_physical_volume_files(
	          volume,
	          filenames,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_open_physical_volume_files(
	          volume,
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

	result = libfvde_volume_close(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) remove(
	        filenames[ 0 ] );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	(void) remove(
	        filenames[ 0 ] );

	return( 0 );
}

/* Tests opening a volume with an EncryptedRoot.plist that is too small to decrypt
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_damaged_encrypted_root_plist(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libbfio_handle_t *plist_file_io_handle = NULL;
	libcerror_error_t *error               = NULL;
	libfvde_volume_t *volume               = NULL;
	uint8_t *image_data                    = NULL;
	size64_t size                          = 0;
	int number_of_physical_volumes         = 0;
	int result                             = 0;

	/* Test a volume group with 0 physical volumes and one with 1
	 */
	for( number_of_physical_volumes = 0;
	     number_of_physical_volumes < 2;
	     number_of_physical_volumes++ )
	{
		result = fvde_test_synthetic_volume_create_image(
		          &image_data,
		          number_of_physical_volumes );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fvde_test_open_file_io_handle(
		          &file_io_handle,
		          image_data,
		          65536,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fvde_test_open_file_io_handle(
		          &plist_file_io_handle,
		          (uint8_t *) "short",
		          5,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfvde_volume_initialize(
		          &volume,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( number_of_physical_volumes == 1 )
		{
			result = libfvde_volume_read_encrypted_root_plist_file_io_handle(
			          volume,
			          plist_file_io_handle,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		result = libfvde_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFVDE_OPEN_READ,
		          &error );

		if( number_of_physical_volumes == 0 )
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );
		}
		else
		{
			/* The failure to decrypt the plist does not fail the open,
			 * but the logical volume is not available
			 */
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libfvde_volume_get_logical_volume_size(
			          volume,
			          &size,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );
		}
		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libfvde_volume_free(
		          &volume,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_handle_free(
		          &plist_file_io_handle,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_free(
		 image_data );

		image_data = NULL;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( plist_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &plist_file_io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Tests the libfvde_volume functions with missing or unexpected internal values
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_internal_values(
     void )
{
	uint8_t data[ 16 ];

	libbfio_handle_t *file_io_handle           = NULL;
	libcerror_error_t *error                   = NULL;
	libfvde_internal_volume_t *internal_volume = NULL;
	libfvde_io_handle_t *io_handle             = NULL;
	libfvde_volume_group_t *volume_group       = NULL;
	libfvde_volume_header_t *volume_header     = NULL;
	libfvde_volume_t *volume                   = NULL;
	uint32_t encryption_method                 = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fvde_test_open_file_io_handle(
	          &file_io_handle,
	          (uint8_t *) "<plist></plist>",
	          15,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfvde_internal_volume_t *) volume;

	/* Test close of a volume that is not open
	 */
	result = libfvde_volume_close(
	          volume,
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

	/* Test without a volume header
	 */
	result = libfvde_volume_get_encryption_method(
	          volume,
	          &encryption_method,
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

	result = libfvde_volume_get_volume_group(
	          volume,
	          &volume_group,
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

	result = libfvde_volume_get_logical_volume_group_identifier(
	          volume,
	          data,
	          16,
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

	result = libfvde_volume_get_physical_volume_identifier(
	          volume,
	          data,
	          16,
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

	/* Test without an IO handle
	 */
	io_handle                  = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = libfvde_volume_signal_abort(
	          volume,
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

	result = libfvde_volume_read_encrypted_root_plist_file_io_handle(
	          volume,
	          file_io_handle,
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

	result = libfvde_volume_get_logical_volume_encryption_method(
	          volume,
	          &encryption_method,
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

	result = libfvde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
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

	result = libfvde_internal_volume_open_read_physical_volume_files(
	          internal_volume,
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

	internal_volume->io_handle = io_handle;
	io_handle                  = NULL;

	/* Test open read with values that are already set
	 */
	internal_volume->volume_header = (libfvde_volume_header_t *) 0x12345678UL;

	result = libfvde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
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

	internal_volume->volume_header = NULL;
	internal_volume->metadata      = (libfvde_metadata_t *) 0x12345678UL;

	result = libfvde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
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

	internal_volume->metadata = NULL;

	/* Test the volume header identifier getters with an unsupported size
	 */
	result = libfvde_volume_header_initialize(
	          &volume_header,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume->volume_header = volume_header;

	result = libfvde_volume_get_logical_volume_group_identifier(
	          volume,
	          data,
	          8,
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

	result = libfvde_volume_get_physical_volume_identifier(
	          volume,
	          data,
	          8,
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

	/* Clean up
	 */
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume->volume_header = NULL;

	result = libfvde_volume_header_free(
	          &volume_header,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_free(
	          &volume,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( volume_header != NULL )
	{
		libfvde_volume_header_free(
		 &volume_header,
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

#if defined( HAVE_FVDE_TEST_MEMORY )

/* Tests the libfvde_volume key, password and free functions with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_set_keys_memory_failures(
     void )
{
	uint16_t utf16_password[ 5 ] = { 't', 'e', 's', 't', 0 };
	uint8_t key[ 16 ]            = { 0 };

	libcerror_error_t *error = NULL;
	libfvde_volume_t *volume = NULL;
	int expected_result      = 0;
	int function_index       = 0;
	int has_failed           = 0;
	int memory_function      = 0;
	int result               = 0;
	int test_number          = 0;

	/* Initialize test
	 */
	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test clearing a previous password and copying a new one with failing memory functions
	 */
	for( function_index = 0;
	     function_index < 4;
	     function_index++ )
	{
		memory_function = FVDE_TEST_MEMORY_FUNCTION_MEMSET;

		for( test_number = 0;
		     test_number < 2;
		     test_number++ )
		{
			result = libfvde_volume_set_utf8_password(
			          volume,
			          (uint8_t *) "password",
			          8,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libfvde_volume_set_utf8_recovery_password(
			          volume,
			          (uint8_t *) "password",
			          8,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			fvde_test_memory_set_attempts_before_fail(
			 memory_function,
			 0 );

			switch( function_index )
			{
				case 0:
					result = libfvde_volume_set_utf8_password(
					          volume,
					          (uint8_t *) "password",
					          8,
					          &error );
					break;

				case 1:
					result = libfvde_volume_set_utf16_password(
					          volume,
					          utf16_password,
					          4,
					          &error );
					break;

				case 2:
					result = libfvde_volume_set_utf8_recovery_password(
					          volume,
					          (uint8_t *) "password",
					          8,
					          &error );
					break;

				default:
					result = libfvde_volume_set_utf16_recovery_password(
					          volume,
					          utf16_password,
					          4,
					          &error );
					break;
			}
			has_failed = fvde_test_memory_reset_attempts_before_fail(
			              memory_function );

			/* The failure does not occur if the memory function is not hooked
			 */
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
			else
			{
				libcerror_error_free(
				 &error );
			}
			memory_function = FVDE_TEST_MEMORY_FUNCTION_MALLOC;
		}
	}
	fvde_test_memcpy_attempts_before_fail = 0;

	result = libfvde_volume_set_keys(
	          volume,
	          key,
	          16,
	          &error );

	if( fvde_test_memcpy_attempts_before_fail != -1 )
	{
		fvde_test_memcpy_attempts_before_fail = -1;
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
	/* The memory_set calls of free clear the volume master key and both passwords
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		result = libfvde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) "password",
		          8,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfvde_volume_set_utf8_recovery_password(
		          volume,
		          (uint8_t *) "password",
		          8,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fvde_test_memset_attempts_before_fail = test_number;

		result = libfvde_volume_free(
		          &volume,
		          &error );

		has_failed = fvde_test_memory_reset_attempts_before_fail(
		              FVDE_TEST_MEMORY_FUNCTION_MEMSET );

		expected_result = 1;

		if( has_failed != 0 )
		{
			expected_result = -1;
		}
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_result );

		FVDE_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		libcerror_error_free(
		 &error );

		result = libfvde_volume_initialize(
		          &volume,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Clean up
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fvde_test_memset_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests opening a volume with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_memory_failures(
     void )
{
	/* The number of attempts of: malloc, memcpy, memset and realloc
	 */
	int number_of_fail_tests[ FVDE_TEST_MEMORY_NUMBER_OF_FUNCTIONS ] = { 8, 64, 6, 64 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfvde_volume_t *volume         = NULL;
	uint8_t *image_data              = NULL;
	size64_t size                    = 0;
	int has_failed                   = 0;
	int memory_function              = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_create_image(
	          &image_data,
	          1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fvde_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          65536,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( memory_function = 0;
	     memory_function < FVDE_TEST_MEMORY_NUMBER_OF_FUNCTIONS;
	     memory_function++ )
	{
		for( test_number = 0;
		     test_number < number_of_fail_tests[ memory_function ];
		     test_number++ )
		{
			result = libfvde_volume_initialize(
			          &volume,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			fvde_test_memory_set_attempts_before_fail(
			 memory_function,
			 test_number );

			result = libfvde_volume_open_file_io_handle(
			          volume,
			          file_io_handle,
			          LIBFVDE_OPEN_READ,
			          &error );

			has_failed = fvde_test_memory_reset_attempts_before_fail(
			              memory_function );

			if( result != 1 )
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
			else
			{
				FVDE_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				/* A failure to read the logical volume metadata does not fail the open
				 */
				result = libfvde_volume_get_logical_volume_size(
				          volume,
				          &size,
				          &error );

				if( ( has_failed != 0 )
				 && ( result == -1 ) )
				{
					FVDE_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				else
				{
					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					FVDE_TEST_ASSERT_EQUAL_UINT64(
					 "size",
					 size,
					 (uint64_t) 4096 );
				}
			}
			result = libfvde_volume_free(
			          &volume,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( has_failed == 0 )
			{
				break;
			}
		}
	}
	/* Clean up
	 */
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Opens a volume and retrieves its volume group, logical and physical volume
 * with a failing malloc
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_with_malloc_failure(
     uint8_t *image_data,
     uint8_t *second_image_data,
     int number_of_attempts,
     int *number_of_allocations )
{
	libbfio_handle_t *file_io_handle           = NULL;
	libbfio_handle_t *pool_io_handle           = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libcerror_error_t *error                   = NULL;
	libfvde_logical_volume_t *logical_volume   = NULL;
	libfvde_physical_volume_t *physical_volume = NULL;
	libfvde_volume_group_t *volume_group       = NULL;
	libfvde_volume_t *volume                   = NULL;
	int has_failed                             = 0;
	int number_of_handles                      = 1;
	int remaining_attempts                     = 0;
	int result                                 = 0;

	if( second_image_data != NULL )
	{
		number_of_handles = 2;
	}
	result = fvde_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          65536,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          number_of_handles,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fvde_test_open_file_io_handle(
	          &pool_io_handle,
	          image_data,
	          65536,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          pool_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	pool_io_handle = NULL;

	if( second_image_data != NULL )
	{
		result = fvde_test_open_file_io_handle(
		          &pool_io_handle,
		          second_image_data,
		          65536,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_pool_set_handle(
		          file_io_pool,
		          1,
		          pool_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		pool_io_handle = NULL;
	}
	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fvde_test_malloc_attempts_before_fail = number_of_attempts;

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
	          &error );

	if( result == 1 )
	{
		result = libfvde_volume_open_physical_volume_files_file_io_pool(
		          volume,
		          file_io_pool,
		          &error );
	}
	if( result == 1 )
	{
		result = libfvde_volume_get_volume_group(
		          volume,
		          &volume_group,
		          &error );
	}
	if( result == 1 )
	{
		result = libfvde_volume_group_get_physical_volume_by_index(
		          volume_group,
		          0,
		          &physical_volume,
		          &error );
	}
	if( result == 1 )
	{
		result = libfvde_volume_group_get_logical_volume_by_index(
		          volume_group,
		          0,
		          &logical_volume,
		          &error );
	}
	has_failed         = (int) ( fvde_test_malloc_attempts_before_fail == -1 );
	remaining_attempts = fvde_test_malloc_attempts_before_fail;

	fvde_test_malloc_attempts_before_fail = -1;

	if( number_of_allocations != NULL )
	{
		*number_of_allocations = number_of_attempts - remaining_attempts;
	}
	if( result != 1 )
	{
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "has_failed",
		 has_failed,
		 1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	if( logical_volume != NULL )
	{
		libfvde_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( physical_volume != NULL )
	{
		libfvde_physical_volume_free(
		 &physical_volume,
		 NULL );
	}
	if( volume_group != NULL )
	{
		libfvde_volume_group_free(
		 &volume_group,
		 NULL );
	}
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fvde_test_malloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( pool_io_handle != NULL )
	{
		libbfio_handle_free(
		 &pool_io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests opening a volume with 1 and 2 physical volumes with failing allocations
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_last_allocations_failures(
     void )
{
	uint8_t *image_data            = NULL;
	uint8_t *second_image_data     = NULL;
	int number_of_allocations      = 0;
	int number_of_physical_volumes = 0;
	int result                     = 0;
	int test_number                = 0;

	for( number_of_physical_volumes = 1;
	     number_of_physical_volumes <= 2;
	     number_of_physical_volumes++ )
	{
		result = fvde_test_synthetic_volume_create_image(
		          &image_data,
		          number_of_physical_volumes );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( number_of_physical_volumes == 2 )
		{
			result = fvde_test_volume_create_second_physical_volume_image(
			          &second_image_data,
			          image_data );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		fvde_test_malloc_attempts_before_fail = -1;

		result = fvde_test_volume_open_with_malloc_failure(
		          image_data,
		          second_image_data,
		          1000000,
		          &number_of_allocations );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_LESS_THAN_INT(
		 "number_of_allocations",
		 number_of_allocations,
		 1000000 );

		for( test_number = number_of_allocations - 1;
		     test_number >= ( number_of_allocations - 32 );
		     test_number-- )
		{
			result = fvde_test_volume_open_with_malloc_failure(
			          image_data,
			          second_image_data,
			          test_number,
			          NULL );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		memory_free(
		 image_data );

		image_data = NULL;
	}
	memory_free(
	 second_image_data );

	return( 1 );

on_error:
	if( second_image_data != NULL )
	{
		memory_free(
		 second_image_data );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

#if defined( FVDE_TEST_RWLOCK_HOOKS )

/* Tests the libfvde_volume_open_physical_volume_files function with failing
 * read/write lock functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_by_name_lock_failures(
     void )
{
	char *filenames[ 1 ] = { "fvde_test_volume.raw" };

	libcerror_error_t *error = NULL;
	libfvde_volume_t *volume = NULL;
	int fail_unlock          = 0;
	int has_failed           = 0;
	int result               = 0;
	int test_number          = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_write_file(
	          filenames[ 0 ],
	          1,
	          0,
	          0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( fail_unlock = 0;
	     fail_unlock < 2;
	     fail_unlock++ )
	{
		has_failed = 1;

		for( test_number = 0;
		     has_failed != 0;
		     test_number++ )
		{
			result = libfvde_volume_initialize(
			          &volume,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libfvde_volume_open(
			          volume,
			          filenames[ 0 ],
			          LIBFVDE_OPEN_READ,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			fvde_test_rwlock_set_attempts_before_fail(
			 fail_unlock,
			 test_number );

			result = libfvde_volume_open_physical_volume_files(
			          volume,
			          filenames,
			          1,
			          &error );

			has_failed = fvde_test_rwlock_reset_attempts_before_fail(
			              fail_unlock );

			if( result != 1 )
			{
				FVDE_TEST_ASSERT_EQUAL_INT(
				 "has_failed",
				 has_failed,
				 1 );

				FVDE_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			result = libfvde_volume_free(
			          &volume,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	(void) remove(
	        filenames[ 0 ] );

	return( 1 );

on_error:
	fvde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	fvde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	(void) remove(
	        filenames[ 0 ] );

	return( 0 );
}

#define FVDE_TEST_VOLUME_NUMBER_OF_LOCKED_FUNCTIONS	25

/* Calls a libfvde_volume function that grabs the read/write lock
 * Returns the result of the function
 */
int fvde_test_volume_call_locked_function(
     libfvde_volume_t *volume,
     int function_index,
     libbfio_handle_t *file_io_handle,
     libbfio_pool_t *file_io_pool,
     libcerror_error_t **error )
{
	uint16_t utf16_password[ 5 ]         = { 't', 'e', 's', 't', 0 };
	uint8_t data[ 16 ]                   = { 0 };
	libfvde_volume_group_t *volume_group = NULL;
	size64_t size                        = 0;
	off64_t offset                       = 0;
	uint32_t encryption_method           = 0;
	int result                           = 0;

	switch( function_index )
	{
		case 0:
			result = (int) libfvde_volume_open_file_io_handle(
			          volume,
			          file_io_handle,
			          LIBFVDE_OPEN_READ,
			          error );
			break;

		case 1:
			result = (int) libfvde_volume_open_physical_volume_files_file_io_pool(
			          volume,
			          file_io_pool,
			          error );
			break;

		case 2:
			result = (int) libfvde_volume_close(
			          volume,
			          error );
			break;

		case 3:
			result = (int) libfvde_volume_read_encrypted_root_plist_file_io_handle(
			          volume,
			          file_io_handle,
			          error );
			break;

		case 4:
			result = (int) libfvde_volume_get_volume_group(
			          volume,
			          &volume_group,
			          error );
			break;

		case 5:
			result = (int) libfvde_volume_unlock(
			          volume,
			          error );
			break;

		case 6:
			result = (int) libfvde_volume_is_locked(
			          volume,
			          error );
			break;

		case 7:
			result = (int) libfvde_volume_read_buffer(
			          volume,
			          data,
			          16,
			          error );
			break;

		case 8:
			result = (int) libfvde_volume_read_buffer_at_offset(
			          volume,
			          data,
			          16,
			          0,
			          error );
			break;

		case 9:
			result = (int) libfvde_volume_seek_offset(
			          volume,
			          0,
			          SEEK_SET,
			          error );
			break;

		case 10:
			result = (int) libfvde_volume_get_offset(
			          volume,
			          &offset,
			          error );
			break;

		case 11:
			result = (int) libfvde_volume_get_logical_volume_size(
			          volume,
			          &size,
			          error );
			break;

		case 12:
			result = (int) libfvde_volume_get_logical_volume_encryption_method(
			          volume,
			          &encryption_method,
			          error );
			break;

		case 13:
			result = (int) libfvde_volume_get_logical_volume_identifier(
			          volume,
			          data,
			          16,
			          error );
			break;

		case 14:
			result = (int) libfvde_volume_get_logical_volume_group_identifier(
			          volume,
			          data,
			          16,
			          error );
			break;

		case 15:
			result = (int) libfvde_volume_get_physical_volume_size(
			          volume,
			          &size,
			          error );
			break;

		case 16:
			result = (int) libfvde_volume_get_physical_volume_encryption_method(
			          volume,
			          &encryption_method,
			          error );
			break;

		case 17:
			result = (int) libfvde_volume_get_physical_volume_identifier(
			          volume,
			          data,
			          16,
			          error );
			break;

		case 18:
			result = (int) libfvde_volume_set_keys(
			          volume,
			          data,
			          16,
			          error );
			break;

		case 19:
			result = (int) libfvde_volume_set_utf8_password(
			          volume,
			          (uint8_t *) "password",
			          8,
			          error );
			break;

		case 20:
			result = (int) libfvde_volume_set_utf16_password(
			          volume,
			          utf16_password,
			          4,
			          error );
			break;

		case 21:
			result = (int) libfvde_volume_set_utf8_recovery_password(
			          volume,
			          (uint8_t *) "password",
			          8,
			          error );
			break;

		case 22:
			result = (int) libfvde_volume_set_utf16_recovery_password(
			          volume,
			          utf16_password,
			          4,
			          error );
			break;

		case 23:
			result = (int) libfvde_volume_get_size(
			          volume,
			          &size,
			          error );
			break;

		case 24:
			result = (int) libfvde_volume_get_encryption_method(
			          volume,
			          &encryption_method,
			          error );
			break;

		default:
			break;
	}
	if( volume_group != NULL )
	{
		libfvde_volume_group_free(
		 &volume_group,
		 NULL );
	}
	return( result );
}

/* Tests the libfvde_volume functions with failing read/write lock functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_lock_failures(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libbfio_handle_t *plist_file_io_handle = NULL;
	libbfio_pool_t *file_io_pool           = NULL;
	libcerror_error_t *error               = NULL;
	libfvde_volume_t *volume               = NULL;
	uint8_t data[ 16 ]                     = { 0 };
	uint8_t *image_data                    = NULL;
	int fail_unlock                        = 0;
	int function_index                     = 0;
	int has_failed                         = 0;
	int result                             = 0;
	int test_number                        = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_create_image(
	          &image_data,
	          1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_index = 0;
	     function_index < FVDE_TEST_VOLUME_NUMBER_OF_LOCKED_FUNCTIONS;
	     function_index++ )
	{
		for( fail_unlock = 0;
		     fail_unlock < 2;
		     fail_unlock++ )
		{
			has_failed = 1;

			for( test_number = 0;
			     has_failed != 0;
			     test_number++ )
			{
				result = fvde_test_open_file_io_handle(
				          &file_io_handle,
				          image_data,
				          65536,
				          &error );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = fvde_test_open_file_io_handle(
				          &plist_file_io_handle,
				          (uint8_t *) "<plist></plist>",
				          15,
				          &error );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libbfio_pool_initialize(
				          &file_io_pool,
				          1,
				          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
				          &error );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libbfio_pool_set_handle(
				          file_io_pool,
				          0,
				          file_io_handle,
				          LIBBFIO_OPEN_READ,
				          &error );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libfvde_volume_initialize(
				          &volume,
				          &error );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				/* Opening the volume passes the keys on to the logical volume
			 */
				if( function_index == 0 )
				{
					result = libfvde_volume_set_keys(
					          volume,
					          data,
					          16,
					          &error );

					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					result = libfvde_volume_set_utf8_password(
					          volume,
					          (uint8_t *) "password",
					          8,
					          &error );

					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					result = libfvde_volume_set_utf8_recovery_password(
					          volume,
					          (uint8_t *) "password",
					          8,
					          &error );

					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

				}
				/* Function 0 opens the volume
				 */
				if( function_index != 0 )
				{
					result = libfvde_volume_open_file_io_handle(
					          volume,
					          file_io_handle,
					          LIBFVDE_OPEN_READ,
					          &error );

					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				/* The volume group requires the physical volume files to be open
				 */
				if( function_index == 4 )
				{
					result = libfvde_volume_open_physical_volume_files_file_io_pool(
					          volume,
					          file_io_pool,
					          &error );

					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				fvde_test_rwlock_set_attempts_before_fail(
				 fail_unlock,
				 test_number );

				result = fvde_test_volume_call_locked_function(
				          volume,
				          function_index,
				          ( function_index == 3 ) ? plist_file_io_handle : file_io_handle,
				          file_io_pool,
				          &error );

				/* Nested libraries use read/write locks as well
				 */
				has_failed = fvde_test_rwlock_reset_attempts_before_fail(
				              fail_unlock );

				if( error != NULL )
				{
					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					libcerror_error_free(
					 &error );
				}
				else if( ( has_failed != 0 )
				      && ( function_index != 0 ) )
				{
					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );
				}
				result = libfvde_volume_free(
				          &volume,
				          &error );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libbfio_pool_free(
				          &file_io_pool,
				          &error );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				file_io_handle = NULL;

				result = libbfio_handle_free(
				          &plist_file_io_handle,
				          &error );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
	}
	/* Test the free function with a failing read/write lock destroy function
	 */
	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fvde_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libfvde_volume_free(
	          &volume,
	          &error );

	fvde_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	memory_free(
	 image_data );

	return( 1 );

on_error:
	fvde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	fvde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	else if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( plist_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &plist_file_io_handle,
		 NULL );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

#endif /* defined( FVDE_TEST_RWLOCK_HOOKS ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

/* Tests key, password, recovery password, and encrypted root plist functions on libfvde_volume
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_keys_and_plist(
     void )
{
	uint8_t volume_master_key[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	uint16_t utf16_password[ 8 ]    = { 's', 'e', 'c', 'r', 'e', 't', '1', 0 };
	uint16_t utf16_password2[ 8 ]   = { 's', 'e', 'c', 'r', 'e', 't', '2', 0 };
	uint8_t plist_data[ 64 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfvde_volume_t *volume         = NULL;
	void *memset_result              = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_keys
	 */
	result = libfvde_volume_set_keys(
	          volume,
	          volume_master_key,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_set_keys(
	          NULL,
	          volume_master_key,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_volume_set_keys(
	          volume,
	          NULL,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_volume_set_keys(
	          volume,
	          volume_master_key,
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_utf8_password and set_utf16_password (double set to test clearing)
	 */
	result = libfvde_volume_set_utf8_password(
	          volume,
	          (uint8_t *) "pass1",
	          5,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_set_utf8_password(
	          volume,
	          (uint8_t *) "pass2",
	          5,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_set_utf16_password(
	          volume,
	          utf16_password,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_set_utf16_password(
	          volume,
	          utf16_password2,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_utf8_recovery_password and set_utf16_recovery_password
	 */
	result = libfvde_volume_set_utf8_recovery_password(
	          volume,
	          (uint8_t *) "rec1",
	          4,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_set_utf8_recovery_password(
	          volume,
	          (uint8_t *) "rec2",
	          4,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_set_utf16_recovery_password(
	          volume,
	          utf16_password,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_set_utf16_recovery_password(
	          volume,
	          utf16_password2,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test password setter error cases
	 */
	result = libfvde_volume_set_utf8_password(
	          NULL,
	          (uint8_t *) "pass1",
	          5,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_volume_set_utf16_password(
	          NULL,
	          utf16_password,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_volume_set_utf8_recovery_password(
	          NULL,
	          (uint8_t *) "rec1",
	          4,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_volume_set_utf16_recovery_password(
	          NULL,
	          utf16_password,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_encrypted_root_plist_file_io_handle
	 */
	memset_result = memory_set(
	                 plist_data,
	                 0x41,
	                 64 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          plist_data,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_read_encrypted_root_plist_file_io_handle(
	          volume,
	          file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases for read_encrypted_root_plist and open_physical_volume_files
	 */
	result = libfvde_volume_read_encrypted_root_plist_file_io_handle(
	          NULL,
	          file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_volume_read_encrypted_root_plist(
	          NULL,
	          "EncryptedRoot.plist",
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_volume_read_encrypted_root_plist(
	          volume,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libfvde_volume_read_encrypted_root_plist_wide(
	          NULL,
	          L"EncryptedRoot.plist",
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_volume_read_encrypted_root_plist_wide(
	          volume,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libfvde_volume_open_physical_volume_files(
	          NULL,
	          NULL,
	          0,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libfvde_volume_open_physical_volume_files_wide(
	          NULL,
	          NULL,
	          0,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libfvde_volume_open_physical_volume_files_file_io_pool(
	          NULL,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_free(
	          &volume,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_volume_open_physical_volume_files function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_physical_volume_files(
     const system_character_t *source )
{
	char narrow_source[ 256 ];
	char *filenames[ 2 ];

	libcerror_error_t *error             = NULL;
	libfvde_volume_t *volume             = NULL;
	libfvde_volume_group_t *volume_group = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = fvde_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_open(
	          volume,
	          narrow_source,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	filenames[ 0 ] = narrow_source;
	filenames[ 1 ] = narrow_source;

	result = libfvde_volume_open_physical_volume_files(
	          volume,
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

	result = libfvde_volume_open_physical_volume_files(
	          volume,
	          filenames,
	          2,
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

	filenames[ 0 ] = NULL;

	result = libfvde_volume_open_physical_volume_files(
	          volume,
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

	filenames[ 0 ] = "fvde_test_nonexistent_physical_volume.raw";

	result = libfvde_volume_open_physical_volume_files(
	          volume,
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

	/* Test regular cases
	 */
	filenames[ 0 ] = narrow_source;

	result = libfvde_volume_open_physical_volume_files(
	          volume,
	          filenames,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already opened error case
	 */
	result = libfvde_volume_open_physical_volume_files(
	          volume,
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

	/* Test volume group retrieval
	 */
	result = libfvde_volume_get_volume_group(
	          volume,
	          &volume_group,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_group",
	 volume_group );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_group_free(
	          &volume_group,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume_group",
	 volume_group );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfvde_volume_close(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test volume open with pre-set keys and passwords
	 */
	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_set_keys(
	          volume,
	          (uint8_t *) "0123456789abcdef",
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_set_utf8_password(
	          volume,
	          (uint8_t *) "password",
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_set_utf8_recovery_password(
	          volume,
	          (uint8_t *) "recovery",
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_open(
	          volume,
	          narrow_source,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_close(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume_group != NULL )
	{
		libfvde_volume_group_free(
		 &volume_group,
		 NULL );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfvde_volume_open_physical_volume_files_wide function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_physical_volume_files_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];
	wchar_t *filenames[ 2 ];

	libcerror_error_t *error = NULL;
	libfvde_volume_t *volume = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = fvde_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFVDE_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	filenames[ 0 ] = wide_source;
	filenames[ 1 ] = wide_source;

	result = libfvde_volume_open_physical_volume_files_wide(
	          volume,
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

	filenames[ 0 ] = NULL;

	result = libfvde_volume_open_physical_volume_files_wide(
	          volume,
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

	filenames[ 0 ] = L"fvde_test_nonexistent_physical_volume.raw";

	result = libfvde_volume_open_physical_volume_files_wide(
	          volume,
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

	/* Test regular cases
	 */
	filenames[ 0 ] = wide_source;

	result = libfvde_volume_open_physical_volume_files_wide(
	          volume,
	          filenames,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already opened error case
	 */
	result = libfvde_volume_open_physical_volume_files_wide(
	          volume,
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

	/* Clean up
	 */
	result = libfvde_volume_close(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfvde_volume_read_encrypted_root_plist functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_read_encrypted_root_plist(
     const system_character_t *source )
{
	char narrow_source[ 256 ];
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_source[ 256 ];
#endif

	libcerror_error_t *error = NULL;
	libfvde_volume_t *volume = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = fvde_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = fvde_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif

	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_read_encrypted_root_plist(
	          volume,
	          "",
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

	result = libfvde_volume_read_encrypted_root_plist(
	          volume,
	          "fvde_test_nonexistent_plist.wipekey",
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

	/* Test regular cases (including overwriting existing plist)
	 */
	result = libfvde_volume_read_encrypted_root_plist(
	          volume,
	          narrow_source,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_read_encrypted_root_plist(
	          volume,
	          narrow_source,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	/* Test wide error cases
	 */
	result = libfvde_volume_read_encrypted_root_plist_wide(
	          volume,
	          L"",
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

	result = libfvde_volume_read_encrypted_root_plist_wide(
	          volume,
	          L"fvde_test_nonexistent_plist.wipekey",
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

	/* Test wide regular case
	 */
	result = libfvde_volume_read_encrypted_root_plist_wide(
	          volume,
	          wide_source,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Clean up
	 */
	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_volume_get_volume_group function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_get_volume_group(
     libfvde_volume_t *volume )
{
	libcerror_error_t *error             = NULL;
	libfvde_volume_group_t *volume_group = NULL;
	int result                           = 0;

	/* Test regular cases
	 */
	result = libfvde_volume_get_volume_group(
	          volume,
	          &volume_group,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_group",
	 volume_group );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_volume_get_volume_group(
	          NULL,
	          &volume_group,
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

	result = libfvde_volume_get_volume_group(
	          volume,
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

	result = libfvde_volume_get_volume_group(
	          volume,
	          &volume_group,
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

	/* Clean up
	 */
	result = libfvde_volume_group_free(
	          &volume_group,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume_group",
	 volume_group );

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
	if( volume_group != NULL )
	{
		libfvde_volume_group_free(
		 &volume_group,
		 NULL );
	}
	return( 0 );
}

/* Tests the deprecated libfvde_volume_unlock, libfvde_volume_get_size,
 * libfvde_volume_get_encryption_method, and identifier functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_legacy_getters(
     libfvde_volume_t *volume )
{
	uint8_t uuid_data[ 16 ];

	libcerror_error_t *error   = NULL;
	size64_t size              = 0;
	uint32_t encryption_method = 0;
	int result                 = 0;

	/* Test libfvde_volume_unlock
	 */
	result = libfvde_volume_unlock(
	          volume,
	          &error );

	FVDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_unlock(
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

	/* Test libfvde_volume_get_size
	 */
	result = libfvde_volume_get_size(
	          volume,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_get_size(
	          NULL,
	          &size,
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

	result = libfvde_volume_get_size(
	          volume,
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

	/* Test libfvde_volume_get_encryption_method
	 */
	result = libfvde_volume_get_encryption_method(
	          volume,
	          &encryption_method,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_get_encryption_method(
	          NULL,
	          &encryption_method,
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

	result = libfvde_volume_get_encryption_method(
	          volume,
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

	/* Test libfvde_volume_get_logical_volume_identifier
	 */
	result = libfvde_volume_get_logical_volume_identifier(
	          volume,
	          uuid_data,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_get_logical_volume_identifier(
	          NULL,
	          uuid_data,
	          16,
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

	/* Test libfvde_volume_get_logical_volume_group_identifier
	 */
	result = libfvde_volume_get_logical_volume_group_identifier(
	          volume,
	          uuid_data,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_get_logical_volume_group_identifier(
	          NULL,
	          uuid_data,
	          16,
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

	/* Test libfvde_volume_get_physical_volume_identifier
	 */
	result = libfvde_volume_get_physical_volume_identifier(
	          volume,
	          uuid_data,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_get_physical_volume_identifier(
	          NULL,
	          uuid_data,
	          16,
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

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests internal physical volume open error cases
 * Returns 1 if successful or 0 if not
 */
int fvde_test_volume_open_physical_volume_file_internal(
     void )
{
	libbfio_handle_t *file_io_handle           = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libcerror_error_t *error                   = NULL;
	libfvde_internal_volume_t *internal_volume = NULL;
	libfvde_volume_t *volume                   = NULL;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libfvde_volume_initialize(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_volume = (libfvde_internal_volume_t *) volume;

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases for libfvde_internal_volume_open_physical_volume_file
	 */
	result = libfvde_internal_volume_open_physical_volume_file(
	          NULL,
	          file_io_pool,
	          0,
	          "test",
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

	result = libfvde_internal_volume_open_physical_volume_file(
	          internal_volume,
	          file_io_pool,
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	/* Test error cases for libfvde_internal_volume_open_physical_volume_file_wide
	 */
	result = libfvde_internal_volume_open_physical_volume_file_wide(
	          NULL,
	          file_io_pool,
	          0,
	          L"test",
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

	result = libfvde_internal_volume_open_physical_volume_file_wide(
	          internal_volume,
	          file_io_pool,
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

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test error cases for libfvde_internal_volume_open_physical_volume_file_io_handle
	 */
	result = libfvde_internal_volume_open_physical_volume_file_io_handle(
	          NULL,
	          file_io_pool,
	          0,
	          file_io_handle,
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

	internal_volume->access_flags = 0;

	result = libfvde_internal_volume_open_physical_volume_file_io_handle(
	          internal_volume,
	          file_io_pool,
	          0,
	          file_io_handle,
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

	internal_volume->access_flags = LIBFVDE_ACCESS_FLAG_WRITE;

	result = libfvde_internal_volume_open_physical_volume_file_io_handle(
	          internal_volume,
	          file_io_pool,
	          0,
	          file_io_handle,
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

	internal_volume->access_flags = LIBFVDE_ACCESS_FLAG_READ;

	result = libfvde_internal_volume_open_physical_volume_file_io_handle(
	          internal_volume,
	          file_io_pool,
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

	/* Test error cases for libfvde_internal_volume_open_read
	 */
	result = libfvde_internal_volume_open_read(
	          NULL,
	          file_io_handle,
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

	result = libfvde_internal_volume_open_read_physical_volume_files(
	          NULL,
	          file_io_pool,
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

	result = libfvde_internal_volume_open_read_physical_volume_files(
	          internal_volume,
	          file_io_pool,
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

	/* Test libfvde_volume_open and open_wide on non-existent file
	 */
	result = libfvde_volume_open(
	          volume,
	          "fvde_test_nonexistent_volume.raw",
	          LIBFVDE_OPEN_READ,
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libfvde_volume_open_wide(
	          volume,
	          L"fvde_test_nonexistent_volume.raw",
	          LIBFVDE_OPEN_READ,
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

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test libfvde_volume_open_file_io_handle on invalid data
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          (uint8_t *) "not a valid corestorage volume",
	          30,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFVDE_OPEN_READ,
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

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases for libfvde_volume_get_volume_group and legacy getters on closed volume
	 */
	result = libfvde_volume_unlock(
	          volume,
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

	/* Clean up
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_volume_free(
	          &volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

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
	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libfvde_volume_t *volume            = NULL;
	system_character_t *option_offset   = NULL;
	system_character_t *option_password = NULL;
	system_character_t *source          = NULL;
	system_integer_t option             = 0;
	size_t string_length                = 0;
	off64_t volume_offset               = 0;
	int result                          = 0;

	while( ( option = fvde_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:p:" ) ) ) != (system_integer_t) -1 )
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

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;

			case (system_integer_t) 'p':
				option_password = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = fvde_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FVDE_TEST_VOLUME_VERBOSE )
	libfvde_notify_set_verbose(
	 1 );
	libfvde_notify_set_stream(
	 stderr,
	 NULL );
#endif

	FVDE_TEST_RUN(
	 "libfvde_volume_initialize",
	 fvde_test_volume_initialize );

	FVDE_TEST_RUN(
	 "libfvde_volume_free",
	 fvde_test_volume_free );

	FVDE_TEST_RUN(
	 "libfvde_volume_keys_and_plist",
	 fvde_test_volume_keys_and_plist );

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

	FVDE_TEST_RUN(
	 "libfvde_volume_synthetic_operations",
	 fvde_test_volume_synthetic_operations );

	FVDE_TEST_RUN(
	 "libfvde_internal_volume_open_physical_volume_file",
	 fvde_test_volume_open_physical_volume_file_internal );

	FVDE_TEST_RUN(
	 "libfvde_volume_file_io_handle_failures",
	 fvde_test_volume_file_io_handle_failures );

	FVDE_TEST_RUN(
	 "libfvde_volume_open_mismatching_physical_volume_files",
	 fvde_test_volume_open_mismatching_physical_volume_files );

	FVDE_TEST_RUN(
	 "libfvde_volume_open_by_name",
	 fvde_test_volume_open_by_name );

	FVDE_TEST_RUN(
	 "libfvde_volume_open_damaged_encrypted_root_plist",
	 fvde_test_volume_open_damaged_encrypted_root_plist );

	FVDE_TEST_RUN(
	 "libfvde_volume_internal_values",
	 fvde_test_volume_internal_values );

#if defined( HAVE_FVDE_TEST_MEMORY )

	FVDE_TEST_RUN(
	 "libfvde_volume_set_keys_memory_failures",
	 fvde_test_volume_set_keys_memory_failures );

	FVDE_TEST_RUN(
	 "libfvde_volume_open_last_allocations_failures",
	 fvde_test_volume_open_last_allocations_failures );

	FVDE_TEST_RUN(
	 "libfvde_volume_open_memory_failures",
	 fvde_test_volume_open_memory_failures );

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

#if defined( FVDE_TEST_RWLOCK_HOOKS )

	FVDE_TEST_RUN(
	 "libfvde_volume_open_by_name_lock_failures",
	 fvde_test_volume_open_by_name_lock_failures );

	FVDE_TEST_RUN(
	 "libfvde_volume_lock_failures",
	 fvde_test_volume_lock_failures );

#endif /* defined( FVDE_TEST_RWLOCK_HOOKS ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
		          &file_io_handle,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfvde_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		FVDE_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( ( result != 0 )
	 && ( volume_offset == 0 ) )
	{
		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_open",
		 fvde_test_volume_open,
		 source,
		 option_password );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_open_wide",
		 fvde_test_volume_open_wide,
		 source,
		 option_password );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_open_file_io_handle",
		 fvde_test_volume_open_file_io_handle,
		 source,
		 option_password );

		FVDE_TEST_RUN(
		 "libfvde_volume_close",
		 fvde_test_volume_close );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_open_close",
		 fvde_test_volume_open_close,
		 source,
		 option_password );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_open_physical_volume_files",
		 fvde_test_volume_open_physical_volume_files,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_open_physical_volume_files_wide",
		 fvde_test_volume_open_physical_volume_files_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_read_encrypted_root_plist",
		 fvde_test_volume_read_encrypted_root_plist,
		 source );

	}
	if( result != 0 )
	{
		/* Initialize volume for tests
		 */
		result = fvde_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          option_password,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_signal_abort",
		 fvde_test_volume_signal_abort,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_get_volume_group",
		 fvde_test_volume_get_volume_group,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_legacy_getters",
		 fvde_test_volume_legacy_getters,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_is_locked",
		 fvde_test_volume_is_locked,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_read_buffer",
		 fvde_test_volume_read_buffer,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_read_buffer_at_offset",
		 fvde_test_volume_read_buffer_at_offset,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_seek_offset",
		 fvde_test_volume_seek_offset,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_get_offset",
		 fvde_test_volume_get_offset,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_get_logical_volume_size",
		 fvde_test_volume_get_logical_volume_size,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_get_logical_volume_encryption_method",
		 fvde_test_volume_get_logical_volume_encryption_method,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_get_physical_volume_size",
		 fvde_test_volume_get_physical_volume_size,
		 volume );

		FVDE_TEST_RUN_WITH_ARGS(
		 "libfvde_volume_get_physical_volume_encryption_method",
		 fvde_test_volume_get_physical_volume_encryption_method,
		 volume );

		/* Clean up
		 */
		result = fvde_test_volume_close_source(
		          &volume,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        FVDE_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfvde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

