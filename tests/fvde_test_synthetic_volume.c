/*
 * Synthetic CoreStorage volume for testing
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_libcaes.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_synthetic_volume.h"

#include "../libfvde/libfvde_checksum.h"

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Helper to pack and encrypt an 8192-byte metadata block into a synthetic volume buffer
 * Returns 1 if successful or 0 if not
 */
static int fvde_test_synthetic_volume_pack_encrypted_block(
     uint8_t *encrypted_buffer,
     uint64_t block_number,
     uint16_t block_type,
     const uint8_t *payload_data,
     size_t payload_data_size,
     libcaes_tweaked_context_t *caes_context )
{
	uint8_t plain_block[ 8192 ];
	uint8_t tweak_value[ 16 ];

	libcerror_error_t *error = NULL;
	void *memcpy_result      = NULL;
	void *memset_result      = NULL;
	uint32_t checksum        = 0;
	int result               = 0;

	memset_result = memory_set(
	                 plain_block,
	                 0,
	                 8192 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint32_little_endian(
	 &( plain_block[ 4 ] ),
	 0xffffffffUL );

	byte_stream_copy_from_uint16_little_endian(
	 &( plain_block[ 8 ] ),
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 &( plain_block[ 10 ] ),
	 block_type );

	byte_stream_copy_from_uint64_little_endian(
	 &( plain_block[ 16 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( plain_block[ 24 ] ),
	 block_number );

	byte_stream_copy_from_uint32_little_endian(
	 &( plain_block[ 48 ] ),
	 8192 );

	if( ( payload_data != NULL )
	 && ( payload_data_size > 0 ) )
	{
		memcpy_result = memory_copy(
		                 &( plain_block[ 64 ] ),
		                 payload_data,
		                 payload_data_size );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "memcpy_result",
		 memcpy_result );
	}
	result = libfvde_checksum_calculate_weak_crc32(
	          &checksum,
	          &( plain_block[ 8 ] ),
	          8192 - 8,
	          0xffffffffUL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 plain_block,
	 checksum );

	memset_result = memory_set(
	                 tweak_value,
	                 0,
	                 16 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint64_little_endian(
	 tweak_value,
	 block_number );

	result = libcaes_crypt_xts(
	          caes_context,
	          LIBCAES_CRYPT_MODE_ENCRYPT,
	          tweak_value,
	          16,
	          plain_block,
	          8192,
	          &( encrypted_buffer[ block_number * 8192 ] ),
	          8192,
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

/* Creates a 64 KiB synthetic CoreStorage image with 1 logical volume of 4096 bytes
 * The volume group metadata lists 0, 1 or 2 physical volumes
 * Returns 1 if successful or 0 if not
 */
int fvde_test_synthetic_volume_create_image(
     uint8_t **synthetic_image_data,
     int number_of_physical_volumes )
{
	uint8_t volume_header_template[ 512 ] = {
		0xd5, 0x5d, 0x8a, 0x33, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x10, 0x00, 0xff, 0xff, 0xff, 0xff,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x60, 0x9f, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0x53, 0x01, 0x00, 0x00, 0x00, 0x04, 0x00,
		0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x01, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf5, 0xf1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0xf5, 0xf5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
		0xf1, 0xff, 0xfc, 0x35, 0x19, 0x5f, 0x55, 0x17, 0x28, 0xc6, 0x2f, 0x20, 0x8a, 0xd2, 0xdf, 0xd9,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x22, 0xc4, 0xd8, 0xf2, 0x2b, 0x3a, 0x4c, 0x37, 0x85, 0xcb, 0xbf, 0x1a, 0x8b, 0x9b, 0x4c, 0x6e,
		0xac, 0xc5, 0x34, 0x57, 0x40, 0xd1, 0x41, 0x7c, 0x95, 0x8a, 0xdc, 0x6a, 0x04, 0xcf, 0xcb, 0xbb,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	const char *vg_plists[ 3 ]                   = {
		"<dict>"
		"<key>com.apple.corestorage.lvg.uuid</key>"
		"<string>ACC53457-40D1-417C-958A-DC6A04CFCBBB</string>"
		"<key>com.apple.corestorage.lvg.name</key>"
		"<string>Macintosh HD</string>"
		"<key>com.apple.corestorage.lvg.physicalVolumes</key>"
		"<array></array>"
		"</dict>",
		"<dict>"
		"<key>com.apple.corestorage.lvg.uuid</key>"
		"<string>ACC53457-40D1-417C-958A-DC6A04CFCBBB</string>"
		"<key>com.apple.corestorage.lvg.name</key>"
		"<string>Macintosh HD</string>"
		"<key>com.apple.corestorage.lvg.physicalVolumes</key>"
		"<array><string>22C4D8F2-2B3A-4C37-85CB-BF1A8B9B4C6E</string></array>"
		"</dict>",
		"<dict>"
		"<key>com.apple.corestorage.lvg.uuid</key>"
		"<string>ACC53457-40D1-417C-958A-DC6A04CFCBBB</string>"
		"<key>com.apple.corestorage.lvg.name</key>"
		"<string>Macintosh HD</string>"
		"<key>com.apple.corestorage.lvg.physicalVolumes</key>"
		"<array><string>22C4D8F2-2B3A-4C37-85CB-BF1A8B9B4C6E</string>"
		"<string>11111111-2222-3333-4444-555555555555</string></array>"
		"</dict>" };
	const char *lv_plist                         =
		"<dict>"
		"<key>com.apple.corestorage.lv.familyUUID</key>"
		"<string>0882C424-AA13-4B4C-B384-3959C4559B67</string>"
		"<key>com.apple.corestorage.lv.name</key>"
		"<string>test_lv</string>"
		"<key>com.apple.corestorage.lv.size</key>"
		"<integer size=\"64\">0x1000</integer>"
		"<key>com.apple.corestorage.lv.uuid</key>"
		"<string>857C638E-FFE3-49C4-8A0E-913290941BB4</string>"
		"</dict>";
	uint8_t block_0x0105[ 32 ];
	uint8_t block_0x001a[ 512 ];
	uint8_t block_0x0305[ 64 ];

	libcaes_tweaked_context_t *caes_context = NULL;
	libcerror_error_t *error                = NULL;
	uint8_t *image_data                     = NULL;
	void *memcpy_result                     = NULL;
	void *memset_result                     = NULL;
	size_t lv_plist_size                    = 0;
	size_t vg_plist_size                    = 0;
	uint32_t checksum                       = 0;
	int result                              = 0;

	/* Allocate 64 KB synthetic CoreStorage image
	 */
	image_data = (uint8_t *) memory_allocate(
	                          65536 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "image_data",
	 image_data );

	memset_result = memory_set(
	                 image_data,
	                 0,
	                 65536 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* 1. Volume header at offset 0 (512 bytes)
	 */
	memcpy_result = memory_copy(
	                 image_data,
	                 volume_header_template,
	                 512 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 64 ] ),
	 (uint64_t) 65536 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 100 ] ),
	 8192 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 104 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 112 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 120 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 128 ] ),
	 (uint64_t) 1 );

	result = libfvde_checksum_calculate_weak_crc32(
	          &checksum,
	          &( image_data[ 8 ] ),
	          512 - 8,
	          0xffffffffUL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 image_data,
	 checksum );

	/* 2. Metadata block (type 0x0011) at block 1 (offset 4096, size 8192)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 + 4 ] ),
	 0xffffffffUL );

	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 4096 + 8 ] ),
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 4096 + 10 ] ),
	 0x0011 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4096 + 16 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 + 48 ] ),
	 8192 );

	/* Type 0x0011 payload starts at offset 4096 + 64
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 + 64 ] ),
	 8192 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 + 64 + 156 ] ),
	 320 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 + 64 + 160 ] ),
	 384 );

	/* Volume groups descriptor at 320 - 64 = 256 inside payload:
	 * encrypted_metadata_size = 6 blocks (24576 bytes = 3 * 8192)
	 * encrypted_metadata1_offset = block 4 (offset 16384), volume index 0
	 * encrypted_metadata2_offset = block 4 (offset 16384), volume index 0
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4096 + 64 + 256 + 8 ] ),
	 (uint64_t) 6 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4096 + 64 + 256 + 32 ] ),
	 (uint64_t) 4 );

	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 4096 + 64 + 256 + 40 ] ),
	 (uint64_t) 4 );

	vg_plist_size = narrow_string_length(
	                 vg_plists[ number_of_physical_volumes ] ) + 1;

	memcpy_result = memory_copy(
	                 &( image_data[ 4096 + 64 + 320 ] ),
	                 vg_plists[ number_of_physical_volumes ],
	                 vg_plist_size );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libfvde_checksum_calculate_weak_crc32(
	          &checksum,
	          &( image_data[ 4096 + 8 ] ),
	          8192 - 8,
	          0xffffffffUL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 4096 ] ),
	 checksum );

	/* 3. Encrypted metadata (3 blocks * 8192 = 24576 bytes) at offset 16384
	 * Encrypted with AES-128-XTS using key = volume_header->key_data (offset 176)
	 * and tweak_key = volume_header->physical_volume_identifier (offset 304)
	 */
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
	          &( image_data[ 176 ] ),
	          128,
	          &( image_data[ 304 ] ),
	          128,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Block 0: type 0x0105 (1 LV descriptor, object_identifier = 10)
	 */
	memset_result = memory_set(
	                 block_0x0105,
	                 0,
	                 32 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_0x0105[ 0 ] ),
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( block_0x0105[ 8 ] ),
	 (uint64_t) 10 );

	result = fvde_test_synthetic_volume_pack_encrypted_block(
	          &( image_data[ 16384 ] ),
	          0,
	          0x0105,
	          block_0x0105,
	          32,
	          caes_context );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Block 1: type 0x001a (LV metadata plist for object_identifier = 10)
	 */
	memset_result = memory_set(
	                 block_0x001a,
	                 0,
	                 512 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	lv_plist_size = narrow_string_length(
	                 lv_plist ) + 1;

	byte_stream_copy_from_uint64_little_endian(
	 &( block_0x001a[ 0 ] ),
	 (uint64_t) 10 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_0x001a[ 56 ] ),
	 (uint32_t) lv_plist_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_0x001a[ 60 ] ),
	 (uint32_t) lv_plist_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_0x001a[ 64 ] ),
	 184 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_0x001a[ 68 ] ),
	 (uint32_t) lv_plist_size );

	memcpy_result = memory_copy(
	                 &( block_0x001a[ 120 ] ),
	                 lv_plist,
	                 lv_plist_size );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = fvde_test_synthetic_volume_pack_encrypted_block(
	          &( image_data[ 16384 ] ),
	          1,
	          0x001a,
	          block_0x001a,
	          512,
	          caes_context );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Block 2: type 0x0305 (1 segment: logical block 0 -> physical block 12, 1 block)
	 */
	memset_result = memory_set(
	                 block_0x0305,
	                 0,
	                 64 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_0x0305[ 0 ] ),
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( block_0x0305[ 8 + 8 ] ),
	 (uint64_t) 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_0x0305[ 8 + 16 ] ),
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( block_0x0305[ 8 + 32 ] ),
	 (uint64_t) 12 );

	result = fvde_test_synthetic_volume_pack_encrypted_block(
	          &( image_data[ 16384 ] ),
	          2,
	          0x0305,
	          block_0x0305,
	          64,
	          caes_context );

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

	/* 4. Unencrypted HFS+ volume header at block 12 (offset 49152) + 1024
	 */
	image_data[ 49152 + 1024 ] = (uint8_t) 'H';
	image_data[ 49152 + 1025 ] = (uint8_t) '+';

	*synthetic_image_data = image_data;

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
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( 0 );
}

