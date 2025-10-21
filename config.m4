PHP_ARG_ENABLE([phpixel],
               ['whether to enable adafruit_neopixel support for PHP'],
               [AS_HELP_STRING([--enable-phpixel],
                               [Enable adafruit_neopixel support])])



if test "$PHP_PHPIXEL" != "no"; then
  dnl Common includes for both bundled and system builds
  dnl m4_include(PHP_MONGODB_BASEDIR/scripts/autotools/m4/php_phpixel.m4)
  dnl m4_include(PHP_MONGODB_BASEDIR/scripts/autotools/m4/pkg.m4)

  PKG_PROG_PKG_CONFIG

  PHP_NEW_EXTENSION(phpixel, phpixel.c, $ext_shared)
fi
