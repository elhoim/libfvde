/*
 * Tools fvdewipekey functions test program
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

#include "fvde_test_libcaes.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../fvdetools/fvdetools_getopt.h"
#include "../fvdetools/fvdetools_signal.h"
#include "../fvdetools/wipekey_handle.h"

/* fvdewipekey.c is built with its main function renamed to fvdewipekey_main,
 * which is undone here for the main function of the test program
 */
#undef main
#undef wmain

extern wipekey_handle_t *fvdewipekey_wipekey_handle;
extern int fvdewipekey_abort;

void usage_fprint(
      FILE *stream );

void fvdewipekey_signal_handler(
      fvdetools_signal_t signal );

int fvdewipekey_main(
     int argc,
     char * const argv[] );

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

#define FVDE_TEST_TOOLS_FVDEWIPEKEY	1

/* Determines if the redirected stderr contains a message
 * Returns 1 if the message was found, 0 if not or -1 on error
 */
int fvde_test_tools_fvdewipekey_has_message(
     const char *message )
{
	char buffer[ 65536 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;

	(void) fflush(
	        stderr );

	file_stream = file_stream_open(
	               "fvde_test_tools_fvdewipekey.log",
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

/* Runs the fvdewipekey main function with stderr redirected to a file
 * Returns the exit status of the main function or -1 on error
 */
int fvde_test_tools_fvdewipekey_run(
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
	     "fvde_test_tools_fvdewipekey.log",
	     "w",
	     stderr ) == NULL )
	{
		return( -1 );
	}
	optind = 1;

	return( fvdewipekey_main(
	         argument_count,
	         argument_values ) );
}

/* Writes an encrypted EncryptedRoot.plist.wipekey file
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdewipekey_write_plist(
     void )
{
	const char *xml_plist = \
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
		"<plist version=\"1.0\">\n"
		"<dict>\n"
		"<key>CryptoUsers</key>\n"
		"<array/>\n"
		"</dict>\n"
		"</plist>\n";

	uint8_t key[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	uint8_t tweak_key[ 16 ]   = { 0 };
	uint8_t tweak_value[ 16 ] = { 0 };
	uint8_t encrypted_data[ 160 ];
	uint8_t plaintext_data[ 160 ];

	libcaes_tweaked_context_t *caes_context = NULL;
	libcerror_error_t *error                = NULL;
	FILE *file_stream                       = NULL;
	size_t write_count                      = 0;
	int result                              = 0;

	if( ( memory_set(
	       plaintext_data,
	       ' ',
	       160 ) == NULL )
	 || ( memory_copy(
	       plaintext_data,
	       xml_plist,
	       narrow_string_length(
	        xml_plist ) ) == NULL ) )
	{
		return( 0 );
	}
	result = libcaes_tweaked_context_initialize(
	          &caes_context,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcaes_tweaked_context_set_keys(
	          caes_context,
	          LIBCAES_CRYPT_MODE_ENCRYPT,
	          key,
	          128,
	          tweak_key,
	          128,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcaes_crypt_xts(
	          caes_context,
	          LIBCAES_CRYPT_MODE_ENCRYPT,
	          tweak_value,
	          16,
	          plaintext_data,
	          160,
	          encrypted_data,
	          160,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcaes_tweaked_context_free(
	          &caes_context,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = file_stream_open(
	               "fvde_test_tools_fvdewipekey.plist",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               encrypted_data,
	               160 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 160 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( caes_context != NULL )
	{
		libcaes_tweaked_context_free(
		 &caes_context,
		 NULL );
	}
	return( 0 );
}

/* Tests the usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdewipekey_usage_fprint(
     void )
{
	/* The function should return without printing anything
	 */
	usage_fprint(
	 NULL );

	return( 1 );
}

