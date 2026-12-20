#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ(2.59)
AC_INIT(valstack, 0.1, dev@null)
AC_CONFIG_SRCDIR([value.c])
AC_CONFIG_HEADERS([config.h])

AM_INIT_AUTOMAKE
# A fresh checkout can give the Autotools inputs newer timestamps than the
# generated files. Only rebuild them when explicitly requested.
AM_MAINTAINER_MODE([disable])

# Checks for programs.
AC_PROG_CC

# Checks for libraries.

# Checks for header files.
AC_CHECK_HEADERS([stdlib.h string.h])

# Checks for typedefs, structures, and compiler characteristics.

# Checks for library functions.
AC_FUNC_MALLOC
AC_CHECK_FUNCS([floor pow sqrt])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
