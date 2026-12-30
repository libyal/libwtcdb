/*
 * Tools getopt functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "wtcdb_test_macros.h"
#include "wtcdb_test_unused.h"

#include "../wtcdbtools/wtcdbtools_getopt.h"

static const wtcdbtools_option_t wtcdb_test_tools_getopt_options1[] = {
	{ 'l', "logfile", "logs information about the exported items" },
	{ 'h', NULL, "shows this help" },
	{ 'x', "ignored", NULL },
	{ 0, "source", "the source file" }
};

static const wtcdbtools_option_t wtcdb_test_tools_getopt_options2[] = {
	{ 'a', "alpha_long_option_name", "The alpha option with a very long help description that wraps over multiple lines in usage output" },
	{ 'd', "delta_long_option_name", "The delta option" },
	{ 'e', "echo_long_option_name", "The echo option" },
	{ 'f', "foxtrot_long_option_name", "The foxtrot option" },
	{ 'g', "golf_long_option_name", "The golf option" },
	{ 'h', NULL, "Shows this help" },
	{ 'v', NULL, "Verbose output" },
	{ 'V', NULL, "Print version" },
	{ 0, "source_file_with_a_very_long_positional_argument_name_to_trigger_wrapping", "The source file to process" }
};

/* Tests the wtcdbtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = wtcdbtools_getopt_get_options_string(
	          wtcdb_test_tools_getopt_options1,
	          4,
	          options_string,
	          16 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	WTCDB_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "l:h" ),
	          3 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = wtcdbtools_getopt_get_options_string(
	          wtcdb_test_tools_getopt_options1,
	          0,
	          options_string,
	          16 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = wtcdbtools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = wtcdbtools_getopt_get_options_string(
	          wtcdb_test_tools_getopt_options1,
	          4,
	          NULL,
	          16 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = wtcdbtools_getopt_get_options_string(
	          wtcdb_test_tools_getopt_options1,
	          4,
	          options_string,
	          0 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = wtcdbtools_getopt_get_options_string(
	          wtcdb_test_tools_getopt_options1,
	          4,
	          options_string,
	          1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = wtcdbtools_getopt_get_options_string(
	          wtcdb_test_tools_getopt_options1,
	          4,
	          options_string,
	          2 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = wtcdbtools_getopt_get_options_string(
	          wtcdb_test_tools_getopt_options1,
	          4,
	          options_string,
	          3 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the wtcdbtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 */
	wtcdbtools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	wtcdbtools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	wtcdbtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	wtcdbtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	wtcdbtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	wtcdbtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               "wtcdb_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wtcdbtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wtcdb_test_tools_getopt.log",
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
	          "The quick brown fox",
	          19 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 20 ]",
	 (uint8_t) buffer[ 20 ],
	 (uint8_t) '\n' );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation
	 */
	file_stream = file_stream_open(
	               "wtcdb_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wtcdbtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wtcdb_test_tools_getopt.log",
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

	WTCDB_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 17 ]",
	 (uint8_t) buffer[ 17 ],
	 (uint8_t) '\t' );

	WTCDB_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 18 ]",
	 (uint8_t) buffer[ 18 ],
	 (uint8_t) ' ' );

	WTCDB_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 21 ]",
	 (uint8_t) buffer[ 21 ],
	 (uint8_t) ' ' );

	WTCDB_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 22 ]",
	 (uint8_t) buffer[ 22 ],
	 (uint8_t) 'f' );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "wtcdb_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "wtcdb_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the wtcdbtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 2048 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 */
	wtcdbtools_getopt_usage_fprint(
	 NULL,
	 "wtcdbtest",
	 "Test description",
	 wtcdb_test_tools_getopt_options1,
	 4 );

	wtcdbtools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 wtcdb_test_tools_getopt_options1,
	 4 );

	wtcdbtools_getopt_usage_fprint(
	 stdout,
	 "wtcdbtest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               "wtcdb_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wtcdbtools_getopt_usage_fprint(
	 file_stream,
	 "wtcdbtest",
	 "Test description",
	 wtcdb_test_tools_getopt_options1,
	 4 );

	wtcdbtools_getopt_usage_fprint(
	 file_stream,
	 "wtcdbtest",
	 NULL,
	 wtcdb_test_tools_getopt_options1,
	 0 );

	wtcdbtools_getopt_usage_fprint(
	 file_stream,
	 "wtcdbtest",
	 "Test description",
	 wtcdb_test_tools_getopt_options2,
	 9 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wtcdb_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	WTCDB_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "logfile",
	                 7 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	WTCDB_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "wtcdb_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "wtcdb_test_tools_getopt.log" );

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
	 "wtcdbtools_getopt_get_options_string",
	 wtcdb_test_tools_getopt_get_options_string );

	WTCDB_TEST_RUN(
	 "wtcdbtools_getopt_wrapped_fprint",
	 wtcdb_test_tools_getopt_wrapped_fprint );

	WTCDB_TEST_RUN(
	 "wtcdbtools_getopt_usage_fprint",
	 wtcdb_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