/* Tests the fvdewipekey main function with options and arguments
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdewipekey_main(
     void )
{
	struct
	{
		const char *arguments[ 5 ];

		int exit_status;

		/* A message expected on stderr or NULL
		 */
		const char *message;

	} test_values[ 9 ] = {
		{ { "fvdewipekey", "-h", NULL }, EXIT_SUCCESS, NULL },
		{ { "fvdewipekey", "-V", NULL }, EXIT_SUCCESS, NULL },
		{ { "fvdewipekey", "-Z", NULL }, EXIT_FAILURE, "Invalid argument: -Z" },
		{ { "fvdewipekey", NULL }, EXIT_FAILURE, "Missing name of the EncryptedRoot.plist.wipekey file." },
		{ { "fvdewipekey", "fvde_test_tools_fvdewipekey.plist", NULL }, EXIT_FAILURE, "Missing volume key data." },
		{ { "fvdewipekey", "fvde_test_tools_fvdewipekey.plist", "invalid", NULL }, EXIT_FAILURE, "Unable to set volume key data." },
		{ { "fvdewipekey", "fvde_test_tools_fvdewipekey_missing.plist", "000102030405060708090a0b0c0d0e0f", NULL }, EXIT_FAILURE, "Unable to open: fvde_test_tools_fvdewipekey_missing.plist." },
		{ { "fvdewipekey", "fvde_test_tools_fvdewipekey.plist", "ffffffffffffffffffffffffffffffff", NULL }, EXIT_FAILURE, "Unable to unlock EncryptedRoot.plist.wipekey." },
		{ { "fvdewipekey", "-v", "fvde_test_tools_fvdewipekey.plist", "000102030405060708090a0b0c0d0e0f", NULL }, EXIT_SUCCESS, NULL } };

	int result      = 0;
	int value_index = 0;

	for( value_index = 0;
	     value_index < 9;
	     value_index++ )
	{
		result = fvde_test_tools_fvdewipekey_run(
		          test_values[ value_index ].arguments );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 test_values[ value_index ].exit_status );

		if( test_values[ value_index ].message != NULL )
		{
			result = fvde_test_tools_fvdewipekey_has_message(
			          test_values[ value_index ].message );

			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	FVDE_TEST_ASSERT_IS_NULL(
	 "fvdewipekey_wipekey_handle",
	 fvdewipekey_wipekey_handle );

	return( 1 );

on_error:
	return( 0 );
}

