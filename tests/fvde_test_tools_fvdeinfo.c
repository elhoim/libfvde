/*
 * Tools fvdeinfo functions test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_function_hooks.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_synthetic_volume.h"
#include "fvde_test_unused.h"

#include "../fvdetools/fvdetools_getopt.h"
#include "../fvdetools/fvdetools_signal.h"
#include "../fvdetools/info_handle.h"

/* fvdeinfo.c is built with its main function renamed to fvdeinfo_main,
 * which is undone here for the main function of the test program
 */
#undef main
#undef wmain

extern info_handle_t *fvdeinfo_info_handle;
extern int fvdeinfo_abort;

void fvdeinfo_signal_handler(
      fvdetools_signal_t signal );

int fvdeinfo_main(
     int argc,
     char * const argv[] );

/* The password returned by the prompt for password function, NULL to fail
 */
const system_character_t *fvde_test_tools_fvdeinfo_password = NULL;

/* The number of times a password was prompted for
 */
int fvde_test_tools_fvdeinfo_number_of_prompts = 0;

/* Replaces the prompt for password function of fvdetools_input.c so that
 * the tests do not depend on a terminal
 * Returns 1 if successful or -1 on error
 */
int fvdetools_prompt_for_password(
     FILE *stream FVDE_TEST_ATTRIBUTE_UNUSED,
     const system_character_t *request_string FVDE_TEST_ATTRIBUTE_UNUSED,
     system_character_t *password,
     size_t password_size,
     libcerror_error_t **error )
{
	size_t password_length = 0;

	FVDE_TEST_UNREFERENCED_PARAMETER( stream )
	FVDE_TEST_UNREFERENCED_PARAMETER( request_string )

	fvde_test_tools_fvdeinfo_number_of_prompts++;

	if( fvde_test_tools_fvdeinfo_password == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "unable to prompt for password." );

		return( -1 );
	}
	password_length = system_string_length(
	                   fvde_test_tools_fvdeinfo_password );

	if( ( password_length >= password_size )
	 || ( system_string_copy(
	       password,
	       fvde_test_tools_fvdeinfo_password,
	       password_length + 1 ) == NULL ) )
	{
		return( -1 );
	}
	return( 1 );
}

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

#define FVDE_TEST_TOOLS_FVDEINFO	1

/* Determines if a redirected output file contains a string
 * Returns 1 if the message was found, 0 if not or -1 on error
 */
int fvde_test_tools_fvdeinfo_file_has_string(
     const char *filename,
     const char *string )
{
	char buffer[ 65536 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;

	(void) fflush(
	        stdout );

	(void) fflush(
	        stderr );

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_READ );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              65535 );

	(void) file_stream_close(
	        file_stream );

	buffer[ read_count ] = 0;

	if( narrow_string_search_string(
	     buffer,
	     string,
	     read_count ) == NULL )
	{
		return( 0 );
	}
	return( 1 );
}

/* Determines if the redirected stderr contains a message
 * Returns 1 if the message was found, 0 if not or -1 on error
 */
int fvde_test_tools_fvdeinfo_has_message(
     const char *message )
{
	return( fvde_test_tools_fvdeinfo_file_has_string(
	         "fvde_test_tools_fvdeinfo.log",
	         message ) );
}

/* Runs the fvdeinfo main function with stderr redirected to a file
 * Returns the exit status of the main function or -1 on error
 */
int fvde_test_tools_fvdeinfo_run(
     const char * const *arguments )
{
	char *argument_values[ 32 ];

	int argument_count = 0;

	while( arguments[ argument_count ] != NULL )
	{
		argument_values[ argument_count ] = (char *) arguments[ argument_count ];

		argument_count++;
	}
	argument_values[ argument_count ] = NULL;

	if( freopen(
	     "fvde_test_tools_fvdeinfo.log",
	     "w",
	     stderr ) == NULL )
	{
		return( -1 );
	}
	optind = 1;

	return( fvdeinfo_main(
	         argument_count,
	         argument_values ) );
}

