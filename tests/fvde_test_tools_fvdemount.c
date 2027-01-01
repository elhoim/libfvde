/*
 * Tools fvdemount functions test program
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
#include "../fvdetools/mount_fuse.h"
#include "../fvdetools/mount_handle.h"

/* fvdemount.c is built with its main function renamed to fvdemount_main,
 * which is undone here for the main function of the test program
 */
#undef main
#undef wmain

extern mount_handle_t *fvdemount_mount_handle;
extern int fvdemount_abort;

void fvdemount_signal_handler(
      fvdetools_signal_t signal );

int fvdemount_main(
     int argc,
     char * const argv[] );

/* The password returned by the prompt for password function, NULL to fail
 */
const system_character_t *fvde_test_tools_fvdemount_password = NULL;

/* The number of times a password was prompted for
 */
int fvde_test_tools_fvdemount_number_of_prompts = 0;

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

	fvde_test_tools_fvdemount_number_of_prompts++;

	if( fvde_test_tools_fvdemount_password == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "unable to prompt for password." );

		return( -1 );
	}
	password_length = system_string_length(
	                   fvde_test_tools_fvdemount_password );

	if( ( password_length >= password_size )
	 || ( system_string_copy(
	       password,
	       fvde_test_tools_fvdemount_password,
	       password_length + 1 ) == NULL ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* The fuse_new function of fuse 3.17 and later is an inline function that cannot be replaced
 */
#if defined( HAVE_LIBFUSE3 ) && ( FUSE_VERSION < 317 ) && defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ )

#define FVDE_TEST_TOOLS_FVDEMOUNT	1

/* The test program defines the libfuse functions used by fvdemount.c, these take
 * precedence over those of the library so that nothing is mounted
 */

/* Values to make a fuse function fail
 */
int fvde_test_fuse_new_fails                       = 0;
int fvde_test_fuse_mount_fails                     = 0;
int fvde_test_fuse_daemonize_fails                 = 0;
int fvde_test_fuse_loop_fails                      = 0;
int fvde_test_fuse_opt_add_arg_attempts_before_fail = -1;

/* Values recorded by the fuse functions
 */
struct fuse_operations fvde_test_fuse_operations;
void *fvde_test_fuse_private_data       = NULL;
const char *fvde_test_fuse_mount_point  = NULL;
const char *fvde_test_fuse_options      = NULL;
int fvde_test_fuse_number_of_arguments  = 0;
int fvde_test_fuse_number_of_daemonizes = 0;
int fvde_test_fuse_number_of_loops      = 0;
int fvde_test_fuse_number_of_unmounts   = 0;
int fvde_test_fuse_number_of_destroys   = 0;
int fvde_test_fuse_handle               = 0;

struct fuse *fuse_new_30(
              struct fuse_args *arguments FVDE_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size,
              void *private_data )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( arguments )

	if( ( fvde_test_fuse_new_fails != 0 )
	 || ( operations_size != sizeof( struct fuse_operations ) ) )
	{
		return( NULL );
	}
	fvde_test_fuse_operations   = *operations;
	fvde_test_fuse_private_data = private_data;

	return( (struct fuse *) &fvde_test_fuse_handle );
}

int fuse_mount(
     struct fuse *fuse_handle FVDE_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fvde_test_fuse_mount_point = mount_point;

	return( ( fvde_test_fuse_mount_fails != 0 ) ? -1 : 0 );
}

int fuse_daemonize(
     int foreground FVDE_TEST_ATTRIBUTE_UNUSED )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( foreground )

	fvde_test_fuse_number_of_daemonizes++;

	return( ( fvde_test_fuse_daemonize_fails != 0 ) ? -1 : 0 );
}

int fuse_loop(
     struct fuse *fuse_handle FVDE_TEST_ATTRIBUTE_UNUSED )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fvde_test_fuse_number_of_loops++;

	return( ( fvde_test_fuse_loop_fails != 0 ) ? -1 : 0 );
}

void fuse_unmount(
      struct fuse *fuse_handle FVDE_TEST_ATTRIBUTE_UNUSED )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fvde_test_fuse_number_of_unmounts++;
}

