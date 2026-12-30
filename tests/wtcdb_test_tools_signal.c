/*
 * Tools signal functions test program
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
#include "wtcdb_test_macros.h"
#include "wtcdb_test_unused.h"

#include "../wtcdbtools/wtcdbtools_signal.h"

void wtcdb_test_tools_signal_handler_function(
      wtcdbtools_signal_t signal WTCDB_TEST_ATTRIBUTE_UNUSED )
{
	WTCDB_TEST_UNREFERENCED_PARAMETER( signal )
}

#if defined( WINAPI )

/* Tests the wtcdbtools_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_signal_handler(
     void )
{
	BOOL result = 0;

	/* Test regular cases
	 */
	result = wtcdbtools_signal_handler(
	          CTRL_C_EVENT );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) TRUE );

	result = wtcdbtools_signal_handler(
	          CTRL_LOGOFF_EVENT );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( _MSC_VER )

	/* TODO add tests for wtcdbtools_signal_initialize_memory_debug
	 */

#endif /* defined( _MSC_VER ) */

#endif /* defined( WINAPI ) */

/* Tests the wtcdbtools_signal_attach function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_signal_attach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = wtcdbtools_signal_attach(
	          wtcdb_test_tools_signal_handler_function,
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
	result = wtcdbtools_signal_attach(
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

#if !defined( WINAPI ) && defined( HAVE_WTCDB_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	wtcdb_test_signal_attempts_before_fail = 0;

	result = wtcdbtools_signal_attach(
	          wtcdb_test_tools_signal_handler_function,
	          &error );

	if( wtcdb_test_signal_attempts_before_fail != -1 )
	{
		wtcdb_test_signal_attempts_before_fail = -1;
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
#endif /* !defined( WINAPI ) && defined( HAVE_WTCDB_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the wtcdbtools_signal_detach function
 * Returns 1 if successful or 0 if not
 */
int wtcdb_test_tools_signal_detach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = wtcdbtools_signal_detach(
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && defined( HAVE_WTCDB_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	wtcdb_test_signal_attempts_before_fail = 0;

	result = wtcdbtools_signal_detach(
	          &error );

	if( wtcdb_test_signal_attempts_before_fail != -1 )
	{
		wtcdb_test_signal_attempts_before_fail = -1;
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
	/* Restore the default signal handler
	 */
	result = wtcdbtools_signal_detach(
	          &error );

	WTCDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WTCDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* !defined( WINAPI ) && defined( HAVE_WTCDB_TEST_FUNCTION_HOOKS ) */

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

#if defined( WINAPI )

	WTCDB_TEST_RUN(
	 "wtcdbtools_signal_handler",
	 wtcdb_test_tools_signal_handler )

#if defined( _MSC_VER )

	/* TODO add tests for wtcdbtools_signal_initialize_memory_debug
	 */

#endif /* defined( _MSC_VER ) */

#endif /* defined( WINAPI ) */

	WTCDB_TEST_RUN(
	 "wtcdbtools_signal_attach",
	 wtcdb_test_tools_signal_attach )

	WTCDB_TEST_RUN(
	 "wtcdbtools_signal_detach",
	 wtcdb_test_tools_signal_detach )

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

