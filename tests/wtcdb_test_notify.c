/*
 * Library notification functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "wtcdb_test_function_hooks.h"
#include "wtcdb_test_libcerror.h"
#include "wtcdb_test_libwtcdb.h"
#include "wtcdb_test_macros.h"
#include "wtcdb_test_unused.h"

/* Tests the libwtcdb_notify_set_verbose function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_notify_set_verbose(
     void )
{
	/* Test invocation of function only
	 */
	libwtcdb_notify_set_verbose(
	 0 );

	return( 1 );
}

/* Tests the libwtcdb_notify_set_stream function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_notify_set_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwtcdb_notify_set_stream(
	          NULL,
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WTCDB_TEST_FUNCTION_HOOKS )
	/* Test error cases
	 */
	result = libwtcdb_notify_stream_open(
	          "notify_stream.log",
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	wtcdb_test_fclose_attempts_before_fail = 0;

	result = libwtcdb_notify_set_stream(
	          NULL,
	          &error );

	if( wtcdb_test_fclose_attempts_before_fail != -1 )
	{
		wtcdb_test_fclose_attempts_before_fail = -1;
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
	/* Close the stream left open by the failed close attempt
	 */
	result = libwtcdb_notify_stream_close(
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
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

/* Tests the libwtcdb_notify_stream_open function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_notify_stream_open(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwtcdb_notify_stream_open(
	          "notify_stream.log",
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
	result = libwtcdb_notify_stream_open(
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

	/* Clean up
	 */
	result = libwtcdb_notify_stream_close(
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

/* Tests the libwtcdb_notify_stream_close function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_notify_stream_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwtcdb_notify_stream_close(
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WTCDB_TEST_FUNCTION_HOOKS )
	/* Test error cases
	 */
	result = libwtcdb_notify_stream_open(
	          "notify_stream.log",
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	wtcdb_test_fclose_attempts_before_fail = 0;

	result = libwtcdb_notify_stream_close(
	          &error );

	if( wtcdb_test_fclose_attempts_before_fail != -1 )
	{
		wtcdb_test_fclose_attempts_before_fail = -1;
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
	/* Close the stream left open by the failed close attempt
	 */
	result = libwtcdb_notify_stream_close(
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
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
	 "libwtcdb_notify_set_verbose",
	 wtcdb_test_notify_set_verbose )

	WTCDB_TEST_RUN(
	 "libwtcdb_notify_set_stream",
	 wtcdb_test_notify_set_stream )

	WTCDB_TEST_RUN(
	 "libwtcdb_notify_stream_open",
	 wtcdb_test_notify_stream_open )

	WTCDB_TEST_RUN(
	 "libwtcdb_notify_stream_close",
	 wtcdb_test_notify_stream_close )

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

