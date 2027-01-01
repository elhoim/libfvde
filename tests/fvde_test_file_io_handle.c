/*
 * File IO handle that can be made to fail for testing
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
#include <types.h>

#include "fvde_test_file_io_handle.h"
#include "fvde_test_libbfio.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_unused.h"

/* Opens the IO handle
 * Returns 1 if successful or -1 on error
 */
int fvde_test_file_io_handle_open(
     fvde_test_file_io_handle_t *io_handle,
     int access_flags FVDE_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( access_flags )

	if( io_handle->fail_open != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "unable to open." );

		return( -1 );
	}
	io_handle->offset  = 0;
	io_handle->is_open = 1;

	return( 1 );
}

/* Closes the IO handle
 * Returns 0 if successful or -1 on error
 */
int fvde_test_file_io_handle_close(
     fvde_test_file_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	io_handle->is_open = 0;

	if( io_handle->fail_close != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "unable to close." );

		return( -1 );
	}
	return( 0 );
}

/* Reads data from the IO handle
 * Returns the number of bytes read if successful or -1 on error
 */
ssize_t fvde_test_file_io_handle_read(
         fvde_test_file_io_handle_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error FVDE_TEST_ATTRIBUTE_UNUSED )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->offset >= (off64_t) io_handle->data_size )
	{
		return( 0 );
	}
	if( size > ( io_handle->data_size - (size_t) io_handle->offset ) )
	{
		size = io_handle->data_size - (size_t) io_handle->offset;
	}
	if( memory_copy(
	     buffer,
	     &( io_handle->data[ io_handle->offset ] ),
	     size ) == NULL )
	{
		return( -1 );
	}
	if( ( io_handle->short_read != 0 )
	 && ( size > 1 ) )
	{
		size /= 2;

		io_handle->offset = (off64_t) io_handle->data_size;
	}
	else
	{
		io_handle->offset += (off64_t) size;
	}
	return( (ssize_t) size );
}

/* Seeks an offset within the IO handle
 * Returns the offset if successful or -1 on error
 */
off64_t fvde_test_file_io_handle_seek_offset(
         fvde_test_file_io_handle_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error FVDE_TEST_ATTRIBUTE_UNUSED )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( error )

	if( whence == SEEK_CUR )
	{
		offset += io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += (off64_t) io_handle->data_size;
	}
	io_handle->offset = offset;

	return( offset );
}

/* Determines if the IO handle is open
 * Returns 1 if open, 0 if not or -1 on error
 */
int fvde_test_file_io_handle_is_open(
     fvde_test_file_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	if( io_handle->fail_is_open != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "unable to determine if open." );

		return( -1 );
	}
	return( io_handle->is_open );
}

/* Retrieves the size
 * Returns 1 if successful or -1 on error
 */
int fvde_test_file_io_handle_get_size(
     fvde_test_file_io_handle_t *io_handle,
     size64_t *size,
     libcerror_error_t **error )
{
	if( io_handle->fail_get_size != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "unable to retrieve size." );

		return( -1 );
	}
	*size = (size64_t) io_handle->data_size;

	return( 1 );
}

/* Creates a file IO handle that uses the test IO handle
 * Returns 1 if successful or -1 on error
 */
int fvde_test_file_io_handle_initialize(
     libbfio_handle_t **file_io_handle,
     fvde_test_file_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	return( libbfio_handle_initialize(
	         file_io_handle,
	         (intptr_t *) io_handle,
	         NULL,
	         NULL,
	         (int (*)(intptr_t *, int, libcerror_error_t **)) fvde_test_file_io_handle_open,
	         (int (*)(intptr_t *, libcerror_error_t **)) fvde_test_file_io_handle_close,
	         (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) fvde_test_file_io_handle_read,
	         NULL,
	         (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) fvde_test_file_io_handle_seek_offset,
	         NULL,
	         (int (*)(intptr_t *, libcerror_error_t **)) fvde_test_file_io_handle_is_open,
	         (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) fvde_test_file_io_handle_get_size,
	         0,
	         error ) );
}