/* Tests the fvdeinfo main function with options and sources
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdeinfo_main(
     void )
{
	struct
	{
		const char *arguments[ 13 ];

		int exit_status;

		/* A message expected on stderr or NULL
		 */
		const char *message;

	} test_values[ 10 ] = {
		{ { "fvdeinfo", "-h", NULL }, EXIT_SUCCESS, NULL },
		{ { "fvdeinfo", "-V", NULL }, EXIT_SUCCESS, NULL },
		{ { "fvdeinfo", "-Z", NULL }, EXIT_FAILURE, "Invalid argument: -Z" },
		{ { "fvdeinfo", NULL }, EXIT_FAILURE, "Missing source files or devices." },
		{ { "fvdeinfo", "-k", "invalid", "fvde_test_tools_fvdeinfo.raw", NULL }, EXIT_FAILURE, "Unable to set key." },
		{ { "fvdeinfo", "-o", "invalid", "fvde_test_tools_fvdeinfo.raw", NULL }, EXIT_FAILURE, "Unable to set volume offset." },
		{ { "fvdeinfo", "fvde_test_tools_fvdeinfo_missing.raw", NULL }, EXIT_FAILURE, "Unable to open: fvde_test_tools_fvdeinfo_missing.raw." },
		{ { "fvdeinfo", "-e", "fvde_test_tools_fvdeinfo_missing.plist", "fvde_test_tools_fvdeinfo.raw", NULL }, EXIT_FAILURE, "Unable to open" },
		{ { "fvdeinfo", "-u", "fvde_test_tools_fvdeinfo.raw", NULL }, EXIT_SUCCESS, NULL },
		{ { "fvdeinfo", "-k", "000102030405060708090a0b0c0d0e0f", "-o", "0", "-p", "password", "-r", "recovery", "-u", "-v", "fvde_test_tools_fvdeinfo.raw", NULL }, EXIT_SUCCESS, NULL } };

	int result      = 0;
	int value_index = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_write_file(
	          "fvde_test_tools_fvdeinfo.raw",
	          1,
	          0,
	          0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( value_index = 0;
	     value_index < 10;
	     value_index++ )
	{
		result = fvde_test_tools_fvdeinfo_run(
		          test_values[ value_index ].arguments );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 test_values[ value_index ].exit_status );

		if( test_values[ value_index ].message != NULL )
		{
			result = fvde_test_tools_fvdeinfo_has_message(
			          test_values[ value_index ].message );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	result = fvde_test_tools_fvdeinfo_file_has_string(
	          "fvde_test_tools_fvdeinfo_stdout.log",
	          "Name\t\t\t\t: test_lv\n" );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fvde_test_tools_fvdeinfo_file_has_string(
	          "fvde_test_tools_fvdeinfo_stdout.log",
	          "Size\t\t\t\t: 4.0 KiB (4096 bytes)\n" );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "fvdeinfo_info_handle",
	 fvdeinfo_info_handle );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fvdeinfo main function with a volume of 2 physical volumes of which the second file cannot be opened
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdeinfo_main_physical_volume_failures(
     void )
{
	const char *arguments[ 4 ] = { "fvdeinfo", "fvde_test_tools_fvdeinfo.raw", NULL, NULL };

	const char *second_filenames[ 2 ] = { "fvde_test_tools_fvdeinfo_missing.raw", "" };
	int filename_index                = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_write_file(
	          "fvde_test_tools_fvdeinfo.raw",
	          2,
	          0,
	          0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( filename_index = 0;
	     filename_index < 2;
	     filename_index++ )
	{
		arguments[ 2 ] = second_filenames[ filename_index ];

		result = fvde_test_tools_fvdeinfo_run(
		          arguments );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = fvde_test_tools_fvdeinfo_has_message(
		          "Unable to open" );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fvdeinfo main function with a locked volume
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdeinfo_main_locked(
     void )
{
	const char *arguments[ 3 ]            = { "fvdeinfo", "fvde_test_tools_fvdeinfo.raw", NULL };
	const char *unattended_arguments[ 4 ] = { "fvdeinfo", "-u", "fvde_test_tools_fvdeinfo.raw", NULL };
	const char *passwords[ 2 ]            = { "wrong", "" };
	int password_index                    = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_write_file(
	          "fvde_test_tools_fvdeinfo.raw",
	          1,
	          0,
	          1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test that unattended mode does not prompt for a password
	 */
	fvde_test_tools_fvdeinfo_number_of_prompts = 0;

	result = fvde_test_tools_fvdeinfo_run(
	          unattended_arguments );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_tools_fvdeinfo_number_of_prompts",
	 fvde_test_tools_fvdeinfo_number_of_prompts,
	 0 );

	result = fvde_test_tools_fvdeinfo_file_has_string(
	          "fvde_test_tools_fvdeinfo_stdout.log",
	          "\tIs locked\n" );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a wrong and an empty password
	 */
	for( password_index = 0;
	     password_index < 2;
	     password_index++ )
	{
		fvde_test_tools_fvdeinfo_password          = passwords[ password_index ];
		fvde_test_tools_fvdeinfo_number_of_prompts = 0;

		result = fvde_test_tools_fvdeinfo_run(
		          arguments );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_SUCCESS );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "fvde_test_tools_fvdeinfo_number_of_prompts",
		 fvde_test_tools_fvdeinfo_number_of_prompts,
		 1 );
	}
	/* Test a failing password prompt
	 */
	fvde_test_tools_fvdeinfo_password = NULL;

	result = fvde_test_tools_fvdeinfo_run(
	          arguments );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = fvde_test_tools_fvdeinfo_has_message(
	          "Unable to open" );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( FVDE_TEST_RWLOCK_HOOKS )

/* Tests the fvdeinfo main function with failing read/write lock unlock and destroy functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdeinfo_main_lock_failures(
     void )
{
	/* Arguments for 1 and 2 physical volumes, the password is prompted for when
	 * the volume is locked since unattended mode is not used
	 */
	const char *arguments[ 2 ][ 12 ] = {
		{ "fvdeinfo", "-k", "000102030405060708090a0b0c0d0e0f", "-ppassword", "-rrecovery",
		  "fvde_test_tools_fvdeinfo.raw", NULL },
		{ "fvdeinfo", "-k", "000102030405060708090a0b0c0d0e0f", "-ppassword", "-rrecovery",
		  "fvde_test_tools_fvdeinfo.raw", "fvde_test_tools_fvdeinfo_2.raw", NULL } };

	int has_failed                 = 0;
	int is_locked                  = 0;
	int lock_function              = 0;
	int number_of_physical_volumes = 0;
	int result                     = 0;
	int test_number                = 0;

	fvde_test_tools_fvdeinfo_password = "wrong";

	for( number_of_physical_volumes = 1;
	     number_of_physical_volumes <= 2;
	     number_of_physical_volumes++ )
	{
		for( is_locked = 0;
		     is_locked < 2;
		     is_locked++ )
		{
			result = fvde_test_synthetic_volume_write_file(
			          "fvde_test_tools_fvdeinfo.raw",
			          number_of_physical_volumes,
			          0,
			          is_locked );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = fvde_test_synthetic_volume_write_file(
			          "fvde_test_tools_fvdeinfo_2.raw",
			          2,
			          1,
			          is_locked );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			for( lock_function = 0;
			     lock_function < 2;
			     lock_function++ )
			{
				has_failed = 1;

				for( test_number = 0;
				     has_failed != 0;
				     test_number++ )
				{
					if( lock_function == 0 )
					{
						fvde_test_pthread_rwlock_unlock_attempts_before_fail = test_number;
					}
					else
					{
						fvde_test_pthread_rwlock_destroy_attempts_before_fail = test_number;
					}
					result = fvde_test_tools_fvdeinfo_run(
					          arguments[ number_of_physical_volumes - 1 ] );

					has_failed = (int) ( ( ( lock_function == 0 )
					                   && ( fvde_test_pthread_rwlock_unlock_attempts_before_fail == -1 ) )
					                  || ( ( lock_function == 1 )
					                   && ( fvde_test_pthread_rwlock_destroy_attempts_before_fail == -1 ) ) );

					fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
					fvde_test_pthread_rwlock_destroy_attempts_before_fail = -1;

					/* Some failures do not prevent the volume information from being printed
					 */
					if( result != EXIT_SUCCESS )
					{
						FVDE_TEST_ASSERT_EQUAL_INT(
						 "has_failed",
						 has_failed,
						 1 );

						result = fvde_test_tools_fvdeinfo_has_message(
						          "Unable to" );

						FVDE_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );
					}
					FVDE_TEST_ASSERT_IS_NULL(
					 "fvdeinfo_info_handle",
					 fvdeinfo_info_handle );
				}
			}
		}
	}
	(void) remove(
	        "fvde_test_tools_fvdeinfo_2.raw" );

	return( 1 );

on_error:
	fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	fvde_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( FVDE_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_FVDE_TEST_MEMORY )

/* Runs the fvdeinfo main function with a memory function that fails
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdeinfo_run_with_memory_failure(
     const char * const *arguments,
     int memory_function,
     int number_of_attempts )
{
	int has_failed = 0;
	int result     = 0;

	fvde_test_memory_set_attempts_before_fail(
	 memory_function,
	 number_of_attempts );

	result = fvde_test_tools_fvdeinfo_run(
	          arguments );

	has_failed = fvde_test_memory_reset_attempts_before_fail(
	              memory_function );

	/* Some failures do not prevent the main function from succeeding
	 */
	if( result != EXIT_SUCCESS )
	{
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "has_failed",
		 has_failed,
		 1 );

		result = fvde_test_tools_fvdeinfo_has_message(
		          "Unable to" );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	FVDE_TEST_ASSERT_IS_NULL(
	 "fvdeinfo_info_handle",
	 fvdeinfo_info_handle );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fvdeinfo main function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdeinfo_main_memory_failures(
     void )
{
	/* Arguments for 1 and 2 physical volumes, the password is prompted for when
	 * the volume is locked since unattended mode is not used
	 */
	const char *arguments[ 2 ][ 12 ] = {
		{ "fvdeinfo", "-k", "000102030405060708090a0b0c0d0e0f", "-ppassword", "-rrecovery",
		  "fvde_test_tools_fvdeinfo.raw", NULL },
		{ "fvdeinfo", "-k", "000102030405060708090a0b0c0d0e0f", "-ppassword", "-rrecovery",
		  "fvde_test_tools_fvdeinfo.raw", "fvde_test_tools_fvdeinfo_2.raw", NULL } };

	/* The number of attempts of: malloc, memcpy, memset and realloc
	 */
	int number_of_fail_tests[ FVDE_TEST_MEMORY_NUMBER_OF_FUNCTIONS ] = { 6, 4, 3, 16 };
	int is_locked                  = 0;
	int memory_function            = 0;
	int number_of_allocations      = 0;
	int number_of_physical_volumes = 0;
	int result                     = 0;
	int test_number                = 0;

	fvde_test_tools_fvdeinfo_password = "wrong";

	for( number_of_physical_volumes = 1;
	     number_of_physical_volumes <= 2;
	     number_of_physical_volumes++ )
	{
		for( is_locked = 0;
		     is_locked < 2;
		     is_locked++ )
		{
			result = fvde_test_synthetic_volume_write_file(
			          "fvde_test_tools_fvdeinfo.raw",
			          number_of_physical_volumes,
			          0,
			          is_locked );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = fvde_test_synthetic_volume_write_file(
			          "fvde_test_tools_fvdeinfo_2.raw",
			          2,
			          1,
			          is_locked );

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
					result = fvde_test_tools_fvdeinfo_run_with_memory_failure(
					          arguments[ number_of_physical_volumes - 1 ],
					          memory_function,
					          test_number );

					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
			}
			/* Test failing the last allocations
			 */
			fvde_test_malloc_attempts_before_fail = 1000000;

			result = fvde_test_tools_fvdeinfo_run(
			          arguments[ number_of_physical_volumes - 1 ] );

			number_of_allocations = 1000000 - fvde_test_malloc_attempts_before_fail;

			fvde_test_malloc_attempts_before_fail = -1;

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_SUCCESS );

			FVDE_TEST_ASSERT_LESS_THAN_INT(
			 "number_of_allocations",
			 number_of_allocations,
			 1000000 );

			for( test_number = number_of_allocations - 1;
			     test_number >= ( number_of_allocations - 64 );
			     test_number-- )
			{
				result = fvde_test_tools_fvdeinfo_run_with_memory_failure(
				          arguments[ number_of_physical_volumes - 1 ],
				          FVDE_TEST_MEMORY_FUNCTION_MALLOC,
				          test_number );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
	}
	(void) remove(
	        "fvde_test_tools_fvdeinfo_2.raw" );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

/* Tests the fvdeinfo_signal_handler function
 * Since the signal handler closes stdin this must be the last test
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdeinfo_signal_handler(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	if( freopen(
	     "fvde_test_tools_fvdeinfo.log",
	     "w",
	     stderr ) == NULL )
	{
		return( 0 );
	}
	fvdeinfo_abort = 0;

	fvdeinfo_signal_handler(
	 (fvdetools_signal_t) 0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvdeinfo_abort",
	 fvdeinfo_abort,
	 1 );

	/* Test with an info handle without a volume, signal abort fails and
	 * stdin is already closed
	 */
	result = info_handle_initialize(
	          &fvdeinfo_info_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fvdeinfo_signal_handler(
	 (fvdetools_signal_t) 0 );

	result = fvde_test_tools_fvdeinfo_has_message(
	          "unable to close stdin" );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &fvdeinfo_info_handle,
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
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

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

#if defined( FVDE_TEST_TOOLS_FVDEINFO )

	/* The test harness expects no output, the output of the tool and of failing
	 * tests is written to a file
	 */
	if( freopen(
	     "fvde_test_tools_fvdeinfo_stdout.log",
	     "w",
	     stdout ) == NULL )
	{
		return( EXIT_FAILURE );
	}
	FVDE_TEST_RUN(
	 "fvdeinfo_main",
	 fvde_test_tools_fvdeinfo_main );

	FVDE_TEST_RUN(
	 "fvdeinfo_main_physical_volume_failures",
	 fvde_test_tools_fvdeinfo_main_physical_volume_failures );

	FVDE_TEST_RUN(
	 "fvdeinfo_main_locked",
	 fvde_test_tools_fvdeinfo_main_locked );

#if defined( FVDE_TEST_RWLOCK_HOOKS )

	FVDE_TEST_RUN(
	 "fvdeinfo_main_lock_failures",
	 fvde_test_tools_fvdeinfo_main_lock_failures );

#endif /* defined( FVDE_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_FVDE_TEST_MEMORY )

	FVDE_TEST_RUN(
	 "fvdeinfo_main_memory_failures",
	 fvde_test_tools_fvdeinfo_main_memory_failures );

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	FVDE_TEST_RUN(
	 "fvdeinfo_signal_handler",
	 fvde_test_tools_fvdeinfo_signal_handler );

	(void) remove(
	        "fvde_test_tools_fvdeinfo.raw" );

#endif /* defined( FVDE_TEST_TOOLS_FVDEINFO ) */

	return( EXIT_SUCCESS );

#if defined( FVDE_TEST_TOOLS_FVDEINFO )

on_error:
	(void) remove(
	        "fvde_test_tools_fvdeinfo.raw" );

	(void) remove(
	        "fvde_test_tools_fvdeinfo_2.raw" );

	return( EXIT_FAILURE );

#endif
}
