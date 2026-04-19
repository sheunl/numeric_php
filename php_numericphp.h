/* numericphp extension for PHP */

#ifndef PHP_NUMERICPHP_H
# define PHP_NUMERICPHP_H

extern zend_module_entry numericphp_module_entry;
# define phpext_numericphp_ptr &numericphp_module_entry

# define PHP_NUMERICPHP_VERSION "0.1.0"

# if defined(ZTS) && defined(COMPILE_DL_NUMERICPHP)
ZEND_TSRMLS_CACHE_EXTERN()
# endif

/* Data types */
#define NUMERICPHP_INT8     0
#define NUMERICPHP_INT16    1
#define NUMERICPHP_INT32    2
#define NUMERICPHP_INT64    3
#define NUMERICPHP_FLOAT32  4
#define NUMERICPHP_FLOAT64  5

/* NDArray structure */
typedef struct _numericphp_ndarray {
    void *data;              /* Pointer to actual data */
    size_t *shape;           /* Dimensions array */
    size_t *strides;         /* Memory strides for each dimension */
    size_t ndim;             /* Number of dimensions */
    size_t size;             /* Total number of elements */
    int dtype;               /* Data type */
    size_t itemsize;         /* Size of each element in bytes */
    zend_object std;         /* PHP object header */
} numericphp_ndarray;

/* Get object from zval */
static inline numericphp_ndarray *numericphp_ndarray_from_obj(zend_object *obj) {
    return (numericphp_ndarray *)((char *)(obj) - XtOffsetOf(numericphp_ndarray, std));
}

#define Z_NDARRAY_P(zv) numericphp_ndarray_from_obj(Z_OBJ_P(zv))

/* Global class entry */
extern zend_class_entry *numericphp_ndarray_ce;

#endif	/* PHP_NUMERICPHP_H */
