/* phppixel extension for PHP (c) 2025 Project Saturn Studios */

#ifndef PHP_PHPPIXEL_H
# define PHP_PHPPIXEL_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

extern zend_module_entry phppixel_module_entry;
# define phpext_phppixel_ptr &phppixel_module_entry

# define PHP_PHPPIXEL_VERSION "0.1.0"

# if defined(ZTS) && defined(COMPILE_DL_PHPPIXEL)
ZEND_TSRMLS_CACHE_EXTERN()
# endif

/* NeoPixel class entry */
extern zend_class_entry *neopixel_ce;

#endif	/* PHP_PHPPIXEL_H */