/* Writes a file of the size filled with zero bytes
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdewipekey_write_zeros(
     const char *filename,
     size_t size )
{
	uint8_t data[ 160 ] = { 0 };

	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               size );

	if( ( file_stream_close(
	       file_stream ) != 0 )
	 || ( write_count != size ) )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the fvdewipekey main function with empty and cut off files
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdewipekey_main_damaged_file(
     void )
{
	const char *arguments[ 4 ] = {
		"fvdewipekey", "fvde_test_tools_fvdewipekey_damaged.plist", "000102030405060708090a0b0c0d0e0f", NULL };

	size_t file_sizes[ 2 ] = { 0, 10 };
	int file_size_index    = 0;
	int result             = 0;

	for( file_size_index = 0;
	     file_size_index < 2;
	     file_size_index++ )
	{
		result = fvde_test_tools_fvdewipekey_write_zeros(
		          "fvde_test_tools_fvdewipekey_damaged.plist",
		          file_sizes[ file_size_index ] );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fvde_test_tools_fvdewipekey_run(
		          arguments );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		result = fvde_test_tools_fvdewipekey_has_message(
		          "Unable to open" );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	}
	(void) remove(
	        "fvde_test_tools_fvdewipekey_damaged.plist" );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( HAVE_FVDE_TEST_MEMORY )

/* Tests the fvdewipekey main function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdewipekey_main_memory_failures(
     void )
{
	const char *arguments[ 4 ] = {
		"fvdewipekey", "fvde_test_tools_fvdewipekey.plist", "000102030405060708090a0b0c0d0e0f", NULL };

	int has_failed      = 0;
	int memory_function = 0;
	int result          = 0;
	int test_number     = 0;

	for( memory_function = 0;
	     memory_function < FVDE_TEST_MEMORY_NUMBER_OF_FUNCTIONS;
	     memory_function++ )
	{
		for( test_number = 0;
		     test_number < 8;
		     test_number++ )
		{
			fvde_test_memory_set_attempts_before_fail(
			 memory_function,
			 test_number );

			result = fvde_test_tools_fvdewipekey_run(
			          arguments );

			has_failed = fvde_test_memory_reset_attempts_before_fail(
			              memory_function );

			if( result != EXIT_SUCCESS )
			{
				FVDE_TEST_ASSERT_EQUAL_INT(
				 "has_failed",
				 has_failed,
				 1 );

				result = fvde_test_tools_fvdewipekey_has_message(
				          "Unable to" );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			FVDE_TEST_ASSERT_IS_NULL(
			 "fvdewipekey_wipekey_handle",
			 fvdewipekey_wipekey_handle );

			if( has_failed == 0 )
			{
				break;
			}
		}
	}
	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

/* Tests the fvdewipekey_signal_handler function
 * Since the signal handler closes stdin this must run after the other tests that use stdin
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdewipekey_signal_handler(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	if( freopen(
	     "fvde_test_tools_fvdewipekey.log",
	     "w",
	     stderr ) == NULL )
	{
		return( 0 );
	}
	fvdewipekey_abort = 0;

	fvdewipekey_signal_handler(
	 (fvdetools_signal_t) 0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "fvdewipekey_abort",
	 fvdewipekey_abort,
	 1 );

	/* Test with a wipekey handle, stdin is already closed
	 */
	result = wipekey_handle_initialize(
	          &fvdewipekey_wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fvdewipekey_signal_handler(
	 (fvdetools_signal_t) 0 );

	result = fvde_test_tools_fvdewipekey_has_message(
	          "unable to close stdin" );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = wipekey_handle_free(
	          &fvdewipekey_wipekey_handle,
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

/* Tests that the fvdewipekey main function prints the decrypted plist
 * Since stdout is redirected to a file this must be the last test
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_fvdewipekey_main_output(
     void )
{
	const char *arguments[ 4 ] = {
		"fvdewipekey", "fvde_test_tools_fvdewipekey.plist", "000102030405060708090a0b0c0d0e0f", NULL };

	char buffer[ 1024 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	if( freopen(
	     "fvde_test_tools_fvdewipekey_stdout.log",
	     "w",
	     stdout ) == NULL )
	{
		return( 0 );
	}
	result = fvde_test_tools_fvdewipekey_run(
	          arguments );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	(void) fflush(
	        stdout );

	file_stream = file_stream_open(
	               "fvde_test_tools_fvdewipekey_stdout.log",
	               FILE_STREAM_OPEN_READ );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              1023 );

	(void) file_stream_close(
	        file_stream );

	buffer[ read_count ] = 0;

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 narrow_string_search_string(
	  buffer,
	  "Decrypted EncryptedRoot.plist.wipekey:\n<?xml",
	  read_count ) );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 narrow_string_search_string(
	  buffer,
	  "<key>CryptoUsers</key>",
	  read_count ) );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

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

#if defined( FVDE_TEST_TOOLS_FVDEWIPEKEY )

	/* The test harness expects no output, the output of the tool and of failing
	 * tests is written to a file
	 */
	if( freopen(
	     "fvde_test_tools_fvdewipekey_stdout.log",
	     "w",
	     stdout ) == NULL )
	{
		return( EXIT_FAILURE );
	}
	if( fvde_test_tools_fvdewipekey_write_plist() != 1 )
	{
		return( EXIT_FAILURE );
	}
	FVDE_TEST_RUN(
	 "usage_fprint",
	 fvde_test_tools_fvdewipekey_usage_fprint );

	FVDE_TEST_RUN(
	 "fvdewipekey_main",
	 fvde_test_tools_fvdewipekey_main );

	FVDE_TEST_RUN(
	 "fvdewipekey_main_damaged_file",
	 fvde_test_tools_fvdewipekey_main_damaged_file );

#if defined( HAVE_FVDE_TEST_MEMORY )

	FVDE_TEST_RUN(
	 "fvdewipekey_main_memory_failures",
	 fvde_test_tools_fvdewipekey_main_memory_failures );

#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	FVDE_TEST_RUN(
	 "fvdewipekey_signal_handler",
	 fvde_test_tools_fvdewipekey_signal_handler );

	FVDE_TEST_RUN(
	 "fvdewipekey_main_output",
	 fvde_test_tools_fvdewipekey_main_output );

	(void) remove(
	        "fvde_test_tools_fvdewipekey.plist" );

#endif /* defined( FVDE_TEST_TOOLS_FVDEWIPEKEY ) */

	return( EXIT_SUCCESS );

#if defined( FVDE_TEST_TOOLS_FVDEWIPEKEY )

on_error:
	(void) remove(
	        "fvde_test_tools_fvdewipekey.plist" );

	return( EXIT_FAILURE );

#endif
}
