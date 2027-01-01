/*
 * Tools mount_fuse functions test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_function_hooks.h"
#include "fvde_test_libbfio.h"
#include "fvde_test_libcdata.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../fvdetools/mount_file_entry.h"
#include "../fvdetools/mount_file_system.h"
#include "../fvdetools/mount_fuse.h"
#include "../fvdetools/mount_handle.h"

#include "../libfvde/libfvde_io_handle.h"
#include "../libfvde/libfvde_logical_volume.h"
#include "../libfvde/libfvde_logical_volume_descriptor.h"
#include "../libfvde/libfvde_segment_descriptor.h"

mount_handle_t *fvdemount_mount_handle = NULL;

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && !defined( LIBFVDE_DLL_IMPORT )

#define FVDE_TEST_TOOLS_MOUNT_FUSE	1

/* The names of the directory entries passed to the filler function
 */
typedef struct fvde_test_directory fvde_test_directory_t;

struct fvde_test_directory
{
	/* The names
	 */
	char names[ 8 ][ 16 ];

	/* The number of entries
	 */
	int number_of_entries;

	/* The number of entries that fit
	 */
	int maximum_number_of_entries;
};

/* Adds a directory entry
 * Returns 0 if successful or 1 if the directory is full
 */
#if defined( HAVE_LIBFUSE3 )
int fvde_test_tools_mount_fuse_filler(
     void *buffer,
     const char *name,
     const mount_fuse_stat_t *stat_info FVDE_TEST_ATTRIBUTE_UNUSED,
     off_t offset FVDE_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags FVDE_TEST_ATTRIBUTE_UNUSED )
#else
int fvde_test_tools_mount_fuse_filler(
     void *buffer,
     const char *name,
     const mount_fuse_stat_t *stat_info FVDE_TEST_ATTRIBUTE_UNUSED,
     off_t offset FVDE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	fvde_test_directory_t *directory = NULL;
	size_t name_length               = 0;

	FVDE_TEST_UNREFERENCED_PARAMETER( stat_info )
	FVDE_TEST_UNREFERENCED_PARAMETER( offset )

#if defined( HAVE_LIBFUSE3 )
	FVDE_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	directory = (fvde_test_directory_t *) buffer;

	if( directory->number_of_entries >= directory->maximum_number_of_entries )
	{
		return( 1 );
	}
	name_length = narrow_string_length(
	               name );

	if( name_length > 15 )
	{
		name_length = 15;
	}
	(void) narrow_string_copy(
	        directory->names[ directory->number_of_entries ],
	        name,
	        name_length );

	directory->names[ directory->number_of_entries++ ][ name_length ] = 0;

	return( 0 );
}

/* Calls mount_fuse_readdir
 * Returns the result of mount_fuse_readdir
 */
