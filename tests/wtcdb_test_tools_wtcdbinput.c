/*
 * Tools wtcdbinput functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "wtcdb_test_libcerror.h"
#include "wtcdb_test_libwtcdb.h"
#include "wtcdb_test_macros.h"
#include "wtcdb_test_unused.h"

#include "../wtcdbtools/wtcdbinput.h"

/* Tests the wtcdbinput_determine_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_wtcdbinput_determine_ascii_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int ascii_codepage       = 0;
	int result               = 0;

	/* Test error cases
	 */
	result = wtcdbinput_determine_ascii_codepage(
	          NULL,
	          &ascii_codepage,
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

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "ascii" ),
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
	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "ascii" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_ASCII );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-874" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_874 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows_932" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_932 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-936" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_936 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-949" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_949 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-950" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_950 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1250" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_1250 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1251" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_1251 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1252" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_1252 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1253" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_1253 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1254" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_1254 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1255" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_1255 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1256" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_1256 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1257" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_1257 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1258" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBWTCDB_CODEPAGE_WINDOWS_1258 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "other" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows!1252" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-999" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-9999" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wtcdbinput_determine_ascii_codepage(
	          _SYSTEM_STRING( "unknown-1252" ),
	          &ascii_codepage,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	 "wtcdbinput_determine_ascii_codepage",
	 wtcdb_test_tools_wtcdbinput_determine_ascii_codepage );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
