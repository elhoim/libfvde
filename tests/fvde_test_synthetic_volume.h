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

#if !defined( _FVDE_TEST_SYNTHETIC_VOLUME_H )
#define _FVDE_TEST_SYNTHETIC_VOLUME_H

#include <common.h>
#include <types.h>

#if defined( __cplusplus )
extern "C" {
#endif

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

int fvde_test_synthetic_volume_create_image(
     uint8_t **synthetic_image_data,
     int number_of_physical_volumes );

int fvde_test_synthetic_volume_set_second_physical_volume(
     uint8_t *image_data );

int fvde_test_synthetic_volume_write_file(
     const char *filename,
     int number_of_physical_volumes,
     int physical_volume_index,
     int is_locked );

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FVDE_TEST_SYNTHETIC_VOLUME_H ) */