int fvde_test_tools_mount_fuse_call_readdir(
     const char *path,
     fvde_test_directory_t *directory,
     struct fuse_file_info *file_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         directory,
	         &fvde_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         (enum fuse_readdir_flags) 0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         directory,
	         &fvde_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Calls mount_fuse_getattr
 * Returns the result of mount_fuse_getattr
 */
int fvde_test_tools_mount_fuse_call_getattr(
     const char *path,
     mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;
	fvde_test_directory_t directory;

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x8124,
	          1000000000,
	          2000000000,
	          3000000000LL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 1234 );

	FVDE_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) 0x8124 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 1 );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 2 );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 3 );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x41ed,
	          0,
	          0,
	          0,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0x8124,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0x8124,
	          0,
	          0,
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

	/* Test filldir
	 */
	directory.number_of_entries         = 0;
	directory.maximum_number_of_entries = 1;

	result = mount_fuse_filldir(
	          &directory,
	          &fvde_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          directory.names[ 0 ],
	          "name",
	          5 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The directory is full
	 */
	result = mount_fuse_filldir(
	          &directory,
	          &fvde_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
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

	result = mount_fuse_filldir(
	          &directory,
	          NULL,
	          "name",
	          &stat_info,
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

#if defined( HAVE_FVDE_TEST_MEMORY )

	fvde_test_memset_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          &directory,
	          &fvde_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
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

/* Tests the mount_fuse file system functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_mount_fuse_operations(
     void )
{
	mount_fuse_stat_t stat_info;
	struct fuse_file_info file_info;
	struct fuse_file_info root_file_info;
	fvde_test_directory_t directory;

	uint8_t volume_data[ 4096 ];
	char buffer[ 16 ];

	libbfio_handle_t *file_io_handle                               = NULL;
	libbfio_pool_t *file_io_pool                                   = NULL;
	libcerror_error_t *error                                       = NULL;
	libfvde_io_handle_t *io_handle                                 = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	libfvde_logical_volume_t *logical_volume                       = NULL;
	libfvde_segment_descriptor_t *segment_descriptor               = NULL;
	mount_file_system_t *file_system                               = NULL;
	void *memset_result                                            = NULL;
	int entry_index                                                = 0;
	int result                                                     = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int expected_result = 0;
	int has_failed      = 0;
	int test_number     = 0;
#endif

	/* Initialize test
	 */
	memset_result = memory_set(
	                 volume_data,
	                 0,
	                 4096 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	volume_data[ 1024 ] = (uint8_t) 'H';
	volume_data[ 1025 ] = (uint8_t) '+';

	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 &root_file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_info.flags      = O_RDONLY;
	root_file_info.flags = O_RDONLY;

	result = libfvde_io_handle_initialize(
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size       = 4096;
	io_handle->bytes_per_sector = 512;

	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	logical_volume_descriptor->size = 4096;

	result = libfvde_segment_descriptor_initialize(
	          &segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment_descriptor->number_of_blocks = 1;

	result = libcdata_array_append_entry(
	          logical_volume_descriptor->segment_descriptors,
	          &entry_index,
	          (intptr_t *) segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment_descriptor = NULL;

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          volume_data,
	          4096,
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

	file_io_handle = NULL;

	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          file_io_pool,
	          logical_volume_descriptor,
	          NULL,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_internal_logical_volume_open_read(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &fvdemount_mount_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          fvdemount_mount_handle,
	          _SYSTEM_STRING( "/fvde" ),
	          6,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_logical_volume(
	          fvdemount_mount_handle->file_system,
	          (intptr_t *) logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test getattr
	 */
	result = fvde_test_tools_mount_fuse_call_getattr(
	          "/",
	          &stat_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_EQUAL_UINT32(
	 "stat_info.st_mode",
	 (uint32_t) stat_info.st_mode,
	 (uint32_t) ( 0x4000 | 0555 ) );

	result = fvde_test_tools_mount_fuse_call_getattr(
	          "/fvde1",
	          &stat_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 4096 );

	result = fvde_test_tools_mount_fuse_call_getattr(
	          "/bogus",
	          &stat_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = fvde_test_tools_mount_fuse_call_getattr(
	          NULL,
	          &stat_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fvde_test_tools_mount_fuse_call_getattr(
	          "/",
	          NULL );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test open, read and release
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/fvde1",
	          NULL );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/fvde1",
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          "/bogus",
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_read(
	          "/fvde1",
	          buffer,
	          16,
	          0,
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/fvde1",
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_open(
	          "/fvde1",
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/fvde1",
	          buffer,
	          16,
	          1024,
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 16 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 0 ]",
	 (int) buffer[ 0 ],
	 (int) 'H' );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          16,
	          0,
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/fvde1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/fvde1",
	          buffer,
	          16,
	          0,
	          NULL );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/fvde1",
	          buffer,
	          16,
	          -1,
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/fvde1",
	          NULL );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/fvde1",
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Test opendir, readdir and releasedir
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/bogus",
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = fvde_test_tools_mount_fuse_call_readdir(
	          "/",
	          &directory,
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	directory.number_of_entries         = 0;
	directory.maximum_number_of_entries = 8;

	result = fvde_test_tools_mount_fuse_call_readdir(
	          "/",
	          &directory,
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 3 );

	result = narrow_string_compare(
	          directory.names[ 0 ],
	          ".",
	          2 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory.names[ 1 ],
	          "..",
	          3 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory.names[ 2 ],
	          "fvde1",
	          6 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test readdir with a directory that fits 0, 1 or 2 entries
	 */
	for( entry_index = 0;
	     entry_index < 3;
	     entry_index++ )
	{
		directory.number_of_entries         = 0;
		directory.maximum_number_of_entries = entry_index;

		result = fvde_test_tools_mount_fuse_call_readdir(
		          "/",
		          &directory,
		          &root_file_info );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	result = fvde_test_tools_mount_fuse_call_readdir(
	          NULL,
	          &directory,
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fvde_test_tools_mount_fuse_call_readdir(
	          "/",
	          &directory,
	          NULL );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

#if defined( HAVE_FVDE_TEST_MEMORY )

	/* Test readdir with failing malloc, the first allocation is not tested since
	 * its failure is reported with the value of errno
	 */
	has_failed = 1;

	for( test_number = 1;
	     has_failed != 0;
	     test_number++ )
	{
		directory.number_of_entries         = 0;
		directory.maximum_number_of_entries = 8;

		fvde_test_malloc_attempts_before_fail = test_number;

		result = fvde_test_tools_mount_fuse_call_readdir(
		          "/",
		          &directory,
		          &root_file_info );

		has_failed = (int) ( fvde_test_malloc_attempts_before_fail == -1 );

		fvde_test_malloc_attempts_before_fail = -1;

		expected_result = 0;

		if( has_failed != 0 )
		{
			expected_result = -EIO;
		}
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_result );
	}
	/* Test getattr with failing malloc
	 */
	has_failed = 1;

	for( test_number = 0;
	     has_failed != 0;
	     test_number++ )
	{
		fvde_test_malloc_attempts_before_fail = test_number;

		result = fvde_test_tools_mount_fuse_call_getattr(
		          "/fvde1",
		          &stat_info );

		has_failed = (int) ( fvde_test_malloc_attempts_before_fail == -1 );

		fvde_test_malloc_attempts_before_fail = -1;

		expected_result = 0;

		if( has_failed != 0 )
		{
			expected_result = -ENOENT;
		}
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_result );
	}
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	/* Test a logical volume of which the size is out of bounds
	 */
	( (libfvde_internal_logical_volume_t *) logical_volume )->volume_size = (size64_t) UINT64_MAX;

	result = fvde_test_tools_mount_fuse_call_getattr(
	          "/fvde1",
	          &stat_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	directory.number_of_entries = 0;

	result = fvde_test_tools_mount_fuse_call_readdir(
	          "/",
	          &directory,
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	( (libfvde_internal_logical_volume_t *) logical_volume )->volume_size = 4096;

	/* Test a file entry without a file system, the time values cannot be retrieved
	 */
	file_system = ( (mount_file_entry_t *) root_file_info.fh )->file_system;

	( (mount_file_entry_t *) root_file_info.fh )->file_system = NULL;

	directory.number_of_entries = 0;

	result = fvde_test_tools_mount_fuse_call_readdir(
	          "/",
	          &directory,
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	( (mount_file_entry_t *) root_file_info.fh )->file_system = file_system;

#if defined( FVDE_TEST_RWLOCK_HOOKS )

	/* Test getattr and readdir with a failing read lock of the logical volume
	 */
	fvde_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = fvde_test_tools_mount_fuse_call_getattr(
	          "/fvde1",
	          &stat_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	fvde_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	directory.number_of_entries = 0;

	result = fvde_test_tools_mount_fuse_call_readdir(
	          "/",
	          &directory,
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#endif /* defined( FVDE_TEST_RWLOCK_HOOKS ) */

	/* Test readdir of a logical volume directory entry
	 */
	result = mount_fuse_opendir(
	          "/fvde1",
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory.maximum_number_of_entries = 8;

	directory.number_of_entries = 0;

	result = fvde_test_tools_mount_fuse_call_readdir(
	          "/fvde1",
	          &directory,
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

#if defined( HAVE_FVDE_TEST_MEMORY )

	/* Test failing to allocate the parent file entry, the first allocation is not
	 * tested since its failure is reported with the value of errno
	 */
	has_failed = 1;

	for( test_number = 1;
	     has_failed != 0;
	     test_number++ )
	{
		directory.number_of_entries = 0;

		fvde_test_malloc_attempts_before_fail = test_number;

		result = fvde_test_tools_mount_fuse_call_readdir(
		          "/fvde1",
		          &directory,
		          &file_info );

		has_failed = (int) ( fvde_test_malloc_attempts_before_fail == -1 );

		fvde_test_malloc_attempts_before_fail = -1;

		expected_result = 0;

		if( has_failed != 0 )
		{
			expected_result = -EIO;
		}
		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_result );

	}
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          "/fvde1",
	          &file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test readdir with more than 99 logical volumes
	 */
	for( entry_index = 1;
	     entry_index < 100;
	     entry_index++ )
	{
		result = mount_file_system_append_logical_volume(
		          fvdemount_mount_handle->file_system,
		          NULL,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	}
	directory.number_of_entries = 0;

	result = fvde_test_tools_mount_fuse_call_readdir(
	          "/",
	          &directory,
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* The additional logical volumes are removed again
	 */
	result = libcdata_array_resize(
	          fvdemount_mount_handle->file_system->logical_volumes_array,
	          1,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_fuse_releasedir(
	          NULL,
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &root_file_info );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "root_file_info.fh",
	 (uint64_t) root_file_info.fh,
	 (uint64_t) 0 );

	/* Test destroy of a mount handle that was not opened
	 * The logical volumes are freed by destroy
	 */
	mount_fuse_destroy(
	 NULL );

	logical_volume = NULL;

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "fvdemount_mount_handle",
	 fvdemount_mount_handle );

	/* Clean up
	 */
	result = mount_handle_free(
	          &fvdemount_mount_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test destroy without a mount handle
	 */
	mount_fuse_destroy(
	 NULL );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_io_handle_free(
	          &io_handle,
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
	if( fvdemount_mount_handle != NULL )
	{
		mount_handle_free(
		 &fvdemount_mount_handle,
		 NULL );
	}
	if( logical_volume != NULL )
	{
		libfvde_logical_volume_free(
		 &logical_volume,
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
	if( segment_descriptor != NULL )
	{
		libfvde_segment_descriptor_free(
		 &segment_descriptor,
		 NULL );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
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

#endif /* defined( FVDE_TEST_TOOLS_MOUNT_FUSE ) */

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

#if defined( FVDE_TEST_TOOLS_MOUNT_FUSE )

	FVDE_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 fvde_test_tools_mount_fuse_set_stat_info );

	FVDE_TEST_RUN(
	 "mount_fuse_operations",
	 fvde_test_tools_mount_fuse_operations );

#endif /* defined( FVDE_TEST_TOOLS_MOUNT_FUSE ) */

	return( EXIT_SUCCESS );

#if defined( FVDE_TEST_TOOLS_MOUNT_FUSE )

on_error:
	return( EXIT_FAILURE );

#endif
}
