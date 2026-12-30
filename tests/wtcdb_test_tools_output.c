/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "wtcdb_test_function_hooks.h"
#include "wtcdb_test_libcerror.h"
#include "wtcdb_test_macros.h"
#include "wtcdb_test_unused.h"

#include "../wtcdbtools/wtcdbtools_output.h"

/* Tests the wtcdbtools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

#if defined( HAVE_WTCDB_TEST_FUNCTION_HOOKS )
	int test_number          = 0;
#endif

	/* Test regular cases
	 */
	result = wtcdbtools_output_initialize(
	          _IONBF,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = wtcdbtools_output_initialize(
	          -1,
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

#if defined( HAVE_WTCDB_TEST_FUNCTION_HOOKS )

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		wtcdb_test_setvbuf_attempts_before_fail = test_number;

		result = wtcdbtools_output_initialize(
		          _IONBF,
		          &error );

		if( wtcdb_test_setvbuf_attempts_before_fail != -1 )
		{
			wtcdb_test_setvbuf_attempts_before_fail = -1;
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
#endif /* defined( HAVE_WTCDB_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the wtcdbtools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 */
	wtcdbtools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = file_stream_open(
	               "wtcdb_test_tools_output.log",
	               FILE_STREAM_OPEN_WRITE );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wtcdbtools_output_copyright_fprint(
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wtcdb_test_tools_output.log",
	               FILE_STREAM_OPEN_READ );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	WTCDB_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "wtcdb_test_tools_output.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "wtcdb_test_tools_output.log" );

	return( 0 );
}

/* Tests the wtcdbtools_output_version_fprint and wtcdbtools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 */
	wtcdbtools_output_version_fprint(
	 NULL,
	 "wtcdbtest" );

	wtcdbtools_output_version_fprint(
	 stdout,
	 NULL );

	wtcdbtools_output_version_detailed_fprint(
	 NULL,
	 "wtcdbtest" );

	wtcdbtools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = file_stream_open(
	               "wtcdb_test_tools_output.log",
	               FILE_STREAM_OPEN_WRITE );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wtcdbtools_output_version_fprint(
	 file_stream,
	 "wtcdbtest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wtcdb_test_tools_output.log",
	               FILE_STREAM_OPEN_READ );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	WTCDB_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "wtcdbtest",
	          9 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = file_stream_open(
	               "wtcdb_test_tools_output.log",
	               FILE_STREAM_OPEN_WRITE );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wtcdbtools_output_version_detailed_fprint(
	 file_stream,
	 "wtcdbtest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wtcdb_test_tools_output.log",
	               FILE_STREAM_OPEN_READ );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	WTCDB_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "wtcdbtest",
	          9 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "wtcdb_test_tools_output.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "wtcdb_test_tools_output.log" );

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
	 "wtcdbtools_output_initialize",
	 wtcdb_test_tools_output_initialize );

	WTCDB_TEST_RUN(
	 "wtcdbtools_output_copyright_fprint",
	 wtcdb_test_tools_output_copyright_fprint );

	WTCDB_TEST_RUN(
	 "wtcdbtools_output_version_fprint",
	 wtcdb_test_tools_output_version_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
