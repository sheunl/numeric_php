/* numericphp extension for PHP */

#ifndef PHP_NUMERICPHP_H
# define PHP_NUMERICPHP_H

extern zend_module_entry numericphp_module_entry;
# define phpext_numericphp_ptr &numericphp_module_entry

# define PHP_NUMERICPHP_VERSION "0.1.0"

# if defined(ZTS) && defined(COMPILE_DL_NUMERICPHP)
ZEND_TSRMLS_CACHE_EXTERN()
# endif

#endif	/* PHP_NUMERICPHP_H */