void fuse_destroy(
      struct fuse *fuse_handle FVDE_TEST_ATTRIBUTE_UNUSED )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fvde_test_fuse_number_of_destroys++;
}

int fuse_opt_add_arg(
     struct fuse_args *arguments FVDE_TEST_ATTRIBUTE_UNUSED,
     const char *argument )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( arguments )

	if( fvde_test_fuse_opt_add_arg_attempts_before_fail == 0 )
	{
		fvde_test_fuse_opt_add_arg_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fvde_test_fuse_opt_add_arg_attempts_before_fail > 0 )
	{
		fvde_test_fuse_opt_add_arg_attempts_before_fail--;
	}
	fvde_test_fuse_number_of_arguments++;
	fvde_test_fuse_options = argument;

	return( 0 );
}

void fuse_opt_free_args(
      struct fuse_args *arguments FVDE_TEST_ATTRIBUTE_UNUSED )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( arguments )
}

/* Determines if the redirected stderr contains a message
 * Returns 1 if the message was found, 0 if not or -1 on error
 */
int fvde_test_tools_fvdemount_has_message(
     const char *message )
{
	char buffer[ 65536 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;

	(void) fflush(
	        stderr );

	file_stream = file_stream_open(
	               "fvde_test_tools_fvdemount.log",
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
	     message,
	     read_count ) == NULL )
	{
		return( 0 );
	}
	return( 1 );
}

/* Runs the fvdemount main function with stderr redirected to a file
 * Returns the exit status of the main function or -1 on error
 */
int fvde_test_tools_fvdemount_run(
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
	     "fvde_test_tools_fvdemount.log",
	     "w",
	     stderr ) == NULL )
	{
		return( -1 );
	}
	optind = 1;

	return( fvdemount_main(
	         argument_count,
	         argument_values ) );
}