/* Changes a synthetic CoreStorage image into that of the second physical volume
 * Returns 1 if successful or 0 if not
 */
int fvde_test_synthetic_volume_set_second_physical_volume(
     uint8_t *image_data )
{
	uint8_t identifier[ 16 ] = {
		0x11, 0x11, 0x11, 0x11, 0x22, 0x22, 0x33, 0x33, 0x44, 0x44, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55 };

	libcerror_error_t *error = NULL;
	uint32_t checksum        = 0;

	if( memory_copy(
	     &( image_data[ 304 ] ),
	     identifier,
	     16 ) == NULL )
	{
		return( 0 );
	}
	if( libfvde_checksum_calculate_weak_crc32(
	     &checksum,
	     &( image_data[ 8 ] ),
	     512 - 8,
	     0xffffffffUL,
	     &error ) != 1 )
	{
		libcerror_error_free(
		 &error );

		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 image_data,
	 checksum );

	return( 1 );
}

/* Writes a synthetic CoreStorage image of a physical volume to a file
 * A locked volume has a logical volume without a recognized file system signature
 * Returns 1 if successful or 0 if not
 */
int fvde_test_synthetic_volume_write_file(
     const char *filename,
     int number_of_physical_volumes,
     int physical_volume_index,
     int is_locked )
{
	FILE *file_stream   = NULL;
	uint8_t *image_data = NULL;
	size_t write_count  = 0;
	int result          = 0;

	if( fvde_test_synthetic_volume_create_image(
	     &image_data,
	     number_of_physical_volumes ) != 1 )
	{
		return( 0 );
	}
	if( is_locked != 0 )
	{
		image_data[ 49152 + 1024 ] = (uint8_t) 'X';
	}
	if( ( physical_volume_index == 0 )
	 || ( fvde_test_synthetic_volume_set_second_physical_volume(
	       image_data ) == 1 ) )
	{
		file_stream = file_stream_open(
		               filename,
		               FILE_STREAM_BINARY_OPEN_WRITE );
	}
	if( file_stream != NULL )
	{
		write_count = file_stream_write(
		               file_stream,
		               image_data,
		               65536 );

		if( ( file_stream_close(
		       file_stream ) == 0 )
		 && ( write_count == 65536 ) )
		{
			result = 1;
		}
	}
	memory_free(
	 image_data );

	return( result );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */
