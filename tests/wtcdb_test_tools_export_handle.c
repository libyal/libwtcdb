/*
 * Tools export_handle type test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( WINAPI )
#include <windows.h>
#endif

#include "wtcdb_test_libcerror.h"
#include "wtcdb_test_macros.h"
#include "wtcdb_test_memory.h"
#include "wtcdb_test_unused.h"

#include "../wtcdbtools/export_handle.h"
#include "../wtcdbtools/log_handle.h"

/* Minimal cache file (file header and 1 cache entry)
 */
static const uint8_t wtcdb_test_tools_export_handle_cache_file_data[ 112 ] = {
	0x43, 0x4d, 0x4d, 0x4d, 0x14, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00,
	0x70, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x43, 0x4d, 0x4d, 0x4d, 0x58, 0x00, 0x00, 0x00,
	0x16, 0xd7, 0xf9, 0x93, 0xb2, 0x27, 0x26, 0xd5, 0x6c, 0x00, 0x6e, 0x00, 0x6b, 0x00, 0x00, 0x00,
	0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x74, 0xf9, 0xe6, 0x9c, 0x7c, 0x32, 0x07, 0xf0, 0x35, 0x00, 0x33, 0x00,
	0x36, 0x00, 0x31, 0x00, 0x38, 0x00, 0x64, 0x00, 0x61, 0x00, 0x38, 0x00, 0x32, 0x00, 0x62, 0x00,
	0x65, 0x00, 0x64, 0x00, 0x37, 0x00, 0x38, 0x00, 0x66, 0x00, 0x62, 0x00 };

/* Minimal cache file with 0 entries
 */
static const uint8_t wtcdb_test_tools_export_handle_empty_cache_file_data[ 24 ] = {
	0x43, 0x4d, 0x4d, 0x4d, 0x14, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00,
	0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Writes a binary test fixture to a file
 * Returns 1 if successful or 0 on error
 */
static int wtcdb_test_tools_export_handle_write_file(
            const char *filename,
            const uint8_t *data,
            size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	if( write_count != data_size )
	{
		return( 0 );
	}
	return( 1 );
}

/* Removes an empty directory
 */
static void wtcdb_test_tools_export_handle_remove_directory(
             const char *path )
{
#if defined( WINAPI )
	RemoveDirectoryA(
	 path );
#else
	remove(
	 path );
#endif
}

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_WTCDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
	          NULL,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WTCDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test export_handle_initialize with malloc failing
		 */
		wtcdb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( wtcdb_test_malloc_attempts_before_fail != -1 )
		{
			wtcdb_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
				 NULL );
			}
		}
		else
		{
			WTCDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			WTCDB_TEST_ASSERT_IS_NULL(
			 "export_handle",
			 export_handle );

			WTCDB_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test export_handle_initialize with memset failing
		 */
		wtcdb_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( wtcdb_test_memset_attempts_before_fail != -1 )
		{
			wtcdb_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
				 NULL );
			}
		}
		else
		{
			WTCDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			WTCDB_TEST_ASSERT_IS_NULL(
			 "export_handle",
			 export_handle );

			WTCDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_WTCDB_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_export_handle_free(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_free(
	          NULL,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test free without an initialized handle
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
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

/* Tests the export_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_export_handle_signal_abort(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_signal_abort(
	          NULL,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_export_path function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_export_handle_set_export_path(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	system_character_t *export_path = NULL;
	size_t export_path_size         = 0;
	int result                      = 0;

#if defined( HAVE_WTCDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memcpy_fail_tests = 2;
	int test_number                 = 0;
#endif

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test_base" ),
	          9,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	WTCDB_TEST_ASSERT_EQUAL_SIZE(
	 "export_path_size",
	 export_path_size,
	 (size_t) 17 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test replacing an existing export path
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "other" ),
	          5,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_SIZE(
	 "export_path_size",
	 export_path_size,
	 (size_t) 13 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 export_path );

	export_path      = NULL;
	export_path_size = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_path(
	          NULL,
	          _SYSTEM_STRING( "test_base" ),
	          9,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          NULL,
	          9,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test_base" ),
	          (size_t) SSIZE_MAX + 1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test_base" ),
	          9,
	          NULL,
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test_base" ),
	          9,
	          _SYSTEM_STRING( ".export" ),
	          (size_t) SSIZE_MAX + 1,
	          &export_path,
	          &export_path_size,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test_base" ),
	          9,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          NULL,
	          &export_path_size,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test_base" ),
	          9,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          NULL,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WTCDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		wtcdb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_set_export_path(
		          export_handle,
		          _SYSTEM_STRING( "test_base" ),
		          9,
		          _SYSTEM_STRING( ".export" ),
		          7,
		          &export_path,
		          &export_path_size,
		          &error );

		if( wtcdb_test_malloc_attempts_before_fail != -1 )
		{
			wtcdb_test_malloc_attempts_before_fail = -1;

			if( export_path != NULL )
			{
				memory_free(
				 export_path );

				export_path      = NULL;
				export_path_size = 0;
			}
		}
		else
		{
			WTCDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			WTCDB_TEST_ASSERT_IS_NULL(
			 "export_path",
			 export_path );

			WTCDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		wtcdb_test_memcpy_attempts_before_fail = test_number;

		result = export_handle_set_export_path(
		          export_handle,
		          _SYSTEM_STRING( "test_base" ),
		          9,
		          _SYSTEM_STRING( ".export" ),
		          7,
		          &export_path,
		          &export_path_size,
		          &error );

		if( wtcdb_test_memcpy_attempts_before_fail != -1 )
		{
			wtcdb_test_memcpy_attempts_before_fail = -1;

			if( export_path != NULL )
			{
				memory_free(
				 export_path );

				export_path      = NULL;
				export_path_size = 0;
			}
		}
		else
		{
			WTCDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			WTCDB_TEST_ASSERT_IS_NULL(
			 "export_path",
			 export_path );

			WTCDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_WTCDB_TEST_MEMORY ) */

	result = export_handle_free(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_path != NULL )
	{
		memory_free(
		 export_path );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_target_path and export_handle_create_items_export_path functions
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_export_handle_set_target_path(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_WTCDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memcpy_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = export_handle_set_target_path(
	          NULL,
	          _SYSTEM_STRING( "wtcdb_test_export_target" ),
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_create_items_export_path(
	          NULL,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_target_path(
	          export_handle,
	          NULL,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test create_items_export_path without target_path set
	 */
	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "" ),
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "wtcdb_test_export_target1" ),
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Replace existing target path
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "wtcdb_test_export_target" ),
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "wtcdb_test_export_target.export" );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test when the items export path already exists
	 */
	result = wtcdb_test_tools_export_handle_write_file(
	          "wtcdb_test_export_target.export",
	          wtcdb_test_tools_export_handle_empty_cache_file_data,
	          24 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "wtcdb_test_export_target.export" );

#if defined( HAVE_WTCDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		wtcdb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_set_target_path(
		          export_handle,
		          _SYSTEM_STRING( "wtcdb_test_export_target" ),
		          &error );

		if( wtcdb_test_malloc_attempts_before_fail != -1 )
		{
			wtcdb_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			WTCDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			WTCDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		wtcdb_test_memcpy_attempts_before_fail = test_number;

		result = export_handle_set_target_path(
		          export_handle,
		          _SYSTEM_STRING( "wtcdb_test_export_target" ),
		          &error );

		if( wtcdb_test_memcpy_attempts_before_fail != -1 )
		{
			wtcdb_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			WTCDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			WTCDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_WTCDB_TEST_MEMORY ) */

	result = export_handle_free(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	remove(
	 "wtcdb_test_export_target.export" );

	return( 0 );
}

/* Tests the export_handle_open, export_handle_close and export_handle_export_file functions
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_export_handle_export_file(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	libwtcdb_file_t *saved_file    = NULL;
	log_handle_t *log_handle       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_open(
	          NULL,
	          _SYSTEM_STRING( "wtcdb_test_export_cache.db" ),
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_close(
	          NULL,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_export_file(
	          NULL,
	          NULL,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "wtcdb_test_export_nonexistent.db" ),
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_close(
	          export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test export_file with input_file set to NULL
	 */
	saved_file                = export_handle->input_file;
	export_handle->input_file = NULL;

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	export_handle->input_file = saved_file;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test exporting a cache file with 0 items
	 */
	result = wtcdb_test_tools_export_handle_write_file(
	          "wtcdb_test_export_empty.db",
	          wtcdb_test_tools_export_handle_empty_cache_file_data,
	          24 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "wtcdb_test_export_empty.db" ),
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_close(
	          export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test exporting a cache file with 1 item
	 */
	wtcdb_test_tools_export_handle_remove_directory(
	 "wtcdb_test_export_dir.export" );

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "wtcdb_test_export_dir" ),
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdb_test_tools_export_handle_write_file(
	          "wtcdb_test_export_cache.db",
	          wtcdb_test_tools_export_handle_cache_file_data,
	          112 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "wtcdb_test_export_cache.db" ),
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test exporting again when export directory already exists
	 */
	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	wtcdb_test_tools_export_handle_remove_directory(
	 "wtcdb_test_export_dir.export" );

#if defined( HAVE_WTCDB_TEST_MEMORY )
	/* Test export_file with malloc failing when retrieving item
	 */
	wtcdb_test_malloc_attempts_before_fail = 0;

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	if( wtcdb_test_malloc_attempts_before_fail != -1 )
	{
		wtcdb_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		WTCDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		WTCDB_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	wtcdb_test_tools_export_handle_remove_directory(
	 "wtcdb_test_export_dir.export" );
#endif /* defined( HAVE_WTCDB_TEST_MEMORY ) */

	result = export_handle_close(
	          export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "wtcdb_test_export_empty.db" );
	remove(
	 "wtcdb_test_export_cache.db" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	wtcdb_test_tools_export_handle_remove_directory(
	 "wtcdb_test_export_dir.export" );
	remove(
	 "wtcdb_test_export_empty.db" );
	remove(
	 "wtcdb_test_export_cache.db" );

	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc WTCDB_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] WTCDB_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc WTCDB_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] WTCDB_TEST_ATTRIBUTE_UNUSED )
#endif
{
	WTCDB_TEST_UNREFERENCED_PARAMETER( argc )
	WTCDB_TEST_UNREFERENCED_PARAMETER( argv )

	WTCDB_TEST_RUN(
	 "export_handle_initialize",
	 wtcdb_test_tools_export_handle_initialize );

	WTCDB_TEST_RUN(
	 "export_handle_free",
	 wtcdb_test_tools_export_handle_free );

	WTCDB_TEST_RUN(
	 "export_handle_signal_abort",
	 wtcdb_test_tools_export_handle_signal_abort );

	WTCDB_TEST_RUN(
	 "export_handle_set_export_path",
	 wtcdb_test_tools_export_handle_set_export_path );

	WTCDB_TEST_RUN(
	 "export_handle_set_target_path",
	 wtcdb_test_tools_export_handle_set_target_path );

	WTCDB_TEST_RUN(
	 "export_handle_export_file",
	 wtcdb_test_tools_export_handle_export_file );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
