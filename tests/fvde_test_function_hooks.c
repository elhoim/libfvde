/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_LOCALE_H )
#include <locale.h>
#endif

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define FVDE_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( HAVE_TERMIOS_H )
#include <termios.h>
#endif

#if defined( FVDE_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FVDE_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "fvde_test_function_hooks.h"

#if defined( FVDE_TEST_RWLOCK_HOOKS )
#include <errno.h>
#include <pthread.h>
#endif

#if defined( FVDE_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*fvde_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int fvde_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( fvde_test_real_vfprintf == NULL )
	{
		fvde_test_real_vfprintf = dlsym(
		                           RTLD_NEXT,
		                           "vfprintf" );

		if( fvde_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( fvde_test_fprintf_attempts_before_fail == 0 )
	{
		fvde_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fvde_test_fprintf_attempts_before_fail > 0 )
	{
		fvde_test_fprintf_attempts_before_fail--;
	}
	va_start( argument_list, format );

	result = fvde_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end( argument_list );

	return( result );
}

static int (*fvde_test_real_fclose)( FILE * ) = NULL;
int fvde_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( fvde_test_real_fclose == NULL )
	{
		fvde_test_real_fclose = dlsym(
		                         RTLD_NEXT,
		                         "fclose" );

		if( fvde_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( fvde_test_fclose_attempts_before_fail == 0 )
	{
		fvde_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( fvde_test_fclose_attempts_before_fail > 0 )
	{
		fvde_test_fclose_attempts_before_fail--;
	}
	return( fvde_test_real_fclose(
	         stream ) );
}

static int (*fvde_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int fvde_test_setvbuf_attempts_before_fail = -1;

/* Custom setvbuf for testing function error cases
 * Returns 0 on success or non-zero on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( fvde_test_real_setvbuf == NULL )
	{
		fvde_test_real_setvbuf = dlsym(
		                          RTLD_NEXT,
		                          "setvbuf" );

		if( fvde_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( fvde_test_setvbuf_attempts_before_fail == 0 )
	{
		fvde_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fvde_test_setvbuf_attempts_before_fail > 0 )
	{
		fvde_test_setvbuf_attempts_before_fail--;
	}
	return( fvde_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

#if defined( HAVE_LOCALE_H )

static struct lconv *(*fvde_test_real_localeconv)( void ) = NULL;
int fvde_test_localeconv_attempts_before_fail = -1;

/* Custom localeconv for testing function error cases
 * Returns the locale conventions or NULL on error
 */
struct lconv *localeconv(
     void )
{
	if( fvde_test_real_localeconv == NULL )
	{
		fvde_test_real_localeconv = dlsym(
		                             RTLD_NEXT,
		                             "localeconv" );

		if( fvde_test_real_localeconv == NULL )
		{
			return( NULL );
		}
	}
	if( fvde_test_localeconv_attempts_before_fail == 0 )
	{
		fvde_test_localeconv_attempts_before_fail = -1;

		return( NULL );
	}
	else if( fvde_test_localeconv_attempts_before_fail > 0 )
	{
		fvde_test_localeconv_attempts_before_fail--;
	}
	return( fvde_test_real_localeconv() );
}

#endif /* defined( HAVE_LOCALE_H ) */

static int (*fvde_test_real_vsnprintf)( char *, size_t, const char *, va_list ) = NULL;
int fvde_test_snprintf_attempts_before_fail                                     = -1;

/* Custom snprintf for testing function error cases
 * Returns the number of characters that would have been printed or -1 on error
 */
int snprintf(
     char *string,
     size_t size,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( fvde_test_real_vsnprintf == NULL )
	{
		fvde_test_real_vsnprintf = dlsym(
		                            RTLD_NEXT,
		                            "vsnprintf" );

		if( fvde_test_real_vsnprintf == NULL )
		{
			return( -1 );
		}
	}
	if( fvde_test_snprintf_attempts_before_fail == 0 )
	{
		fvde_test_snprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fvde_test_snprintf_attempts_before_fail > 0 )
	{
		fvde_test_snprintf_attempts_before_fail--;
	}
	va_start( argument_list, format );

	result = fvde_test_real_vsnprintf(
	          string,
	          size,
	          format,
	          argument_list );

	va_end( argument_list );

	return( result );
}

#if defined( HAVE_TERMIOS_H )

static int (*fvde_test_real_tcsetattr)( int, int, const struct termios * ) = NULL;
int fvde_test_tcsetattr_attempts_before_fail = -1;

/* Custom tcsetattr for testing function error cases
 * Returns 0 on success or -1 on error
 */
int tcsetattr(
     int file_descriptor,
     int optional_actions,
     const struct termios *termios_settings )
{
	if( fvde_test_real_tcsetattr == NULL )
	{
		fvde_test_real_tcsetattr = dlsym(
		                            RTLD_NEXT,
		                            "tcsetattr" );

		if( fvde_test_real_tcsetattr == NULL )
		{
			return( -1 );
		}
	}
	if( fvde_test_tcsetattr_attempts_before_fail == 0 )
	{
		fvde_test_tcsetattr_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fvde_test_tcsetattr_attempts_before_fail > 0 )
	{
		fvde_test_tcsetattr_attempts_before_fail--;
	}
	return( fvde_test_real_tcsetattr(
	         file_descriptor,
	         optional_actions,
	         termios_settings ) );
}

#endif /* defined( HAVE_TERMIOS_H ) */

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*fvde_test_sighandler_t)( int );

static fvde_test_sighandler_t (*fvde_test_real_signal)( int, fvde_test_sighandler_t ) = NULL;
int fvde_test_signal_attempts_before_fail                                             = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
fvde_test_sighandler_t signal(
                        int signum,
                        fvde_test_sighandler_t handler )
{
	if( fvde_test_real_signal == NULL )
	{
		fvde_test_real_signal = dlsym(
		                         RTLD_NEXT,
		                         "signal" );

		if( fvde_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( fvde_test_signal_attempts_before_fail == 0 )
	{
		fvde_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( fvde_test_signal_attempts_before_fail > 0 )
	{
		fvde_test_signal_attempts_before_fail--;
	}
	return( fvde_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */

#if defined( FVDE_TEST_RWLOCK_HOOKS )

static int (*fvde_test_real_pthread_rwlock_init)( pthread_rwlock_t *, const pthread_rwlockattr_t * ) = NULL;
int fvde_test_pthread_rwlock_init_attempts_before_fail = -1;

/* Custom pthread_rwlock_init for testing function error cases
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_init(
     pthread_rwlock_t *rwlock,
     const pthread_rwlockattr_t *attributes )
{
	if( fvde_test_real_pthread_rwlock_init == NULL )
	{
		fvde_test_real_pthread_rwlock_init = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_init" );

		if( fvde_test_real_pthread_rwlock_init == NULL )
		{
			return( EINVAL );
		}
	}
	if( fvde_test_pthread_rwlock_init_attempts_before_fail == 0 )
	{
		fvde_test_pthread_rwlock_init_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( fvde_test_pthread_rwlock_init_attempts_before_fail > 0 )
	{
		fvde_test_pthread_rwlock_init_attempts_before_fail--;
	}
	return( fvde_test_real_pthread_rwlock_init(
	         rwlock,
	         attributes ) );
}

static int (*fvde_test_real_pthread_rwlock_destroy)( pthread_rwlock_t * ) = NULL;
int fvde_test_pthread_rwlock_destroy_attempts_before_fail = -1;

/* Custom pthread_rwlock_destroy for testing function error cases
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *rwlock )
{
	if( fvde_test_real_pthread_rwlock_destroy == NULL )
	{
		fvde_test_real_pthread_rwlock_destroy = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_rwlock_destroy" );

		if( fvde_test_real_pthread_rwlock_destroy == NULL )
		{
			return( EINVAL );
		}
	}
	if( fvde_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		fvde_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		/* Release the lock so that it can be used and destroyed afterwards
		 */
		fvde_test_real_pthread_rwlock_destroy(
		 rwlock );

		return( EBUSY );
	}
	else if( fvde_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		fvde_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( fvde_test_real_pthread_rwlock_destroy(
	         rwlock ) );
}

static int (*fvde_test_real_pthread_rwlock_rdlock)( pthread_rwlock_t * ) = NULL;
int fvde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_rdlock for testing function error cases
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *rwlock )
{
	if( fvde_test_real_pthread_rwlock_rdlock == NULL )
	{
		fvde_test_real_pthread_rwlock_rdlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_rdlock" );

		if( fvde_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( fvde_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		fvde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( fvde_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		fvde_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	return( fvde_test_real_pthread_rwlock_rdlock(
	         rwlock ) );
}

static int (*fvde_test_real_pthread_rwlock_wrlock)( pthread_rwlock_t * ) = NULL;
int fvde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_wrlock for testing function error cases
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *rwlock )
{
	if( fvde_test_real_pthread_rwlock_wrlock == NULL )
	{
		fvde_test_real_pthread_rwlock_wrlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_wrlock" );

		if( fvde_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( fvde_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		fvde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( fvde_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		fvde_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	return( fvde_test_real_pthread_rwlock_wrlock(
	         rwlock ) );
}

static int (*fvde_test_real_pthread_rwlock_unlock)( pthread_rwlock_t * ) = NULL;
int fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_unlock for testing function error cases
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *rwlock )
{
	if( fvde_test_real_pthread_rwlock_unlock == NULL )
	{
		fvde_test_real_pthread_rwlock_unlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_unlock" );

		if( fvde_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( fvde_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		/* Release the lock so that it can be used and destroyed afterwards
		 */
		fvde_test_real_pthread_rwlock_unlock(
		 rwlock );

		return( EBUSY );
	}
	else if( fvde_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		fvde_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( fvde_test_real_pthread_rwlock_unlock(
	         rwlock ) );
}

/* Makes the read/write lock functions fail after a number of successful attempts
 * If fail_unlock is set pthread_rwlock_unlock fails, otherwise
 * pthread_rwlock_rdlock and pthread_rwlock_wrlock fail
 */
void fvde_test_rwlock_set_attempts_before_fail(
      int fail_unlock,
      int number_of_attempts )
{
	if( fail_unlock != 0 )
	{
		fvde_test_pthread_rwlock_unlock_attempts_before_fail = number_of_attempts;
	}
	else
	{
		fvde_test_pthread_rwlock_rdlock_attempts_before_fail = number_of_attempts;
		fvde_test_pthread_rwlock_wrlock_attempts_before_fail = number_of_attempts;
	}
}

/* Resets the read/write lock functions so that they no longer fail
 * Returns 1 if a function has failed or 0 if not
 */
int fvde_test_rwlock_reset_attempts_before_fail(
     int fail_unlock )
{
	int result = 0;

	if( fail_unlock != 0 )
	{
		result = (int) ( fvde_test_pthread_rwlock_unlock_attempts_before_fail == -1 );
	}
	else
	{
		result = (int) ( ( fvde_test_pthread_rwlock_rdlock_attempts_before_fail == -1 )
		              || ( fvde_test_pthread_rwlock_wrlock_attempts_before_fail == -1 ) );
	}
	fvde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	fvde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	fvde_test_pthread_rwlock_unlock_attempts_before_fail = -1;

	return( result );
}

#endif /* defined( FVDE_TEST_RWLOCK_HOOKS ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( FVDE_TEST_FUNCTION_HOOKS ) */