/* Tests the fvdemount main function with options and sources that fail
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdemount_main(
     void )
{
	struct
	{
		const char *arguments[ 6 ];

		int exit_status;

		/* A message expected on stderr or NULL
		 */
		const char *message;

	} test_values[ 9 ] = {
		{ { "fvdemount", "-h", NULL }, EXIT_SUCCESS, NULL },
		{ { "fvdemount", "-V", NULL }, EXIT_SUCCESS, NULL },
		{ { "fvdemount", "-Z", NULL }, EXIT_FAILURE, "Invalid argument: -Z" },
		{ { "fvdemount", NULL }, EXIT_FAILURE, "Missing source files or devices." },
		{ { "fvdemount", "fvde_test_tools_fvdemount.raw", NULL }, EXIT_FAILURE, "Unable to open source volume" },
		{ { "fvdemount", "-k", "invalid", "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL }, EXIT_FAILURE, "Unable to set key." },
		{ { "fvdemount", "-o", "invalid", "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL }, EXIT_FAILURE, "Unable to set volume offset." },
		{ { "fvdemount", "fvde_test_tools_fvdemount_missing.raw", "fvde_test_mount_point", NULL }, EXIT_FAILURE, "Unable to open source volume" },
		{ { "fvdemount", "-e", "fvde_test_tools_fvdemount_missing.plist", "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL }, EXIT_FAILURE, "Unable to open source volume" } };

	int result      = 0;
	int value_index = 0;

	for( value_index = 0;
	     value_index < 9;
	     value_index++ )
	{
		result = fvde_test_tools_fvdemount_run(
		          test_values[ value_index ].arguments );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 test_values[ value_index ].exit_status );

		if( test_values[ value_index ].message != NULL )
		{
			result = fvde_test_tools_fvdemount_has_message(
			          test_values[ value_index ].message );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	FVDE_TEST_ASSERT_IS_NULL(
	 "fvdemount_mount_handle",
	 fvdemount_mount_handle );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fvdemount main function when mounting
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdemount_main_mount(
     void )
{
	const char *arguments[ 14 ] = {
		"fvdemount", "-k", "000102030405060708090a0b0c0d0e0f", "-o", "0", "-p", "password",
		"-r", "recovery", "-u", "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL, NULL };
	const char *option_arguments[ 6 ] = {
		"fvdemount", "-X", "allow_other", "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL };
	const char *verbose_arguments[ 5 ] = {
		"fvdemount", "-v", "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL };

	int result      = 0;
	int test_number = 0;

	fvde_test_fuse_number_of_daemonizes = 0;
	fvde_test_fuse_number_of_loops      = 0;
	fvde_test_fuse_number_of_unmounts   = 0;
	fvde_test_fuse_number_of_destroys   = 0;

	result = fvde_test_tools_fvdemount_run(
	          arguments );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_fuse_number_of_daemonizes",
	 fvde_test_fuse_number_of_daemonizes,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_fuse_number_of_loops",
	 fvde_test_fuse_number_of_loops,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_fuse_number_of_unmounts",
	 fvde_test_fuse_number_of_unmounts,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_fuse_number_of_destroys",
	 fvde_test_fuse_number_of_destroys,
	 1 );

	result = narrow_string_compare(
	          fvde_test_fuse_mount_point,
	          "fvde_test_mount_point",
	          22 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_fuse_private_data == fvdemount_mount_handle",
	 (int) ( fvde_test_fuse_private_data == (void *) fvdemount_mount_handle ),
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_fuse_operations",
	 (int) ( ( fvde_test_fuse_operations.open == &mount_fuse_open )
	      && ( fvde_test_fuse_operations.read == &mount_fuse_read )
	      && ( fvde_test_fuse_operations.release == &mount_fuse_release )
	      && ( fvde_test_fuse_operations.opendir == &mount_fuse_opendir )
	      && ( fvde_test_fuse_operations.readdir == &mount_fuse_readdir )
	      && ( fvde_test_fuse_operations.releasedir == &mount_fuse_releasedir )
	      && ( fvde_test_fuse_operations.getattr == &mount_fuse_getattr )
	      && ( fvde_test_fuse_operations.destroy == &mount_fuse_destroy ) ),
	 1 );

	/* The destroy function closes and frees the mount handle of an opened volume
	 */
	mount_fuse_destroy(
	 NULL );

	FVDE_TEST_ASSERT_IS_NULL(
	 "fvdemount_mount_handle",
	 fvdemount_mount_handle );

	/* Test extended options
	 */
	fvde_test_fuse_number_of_arguments = 0;

	result = fvde_test_tools_fvdemount_run(
	          option_arguments );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_fuse_number_of_arguments",
	 fvde_test_fuse_number_of_arguments,
	 3 );

	result = narrow_string_compare(
	          fvde_test_fuse_options,
	          "allow_other",
	          12 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	/* Test that verbose mode does not daemonize
	 */
	fvde_test_fuse_number_of_daemonizes = 0;

	result = fvde_test_tools_fvdemount_run(
	          verbose_arguments );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_fuse_number_of_daemonizes",
	 fvde_test_fuse_number_of_daemonizes,
	 0 );

	mount_fuse_destroy(
	 NULL );

	/* Test failing to add each of the 3 fuse arguments
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		fvde_test_fuse_opt_add_arg_attempts_before_fail = test_number;

		result = fvde_test_tools_fvdemount_run(
		          option_arguments );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = fvde_test_tools_fvdemount_has_message(
		          "Unable add fuse arguments." );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test failing fuse functions
	 */
	fvde_test_fuse_new_fails = 1;

	result = fvde_test_tools_fvdemount_run(
	          arguments );

	fvde_test_fuse_new_fails = 0;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = fvde_test_tools_fvdemount_has_message(
	          "Unable to create fuse handle." );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fvde_test_fuse_mount_fails = 1;

	result = fvde_test_tools_fvdemount_run(
	          arguments );

	fvde_test_fuse_mount_fails = 0;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = fvde_test_tools_fvdemount_has_message(
	          "Unable to fuse mount file system." );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fvde_test_fuse_daemonize_fails = 1;

	result = fvde_test_tools_fvdemount_run(
	          arguments );

	fvde_test_fuse_daemonize_fails = 0;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = fvde_test_tools_fvdemount_has_message(
	          "Unable to daemonize fuse." );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fvde_test_fuse_loop_fails = 1;

	result = fvde_test_tools_fvdemount_run(
	          arguments );

	fvde_test_fuse_loop_fails = 0;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = fvde_test_tools_fvdemount_has_message(
	          "Unable to run fuse loop." );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "fvdemount_mount_handle",
	 fvdemount_mount_handle );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fvdemount main function with a volume of 2 physical volumes of which the second file cannot be opened
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdemount_main_physical_volume_failures(
     void )
{
	const char *arguments[ 5 ] = { "fvdemount", "fvde_test_tools_fvdemount.raw", NULL, "fvde_test_mount_point", NULL };

	const char *second_filenames[ 2 ] = { "fvde_test_tools_fvdemount_missing.raw", "" };
	int filename_index                = 0;
	int result                        = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_write_file(
	          "fvde_test_tools_fvdemount.raw",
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

		result = fvde_test_tools_fvdemount_run(
		          arguments );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = fvde_test_tools_fvdemount_has_message(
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

/* Tests the fvdemount main function with a locked volume
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdemount_main_locked(
     void )
{
	const char *arguments[ 4 ]            = { "fvdemount", "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL };
	const char *unattended_arguments[ 5 ] = { "fvdemount", "-u", "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL };
	const char *passwords[ 3 ]            = { "wrong", "", NULL };
	int expected_exit_status              = 0;
	int password_index                    = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = fvde_test_synthetic_volume_write_file(
	          "fvde_test_tools_fvdemount.raw",
	          1,
	          0,
	          1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test that unattended mode does not prompt for a password
	 */
	fvde_test_tools_fvdemount_number_of_prompts = 0;

	result = fvde_test_tools_fvdemount_run(
	          unattended_arguments );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvde_test_tools_fvdemount_number_of_prompts",
	 fvde_test_tools_fvdemount_number_of_prompts,
	 0 );

	mount_fuse_destroy(
	 NULL );

	/* Test a wrong password, an empty password and a failing password prompt
	 */
	for( password_index = 0;
	     password_index < 3;
	     password_index++ )
	{
		fvde_test_tools_fvdemount_password          = passwords[ password_index ];
		fvde_test_tools_fvdemount_number_of_prompts = 0;

		result = fvde_test_tools_fvdemount_run(
		          arguments );

		expected_exit_status = EXIT_SUCCESS;

		if( passwords[ password_index ] == NULL )
		{
			expected_exit_status = EXIT_FAILURE;
		}
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_exit_status );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "fvde_test_tools_fvdemount_number_of_prompts",
		 fvde_test_tools_fvdemount_number_of_prompts,
		 1 );

		if( fvdemount_mount_handle != NULL )
		{
			mount_fuse_destroy(
			 NULL );
		}
	}
	return( 1 );

on_error:
	return( 0 );
}

#if defined( FVDE_TEST_RWLOCK_HOOKS )

/* Tests the fvdemount main function with failing read/write lock unlock and destroy functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdemount_main_lock_failures(
     void )
{
	/* Arguments for 1 and 2 physical volumes, the password is prompted for when
	 * the volume is locked since unattended mode is not used
	 */
	const char *arguments[ 2 ][ 12 ] = {
		{ "fvdemount", "-k", "000102030405060708090a0b0c0d0e0f", "-ppassword", "-rrecovery",
		  "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL },
		{ "fvdemount", "-k", "000102030405060708090a0b0c0d0e0f", "-ppassword", "-rrecovery",
		  "fvde_test_tools_fvdemount.raw", "fvde_test_tools_fvdemount_2.raw", "fvde_test_mount_point", NULL } };

	int has_failed                 = 0;
	int is_locked                  = 0;
	int lock_function              = 0;
	int number_of_physical_volumes = 0;
	int result                     = 0;
	int test_number                = 0;

	fvde_test_tools_fvdemount_password = "wrong";

	for( number_of_physical_volumes = 1;
	     number_of_physical_volumes <= 2;
	     number_of_physical_volumes++ )
	{
		for( is_locked = 0;
		     is_locked < 2;
		     is_locked++ )
		{
			result = fvde_test_synthetic_volume_write_file(
			          "fvde_test_tools_fvdemount.raw",
			          number_of_physical_volumes,
			          0,
			          is_locked );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = fvde_test_synthetic_volume_write_file(
			          "fvde_test_tools_fvdemount_2.raw",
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
					result = fvde_test_tools_fvdemount_run(
					          arguments[ number_of_physical_volumes - 1 ] );

					has_failed = (int) ( ( ( lock_function == 0 )
					                   && ( fvde_test_pthread_rwlock_unlock_attempts_before_fail == -1 ) )
					                  || ( ( lock_function == 1 )
					                   && ( fvde_test_pthread_rwlock_destroy_attempts_before_fail == -1 ) ) );

					if( result == EXIT_SUCCESS )
					{
						mount_fuse_destroy(
						 NULL );
					}
					fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
					fvde_test_pthread_rwlock_destroy_attempts_before_fail = -1;

					/* Some failures do not prevent the volume from being mounted
					 */
					if( result != EXIT_SUCCESS )
					{
						FVDE_TEST_ASSERT_EQUAL_INT(
						 "has_failed",
						 has_failed,
						 1 );

						result = fvde_test_tools_fvdemount_has_message(
						          "Unable to" );

						FVDE_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );
					}
					if( fvdemount_mount_handle != NULL )
					{
						mount_handle_free(
						 &fvdemount_mount_handle,
						 NULL );
					}
				}
			}
		}
	}
	(void) remove(
	        "fvde_test_tools_fvdemount_2.raw" );

	return( 1 );

on_error:
	fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	fvde_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	return( 0 );
}

#endif /* defined( FVDE_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_FVDE_TEST_MEMORY )

/* Runs the fvdemount main function with a memory function that fails
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdemount_run_with_memory_failure(
     const char * const *arguments,
     int memory_function,
     int number_of_attempts )
{
	int has_failed = 0;
	int result     = 0;

	fvde_test_memory_set_attempts_before_fail(
	 memory_function,
	 number_of_attempts );

	result = fvde_test_tools_fvdemount_run(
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

		result = fvde_test_tools_fvdemount_has_message(
		          "Unable to" );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	if( fvdemount_mount_handle != NULL )
	{
		if( result == EXIT_SUCCESS )
		{
			mount_fuse_destroy(
			 NULL );
		}
		else
		{
			mount_handle_free(
			 &fvdemount_mount_handle,
			 NULL );
		}
	}
	FVDE_TEST_ASSERT_IS_NULL(
	 "fvdemount_mount_handle",
	 fvdemount_mount_handle );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fvdemount main function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdemount_main_memory_failures(
     void )
{
	/* Arguments for 1 and 2 physical volumes, the password is prompted for when
	 * the volume is locked since unattended mode is not used
	 */
	const char *arguments[ 2 ][ 12 ] = {
		{ "fvdemount", "-k", "000102030405060708090a0b0c0d0e0f", "-ppassword", "-rrecovery",
		  "fvde_test_tools_fvdemount.raw", "fvde_test_mount_point", NULL },
		{ "fvdemount", "-k", "000102030405060708090a0b0c0d0e0f", "-ppassword", "-rrecovery",
		  "fvde_test_tools_fvdemount.raw", "fvde_test_tools_fvdemount_2.raw", "fvde_test_mount_point", NULL } };

	/* The number of attempts of: malloc, memcpy, memset and realloc
	 */
	int number_of_fail_tests[ FVDE_TEST_MEMORY_NUMBER_OF_FUNCTIONS ] = { 6, 4, 3, 16 };
	int is_locked                  = 0;
	int memory_function            = 0;
	int number_of_allocations      = 0;
	int number_of_physical_volumes = 0;
	int result                     = 0;
	int test_number                = 0;

	fvde_test_tools_fvdemount_password = "wrong";

	for( number_of_physical_volumes = 1;
	     number_of_physical_volumes <= 2;
	     number_of_physical_volumes++ )
	{
		for( is_locked = 0;
		     is_locked < 2;
		     is_locked++ )
		{
			result = fvde_test_synthetic_volume_write_file(
			          "fvde_test_tools_fvdemount.raw",
			          number_of_physical_volumes,
			          0,
			          is_locked );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = fvde_test_synthetic_volume_write_file(
			          "fvde_test_tools_fvdemount_2.raw",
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
					result = fvde_test_tools_fvdemount_run_with_memory_failure(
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

			result = fvde_test_tools_fvdemount_run(
			          arguments[ number_of_physical_volumes - 1 ] );

			number_of_allocations = 1000000 - fvde_test_malloc_attempts_before_fail;

			fvde_test_malloc_attempts_before_fail = -1;

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_SUCCESS );

			mount_fuse_destroy(
			 NULL );

			FVDE_TEST_ASSERT_LESS_THAN_INT(
			 "number_of_allocations",
			 number_of_allocations,
			 1000000 );

			for( test_number = number_of_allocations - 1;
			     test_number >= ( number_of_allocations - 64 );
			     test_number-- )
			{
				result = fvde_test_tools_fvdemount_run_with_memory_failure(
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
	        "fvde_test_tools_fvdemount_2.raw" );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

/* Tests the fvdemount_signal_handler function
 * Since the signal handler closes stdin this must be the last test
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdemount_signal_handler(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	if( freopen(
	     "fvde_test_tools_fvdemount.log",
	     "w",
	     stderr ) == NULL )
	{
		return( 0 );
	}
	fvdemount_abort = 0;

	fvdemount_signal_handler(
	 (fvdetools_signal_t) 0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvdemount_abort",
	 fvdemount_abort,
	 1 );

	/* Test with a mount handle without a volume, signal abort fails and
	 * stdin is already closed
	 */
	result = mount_handle_initialize(
	          &fvdemount_mount_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fvdemount_signal_handler(
	 (fvdetools_signal_t) 0 );

	result = fvde_test_tools_fvdemount_has_message(
	          "unable to close stdin" );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_free(
	          &fvdemount_mount_handle,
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

#endif /* defined( HAVE_LIBFUSE3 ) && ( FUSE_VERSION < 317 ) && defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) */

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

#if defined( FVDE_TEST_TOOLS_FVDEMOUNT )

	/* The test harness expects no output, the output of the tool and of failing
	 * tests is written to a file
	 */
	if( freopen(
	     "fvde_test_tools_fvdemount_stdout.log",
	     "w",
	     stdout ) == NULL )
	{
		return( EXIT_FAILURE );
	}
	if( fvde_test_synthetic_volume_write_file(
	     "fvde_test_tools_fvdemount.raw",
	     1,
	     0,
	     0 ) != 1 )
	{
		return( EXIT_FAILURE );
	}
	FVDE_TEST_RUN(
	 "fvdemount_main",
	 fvde_test_tools_fvdemount_main );

	FVDE_TEST_RUN(
	 "fvdemount_main_mount",
	 fvde_test_tools_fvdemount_main_mount );

	FVDE_TEST_RUN(
	 "fvdemount_main_physical_volume_failures",
	 fvde_test_tools_fvdemount_main_physical_volume_failures );

	FVDE_TEST_RUN(
	 "fvdemount_main_locked",
	 fvde_test_tools_fvdemount_main_locked );

#if defined( FVDE_TEST_RWLOCK_HOOKS )

	FVDE_TEST_RUN(
	 "fvdemount_main_lock_failures",
	 fvde_test_tools_fvdemount_main_lock_failures );

#endif /* defined( FVDE_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_FVDE_TEST_MEMORY )

	FVDE_TEST_RUN(
	 "fvdemount_main_memory_failures",
	 fvde_test_tools_fvdemount_main_memory_failures );

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	FVDE_TEST_RUN(
	 "fvdemount_signal_handler",
	 fvde_test_tools_fvdemount_signal_handler );

	(void) remove(
	        "fvde_test_tools_fvdemount.raw" );

#endif /* defined( FVDE_TEST_TOOLS_FVDEMOUNT ) */

	return( EXIT_SUCCESS );

#if defined( FVDE_TEST_TOOLS_FVDEMOUNT )

on_error:
	(void) remove(
	        "fvde_test_tools_fvdemount.raw" );

	(void) remove(
	        "fvde_test_tools_fvdemount_2.raw" );

	return( EXIT_FAILURE );

#endif
}
