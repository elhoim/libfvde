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

#if !defined( _FVDE_TEST_FILE_IO_HANDLE_H )
#define _FVDE_TEST_FILE_IO_HANDLE_H

#include <common.h>
#include <types.h>

#include "fvde_test_libbfio.h"
#include "fvde_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* A file IO handle of which the functions can be made to fail
 */
typedef struct fvde_test_file_io_handle fvde_test_file_io_handle_t;

struct fvde_test_file_io_handle
{
	/* The data
	 */
	const uint8_t *data;

	/* The data size
	 */
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* Value to indicate the handle is open
	 */
	int is_open;

	/* Values to indicate a function should fail
	 */
	int fail_open;
	int fail_close;
	int fail_is_open;
	int fail_get_size;

	/* Value to indicate read should return less data than requested
	 */
	int short_read;
};

int fvde_test_file_io_handle_initialize(
     libbfio_handle_t **file_io_handle,
     fvde_test_file_io_handle_t *io_handle,
     libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FVDE_TEST_FILE_IO_HANDLE_H ) */
