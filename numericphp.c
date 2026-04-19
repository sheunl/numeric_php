/* numericphp extension for PHP */

#ifdef HAVE_CONFIG_H
# include <config.h>
#endif

#include "php.h"
#include "ext/standard/info.h"
#include "php_numericphp.h"
#include "numericphp_arginfo.h"
#include "zend_exceptions.h"
#include <math.h>
#include <string.h>

/* For compatibility with older PHP versions */
#ifndef ZEND_PARSE_PARAMETERS_NONE
#define ZEND_PARSE_PARAMETERS_NONE() \
	ZEND_PARSE_PARAMETERS_START(0, 0) \
	ZEND_PARSE_PARAMETERS_END()
#endif

/* Global class entry and object handlers */
zend_class_entry *numericphp_ndarray_ce;
static zend_object_handlers numericphp_ndarray_handlers;

/* Helper functions */
static inline size_t get_dtype_size(int dtype) {
    switch (dtype) {
        case NUMERICPHP_INT8: return sizeof(int8_t);
        case NUMERICPHP_INT16: return sizeof(int16_t);
        case NUMERICPHP_INT32: return sizeof(int32_t);
        case NUMERICPHP_INT64: return sizeof(int64_t);
        case NUMERICPHP_FLOAT32: return sizeof(float);
        case NUMERICPHP_FLOAT64: return sizeof(double);
        default: return sizeof(double);
    }
}

static void calculate_strides(size_t *strides, size_t *shape, size_t ndim, size_t itemsize) {
    if (ndim == 0) return;
    strides[ndim - 1] = itemsize;
    for (int i = (int)ndim - 2; i >= 0; i--) {
        strides[i] = strides[i + 1] * shape[i + 1];
    }
}

static size_t calculate_size(size_t *shape, size_t ndim) {
    size_t size = 1;
    for (size_t i = 0; i < ndim; i++) {
        size *= shape[i];
    }
    return size;
}

/* Object lifecycle functions */
static numericphp_ndarray* numericphp_ndarray_create(size_t *shape, size_t ndim, int dtype) {
    numericphp_ndarray *intern;
    
    intern = emalloc(sizeof(numericphp_ndarray) + zend_object_properties_size(numericphp_ndarray_ce));
    zend_object_std_init(&intern->std, numericphp_ndarray_ce);
    object_properties_init(&intern->std, numericphp_ndarray_ce);
    
    intern->ndim = ndim;
    intern->dtype = dtype;
    intern->itemsize = get_dtype_size(dtype);
    
    intern->shape = emalloc(sizeof(size_t) * ndim);
    intern->strides = emalloc(sizeof(size_t) * ndim);
    memcpy(intern->shape, shape, sizeof(size_t) * ndim);
    
    intern->size = calculate_size(shape, ndim);
    calculate_strides(intern->strides, intern->shape, intern->ndim, intern->itemsize);
    
    intern->data = emalloc(intern->size * intern->itemsize);
    
    intern->std.handlers = &numericphp_ndarray_handlers;
    
    return intern;
}

static zend_object* numericphp_ndarray_create_object(zend_class_entry *ce) {
    numericphp_ndarray *intern = emalloc(sizeof(numericphp_ndarray) + zend_object_properties_size(ce));
    
    zend_object_std_init(&intern->std, ce);
    object_properties_init(&intern->std, ce);
    
    intern->data = NULL;
    intern->shape = NULL;
    intern->strides = NULL;
    intern->ndim = 0;
    intern->size = 0;
    intern->dtype = NUMERICPHP_FLOAT64;
    intern->itemsize = sizeof(double);
    
    intern->std.handlers = &numericphp_ndarray_handlers;
    
    return &intern->std;
}

static void numericphp_ndarray_free_obj(zend_object *object) {
    numericphp_ndarray *intern = numericphp_ndarray_from_obj(object);
    
    if (intern->data) {
        efree(intern->data);
    }
    if (intern->shape) {
        efree(intern->shape);
    }
    if (intern->strides) {
        efree(intern->strides);
    }
    
    zend_object_std_dtor(&intern->std);
}

/* Helper to parse PHP array recursively and get dimensions */
static size_t get_array_depth(zval *arr, size_t *max_sizes, size_t depth, size_t max_depth) {
    if (depth >= max_depth) return depth;
    
    if (Z_TYPE_P(arr) != IS_ARRAY) {
        return depth;
    }
    
    HashTable *ht = Z_ARRVAL_P(arr);
    size_t count = zend_hash_num_elements(ht);
    
    if (count > max_sizes[depth]) {
        max_sizes[depth] = count;
    }
    
    zval *val;
    size_t max_sub_depth = depth;
    ZEND_HASH_FOREACH_VAL(ht, val) {
        size_t sub_depth = get_array_depth(val, max_sizes, depth + 1, max_depth);
        if (sub_depth > max_sub_depth) {
            max_sub_depth = sub_depth;
        }
    } ZEND_HASH_FOREACH_END();
    
    return max_sub_depth;
}

/* Helper to flatten PHP array into C array */
static void flatten_array_recursive(zval *arr, void *data, size_t *index, int dtype) {
    if (Z_TYPE_P(arr) == IS_ARRAY) {
        zval *val;
        ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(arr), val) {
            flatten_array_recursive(val, data, index, dtype);
        } ZEND_HASH_FOREACH_END();
    } else {
        double value = zval_get_double(arr);
        switch (dtype) {
            case NUMERICPHP_INT8:
                ((int8_t*)data)[*index] = (int8_t)value;
                break;
            case NUMERICPHP_INT16:
                ((int16_t*)data)[*index] = (int16_t)value;
                break;
            case NUMERICPHP_INT32:
                ((int32_t*)data)[*index] = (int32_t)value;
                break;
            case NUMERICPHP_INT64:
                ((int64_t*)data)[*index] = (int64_t)value;
                break;
            case NUMERICPHP_FLOAT32:
                ((float*)data)[*index] = (float)value;
                break;
            case NUMERICPHP_FLOAT64:
                ((double*)data)[*index] = value;
                break;
        }
        (*index)++;
    }
}

/* Helper to get value at index */
static double get_value_at_index(numericphp_ndarray *arr, size_t index) {
    switch (arr->dtype) {
        case NUMERICPHP_INT8: return (double)((int8_t*)arr->data)[index];
        case NUMERICPHP_INT16: return (double)((int16_t*)arr->data)[index];
        case NUMERICPHP_INT32: return (double)((int32_t*)arr->data)[index];
        case NUMERICPHP_INT64: return (double)((int64_t*)arr->data)[index];
        case NUMERICPHP_FLOAT32: return (double)((float*)arr->data)[index];
        case NUMERICPHP_FLOAT64: return ((double*)arr->data)[index];
        default: return 0.0;
    }
}

/* Helper to set value at index */
static void set_value_at_index(numericphp_ndarray *arr, size_t index, double value) {
    switch (arr->dtype) {
        case NUMERICPHP_INT8: ((int8_t*)arr->data)[index] = (int8_t)value; break;
        case NUMERICPHP_INT16: ((int16_t*)arr->data)[index] = (int16_t)value; break;
        case NUMERICPHP_INT32: ((int32_t*)arr->data)[index] = (int32_t)value; break;
        case NUMERICPHP_INT64: ((int64_t*)arr->data)[index] = (int64_t)value; break;
        case NUMERICPHP_FLOAT32: ((float*)arr->data)[index] = (float)value; break;
        case NUMERICPHP_FLOAT64: ((double*)arr->data)[index] = value; break;
    }
}

/* NDArray Constructor */
PHP_METHOD(NumericPHP_NDArray, __construct) {
    zval *data_arr;
    zend_long dtype = NUMERICPHP_FLOAT64;
    
    ZEND_PARSE_PARAMETERS_START(1, 2)
        Z_PARAM_ARRAY(data_arr)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(dtype)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    /* Determine shape from array structure */
    size_t max_sizes[16] = {0}; /* Support up to 16 dimensions */
    size_t ndim = get_array_depth(data_arr, max_sizes, 0, 16);
    
    if (ndim == 0) {
        zend_throw_exception(NULL, "Cannot create empty NDArray", 0);
        RETURN_THROWS();
    }
    
    /* Allocate shape and strides */
    intern->ndim = ndim;
    intern->dtype = (int)dtype;
    intern->itemsize = get_dtype_size((int)dtype);
    intern->shape = emalloc(sizeof(size_t) * ndim);
    intern->strides = emalloc(sizeof(size_t) * ndim);
    
    for (size_t i = 0; i < ndim; i++) {
        intern->shape[i] = max_sizes[i];
    }
    
    intern->size = calculate_size(intern->shape, intern->ndim);
    calculate_strides(intern->strides, intern->shape, intern->ndim, intern->itemsize);
    
    /* Allocate and fill data */
    intern->data = emalloc(intern->size * intern->itemsize);
    memset(intern->data, 0, intern->size * intern->itemsize);
    
    size_t index = 0;
    flatten_array_recursive(data_arr, intern->data, &index, (int)dtype);
}

/* NDArray::zeros */
PHP_METHOD(NumericPHP_NDArray, zeros) {
    zval *shape_arr;
    zend_long dtype = NUMERICPHP_FLOAT64;
    
    ZEND_PARSE_PARAMETERS_START(1, 2)
        Z_PARAM_ARRAY(shape_arr)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(dtype)
    ZEND_PARSE_PARAMETERS_END();
    
    HashTable *ht = Z_ARRVAL_P(shape_arr);
    size_t ndim = zend_hash_num_elements(ht);
    
    if (ndim == 0) {
        zend_throw_exception(NULL, "Shape cannot be empty", 0);
        RETURN_THROWS();
    }
    
    size_t *shape = emalloc(sizeof(size_t) * ndim);
    zval *val;
    size_t i = 0;
    ZEND_HASH_FOREACH_VAL(ht, val) {
        shape[i++] = (size_t)zval_get_long(val);
    } ZEND_HASH_FOREACH_END();
    
    numericphp_ndarray *intern = numericphp_ndarray_create(shape, ndim, (int)dtype);
    memset(intern->data, 0, intern->size * intern->itemsize);
    
    efree(shape);
    
    RETURN_OBJ(&intern->std);
}

/* NDArray::ones */
PHP_METHOD(NumericPHP_NDArray, ones) {
    zval *shape_arr;
    zend_long dtype = NUMERICPHP_FLOAT64;
    
    ZEND_PARSE_PARAMETERS_START(1, 2)
        Z_PARAM_ARRAY(shape_arr)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(dtype)
    ZEND_PARSE_PARAMETERS_END();
    
    HashTable *ht = Z_ARRVAL_P(shape_arr);
    size_t ndim = zend_hash_num_elements(ht);
    
    if (ndim == 0) {
        zend_throw_exception(NULL, "Shape cannot be empty", 0);
        RETURN_THROWS();
    }
    
    size_t *shape = emalloc(sizeof(size_t) * ndim);
    zval *val;
    size_t i = 0;
    ZEND_HASH_FOREACH_VAL(ht, val) {
        shape[i++] = (size_t)zval_get_long(val);
    } ZEND_HASH_FOREACH_END();
    
    numericphp_ndarray *intern = numericphp_ndarray_create(shape, ndim, (int)dtype);
    
    for (size_t j = 0; j < intern->size; j++) {
        set_value_at_index(intern, j, 1.0);
    }
    
    efree(shape);
    
    RETURN_OBJ(&intern->std);
}

/* NDArray::arange */
PHP_METHOD(NumericPHP_NDArray, arange) {
    double start, stop, step = 1.0;
    zend_long dtype = NUMERICPHP_FLOAT64;
    
    ZEND_PARSE_PARAMETERS_START(2, 4)
        Z_PARAM_DOUBLE(start)
        Z_PARAM_DOUBLE(stop)
        Z_PARAM_OPTIONAL
        Z_PARAM_DOUBLE(step)
        Z_PARAM_LONG(dtype)
    ZEND_PARSE_PARAMETERS_END();
    
    if (step == 0) {
        zend_throw_exception(NULL, "Step cannot be zero", 0);
        RETURN_THROWS();
    }
    
    size_t size = (size_t)ceil((stop - start) / step);
    size_t shape[1] = {size};
    
    numericphp_ndarray *intern = numericphp_ndarray_create(shape, 1, (int)dtype);
    
    double value = start;
    for (size_t i = 0; i < size; i++) {
        set_value_at_index(intern, i, value);
        value += step;
    }
    
    RETURN_OBJ(&intern->std);
}

/* NDArray::linspace */
PHP_METHOD(NumericPHP_NDArray, linspace) {
    double start, stop;
    zend_long num = 50;
    zend_long dtype = NUMERICPHP_FLOAT64;
    
    ZEND_PARSE_PARAMETERS_START(2, 4)
        Z_PARAM_DOUBLE(start)
        Z_PARAM_DOUBLE(stop)
        Z_PARAM_OPTIONAL
        Z_PARAM_LONG(num)
        Z_PARAM_LONG(dtype)
    ZEND_PARSE_PARAMETERS_END();
    
    if (num <= 0) {
        zend_throw_exception(NULL, "Number of samples must be positive", 0);
        RETURN_THROWS();
    }
    
    size_t shape[1] = {(size_t)num};
    numericphp_ndarray *intern = numericphp_ndarray_create(shape, 1, (int)dtype);
    
    double step = (num > 1) ? (stop - start) / (num - 1) : 0;
    for (size_t i = 0; i < (size_t)num; i++) {
        set_value_at_index(intern, i, start + i * step);
    }
    
    RETURN_OBJ(&intern->std);
}

/* NDArray::shape */
PHP_METHOD(NumericPHP_NDArray, shape) {
    ZEND_PARSE_PARAMETERS_NONE();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    array_init(return_value);
    for (size_t i = 0; i < intern->ndim; i++) {
        add_next_index_long(return_value, intern->shape[i]);
    }
}

/* NDArray::ndim */
PHP_METHOD(NumericPHP_NDArray, ndim) {
    ZEND_PARSE_PARAMETERS_NONE();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    RETURN_LONG(intern->ndim);
}

/* NDArray::size */
PHP_METHOD(NumericPHP_NDArray, size) {
    ZEND_PARSE_PARAMETERS_NONE();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    RETURN_LONG(intern->size);
}

/* NDArray::dtype */
PHP_METHOD(NumericPHP_NDArray, dtype) {
    ZEND_PARSE_PARAMETERS_NONE();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    RETURN_LONG(intern->dtype);
}

/* NDArray::reshape */
PHP_METHOD(NumericPHP_NDArray, reshape) {
    zval *new_shape_arr;
    
    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_ARRAY(new_shape_arr)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    HashTable *ht = Z_ARRVAL_P(new_shape_arr);
    size_t new_ndim = zend_hash_num_elements(ht);
    
    size_t *new_shape = emalloc(sizeof(size_t) * new_ndim);
    zval *val;
    size_t i = 0;
    size_t new_size = 1;
    ZEND_HASH_FOREACH_VAL(ht, val) {
        new_shape[i] = (size_t)zval_get_long(val);
        new_size *= new_shape[i];
        i++;
    } ZEND_HASH_FOREACH_END();
    
    if (new_size != intern->size) {
        efree(new_shape);
        zend_throw_exception(NULL, "Cannot reshape array: size mismatch", 0);
        RETURN_THROWS();
    }
    
    numericphp_ndarray *result = numericphp_ndarray_create(new_shape, new_ndim, intern->dtype);
    memcpy(result->data, intern->data, intern->size * intern->itemsize);
    
    efree(new_shape);
    
    RETURN_OBJ(&result->std);
}

/* NDArray::flatten */
PHP_METHOD(NumericPHP_NDArray, flatten) {
    ZEND_PARSE_PARAMETERS_NONE();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    size_t shape[1] = {intern->size};
    numericphp_ndarray *result = numericphp_ndarray_create(shape, 1, intern->dtype);
    memcpy(result->data, intern->data, intern->size * intern->itemsize);
    
    RETURN_OBJ(&result->std);
}

/* NDArray::transpose */
PHP_METHOD(NumericPHP_NDArray, transpose) {
    zval *axes_arr = NULL;
    
    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_ARRAY_OR_NULL(axes_arr)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    /* For 2D arrays, simple transpose */
    if (intern->ndim == 2) {
        size_t new_shape[2] = {intern->shape[1], intern->shape[0]};
        numericphp_ndarray *result = numericphp_ndarray_create(new_shape, 2, intern->dtype);
        
        for (size_t i = 0; i < intern->shape[0]; i++) {
            for (size_t j = 0; j < intern->shape[1]; j++) {
                size_t src_idx = i * intern->shape[1] + j;
                size_t dst_idx = j * intern->shape[0] + i;
                set_value_at_index(result, dst_idx, get_value_at_index(intern, src_idx));
            }
        }
        
        RETURN_OBJ(&result->std);
    } else {
        zend_throw_exception(NULL, "Transpose with axes parameter not yet implemented for non-2D arrays", 0);
        RETURN_THROWS();
    }
}

/* NDArray::add */
PHP_METHOD(NumericPHP_NDArray, add) {
    zval *other;
    
    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_ZVAL(other)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    if (Z_TYPE_P(other) == IS_OBJECT && instanceof_function(Z_OBJCE_P(other), numericphp_ndarray_ce)) {
        numericphp_ndarray *other_arr = Z_NDARRAY_P(other);
        
        /* Check dimensions match */
        if (intern->ndim != other_arr->ndim || intern->size != other_arr->size) {
            zend_throw_exception(NULL, "Array dimensions must match for addition", 0);
            RETURN_THROWS();
        }
        
        numericphp_ndarray *result = numericphp_ndarray_create(intern->shape, intern->ndim, intern->dtype);
        
        for (size_t i = 0; i < intern->size; i++) {
            double val = get_value_at_index(intern, i) + get_value_at_index(other_arr, i);
            set_value_at_index(result, i, val);
        }
        
        RETURN_OBJ(&result->std);
    } else {
        /* Scalar addition */
        double scalar = zval_get_double(other);
        numericphp_ndarray *result = numericphp_ndarray_create(intern->shape, intern->ndim, intern->dtype);
        
        for (size_t i = 0; i < intern->size; i++) {
            set_value_at_index(result, i, get_value_at_index(intern, i) + scalar);
        }
        
        RETURN_OBJ(&result->std);
    }
}

/* NDArray::subtract */
PHP_METHOD(NumericPHP_NDArray, subtract) {
    zval *other;
    
    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_ZVAL(other)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    if (Z_TYPE_P(other) == IS_OBJECT && instanceof_function(Z_OBJCE_P(other), numericphp_ndarray_ce)) {
        numericphp_ndarray *other_arr = Z_NDARRAY_P(other);
        
        if (intern->ndim != other_arr->ndim || intern->size != other_arr->size) {
            zend_throw_exception(NULL, "Array dimensions must match for subtraction", 0);
            RETURN_THROWS();
        }
        
        numericphp_ndarray *result = numericphp_ndarray_create(intern->shape, intern->ndim, intern->dtype);
        
        for (size_t i = 0; i < intern->size; i++) {
            double val = get_value_at_index(intern, i) - get_value_at_index(other_arr, i);
            set_value_at_index(result, i, val);
        }
        
        RETURN_OBJ(&result->std);
    } else {
        double scalar = zval_get_double(other);
        numericphp_ndarray *result = numericphp_ndarray_create(intern->shape, intern->ndim, intern->dtype);
        
        for (size_t i = 0; i < intern->size; i++) {
            set_value_at_index(result, i, get_value_at_index(intern, i) - scalar);
        }
        
        RETURN_OBJ(&result->std);
    }
}

/* NDArray::multiply */
PHP_METHOD(NumericPHP_NDArray, multiply) {
    zval *other;
    
    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_ZVAL(other)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    if (Z_TYPE_P(other) == IS_OBJECT && instanceof_function(Z_OBJCE_P(other), numericphp_ndarray_ce)) {
        numericphp_ndarray *other_arr = Z_NDARRAY_P(other);
        
        if (intern->ndim != other_arr->ndim || intern->size != other_arr->size) {
            zend_throw_exception(NULL, "Array dimensions must match for multiplication", 0);
            RETURN_THROWS();
        }
        
        numericphp_ndarray *result = numericphp_ndarray_create(intern->shape, intern->ndim, intern->dtype);
        
        for (size_t i = 0; i < intern->size; i++) {
            double val = get_value_at_index(intern, i) * get_value_at_index(other_arr, i);
            set_value_at_index(result, i, val);
        }
        
        RETURN_OBJ(&result->std);
    } else {
        double scalar = zval_get_double(other);
        numericphp_ndarray *result = numericphp_ndarray_create(intern->shape, intern->ndim, intern->dtype);
        
        for (size_t i = 0; i < intern->size; i++) {
            set_value_at_index(result, i, get_value_at_index(intern, i) * scalar);
        }
        
        RETURN_OBJ(&result->std);
    }
}

/* NDArray::divide */
PHP_METHOD(NumericPHP_NDArray, divide) {
    zval *other;
    
    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_ZVAL(other)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    if (Z_TYPE_P(other) == IS_OBJECT && instanceof_function(Z_OBJCE_P(other), numericphp_ndarray_ce)) {
        numericphp_ndarray *other_arr = Z_NDARRAY_P(other);
        
        if (intern->ndim != other_arr->ndim || intern->size != other_arr->size) {
            zend_throw_exception(NULL, "Array dimensions must match for division", 0);
            RETURN_THROWS();
        }
        
        numericphp_ndarray *result = numericphp_ndarray_create(intern->shape, intern->ndim, intern->dtype);
        
        for (size_t i = 0; i < intern->size; i++) {
            double val = get_value_at_index(intern, i) / get_value_at_index(other_arr, i);
            set_value_at_index(result, i, val);
        }
        
        RETURN_OBJ(&result->std);
    } else {
        double scalar = zval_get_double(other);
        numericphp_ndarray *result = numericphp_ndarray_create(intern->shape, intern->ndim, intern->dtype);
        
        for (size_t i = 0; i < intern->size; i++) {
            set_value_at_index(result, i, get_value_at_index(intern, i) / scalar);
        }
        
        RETURN_OBJ(&result->std);
    }
}

/* NDArray::sum */
PHP_METHOD(NumericPHP_NDArray, sum) {
    zval *axis = NULL;
    
    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_ZVAL_OR_NULL(axis)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    if (axis == NULL || Z_TYPE_P(axis) == IS_NULL) {
        /* Sum all elements */
        double sum = 0.0;
        for (size_t i = 0; i < intern->size; i++) {
            sum += get_value_at_index(intern, i);
        }
        RETURN_DOUBLE(sum);
    } else {
        zend_throw_exception(NULL, "Sum with axis parameter not yet implemented", 0);
        RETURN_THROWS();
    }
}

/* NDArray::mean */
PHP_METHOD(NumericPHP_NDArray, mean) {
    zval *axis = NULL;
    
    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_ZVAL_OR_NULL(axis)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    if (axis == NULL || Z_TYPE_P(axis) == IS_NULL) {
        double sum = 0.0;
        for (size_t i = 0; i < intern->size; i++) {
            sum += get_value_at_index(intern, i);
        }
        RETURN_DOUBLE(sum / intern->size);
    } else {
        zend_throw_exception(NULL, "Mean with axis parameter not yet implemented", 0);
        RETURN_THROWS();
    }
}

/* NDArray::max */
PHP_METHOD(NumericPHP_NDArray, max) {
    zval *axis = NULL;
    
    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_ZVAL_OR_NULL(axis)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    if (axis == NULL || Z_TYPE_P(axis) == IS_NULL) {
        double max_val = get_value_at_index(intern, 0);
        for (size_t i = 1; i < intern->size; i++) {
            double val = get_value_at_index(intern, i);
            if (val > max_val) max_val = val;
        }
        RETURN_DOUBLE(max_val);
    } else {
        zend_throw_exception(NULL, "Max with axis parameter not yet implemented", 0);
        RETURN_THROWS();
    }
}

/* NDArray::min */
PHP_METHOD(NumericPHP_NDArray, min) {
    zval *axis = NULL;
    
    ZEND_PARSE_PARAMETERS_START(0, 1)
        Z_PARAM_OPTIONAL
        Z_PARAM_ZVAL_OR_NULL(axis)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    if (axis == NULL || Z_TYPE_P(axis) == IS_NULL) {
        double min_val = get_value_at_index(intern, 0);
        for (size_t i = 1; i < intern->size; i++) {
            double val = get_value_at_index(intern, i);
            if (val < min_val) min_val = val;
        }
        RETURN_DOUBLE(min_val);
    } else {
        zend_throw_exception(NULL, "Min with axis parameter not yet implemented", 0);
        RETURN_THROWS();
    }
}

/* NDArray::dot */
PHP_METHOD(NumericPHP_NDArray, dot) {
    zval *other;
    
    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(other, numericphp_ndarray_ce)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    numericphp_ndarray *other_arr = Z_NDARRAY_P(other);
    
    /* 1D dot product */
    if (intern->ndim == 1 && other_arr->ndim == 1) {
        if (intern->size != other_arr->size) {
            zend_throw_exception(NULL, "Vectors must have the same size for dot product", 0);
            RETURN_THROWS();
        }
        
        double result = 0.0;
        for (size_t i = 0; i < intern->size; i++) {
            result += get_value_at_index(intern, i) * get_value_at_index(other_arr, i);
        }
        
        RETURN_DOUBLE(result);
    } else {
        zend_throw_exception(NULL, "Dot product for non-1D arrays not yet implemented", 0);
        RETURN_THROWS();
    }
}

/* NDArray::matmul */
PHP_METHOD(NumericPHP_NDArray, matmul) {
    zval *other;
    
    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_OBJECT_OF_CLASS(other, numericphp_ndarray_ce)
    ZEND_PARSE_PARAMETERS_END();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    numericphp_ndarray *other_arr = Z_NDARRAY_P(other);
    
    /* 2D matrix multiplication */
    if (intern->ndim == 2 && other_arr->ndim == 2) {
        if (intern->shape[1] != other_arr->shape[0]) {
            zend_throw_exception(NULL, "Incompatible dimensions for matrix multiplication", 0);
            RETURN_THROWS();
        }
        
        size_t m = intern->shape[0];
        size_t n = intern->shape[1];
        size_t p = other_arr->shape[1];
        
        size_t result_shape[2] = {m, p};
        numericphp_ndarray *result = numericphp_ndarray_create(result_shape, 2, intern->dtype);
        
        for (size_t i = 0; i < m; i++) {
            for (size_t j = 0; j < p; j++) {
                double sum = 0.0;
                for (size_t k = 0; k < n; k++) {
                    double a = get_value_at_index(intern, i * n + k);
                    double b = get_value_at_index(other_arr, k * p + j);
                    sum += a * b;
                }
                set_value_at_index(result, i * p + j, sum);
            }
        }
        
        RETURN_OBJ(&result->std);
    } else {
        zend_throw_exception(NULL, "Matrix multiplication only implemented for 2D arrays", 0);
        RETURN_THROWS();
    }
}

/* Helper to convert ndarray to PHP array recursively */
static void ndarray_to_array_recursive(numericphp_ndarray *arr, zval *result, size_t *indices, size_t dim, size_t *offset) {
    if (dim == arr->ndim - 1) {
        /* Last dimension - add values */
        for (size_t i = 0; i < arr->shape[dim]; i++) {
            add_next_index_double(result, get_value_at_index(arr, *offset));
            (*offset)++;
        }
    } else {
        /* Recursive case */
        for (size_t i = 0; i < arr->shape[dim]; i++) {
            zval sub_array;
            array_init(&sub_array);
            indices[dim] = i;
            ndarray_to_array_recursive(arr, &sub_array, indices, dim + 1, offset);
            add_next_index_zval(result, &sub_array);
        }
    }
}

/* NDArray::toArray */
PHP_METHOD(NumericPHP_NDArray, toArray) {
    ZEND_PARSE_PARAMETERS_NONE();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    array_init(return_value);
    
    if (intern->ndim == 1) {
        /* 1D array */
        for (size_t i = 0; i < intern->size; i++) {
            add_next_index_double(return_value, get_value_at_index(intern, i));
        }
    } else {
        /* Multi-dimensional array */
        size_t *indices = emalloc(sizeof(size_t) * intern->ndim);
        size_t offset = 0;
        ndarray_to_array_recursive(intern, return_value, indices, 0, &offset);
        efree(indices);
    }
}

/* NDArray::__toString */
PHP_METHOD(NumericPHP_NDArray, __toString) {
    ZEND_PARSE_PARAMETERS_NONE();
    
    numericphp_ndarray *intern = Z_NDARRAY_P(ZEND_THIS);
    
    /* Build the string manually */
    char buffer[512];
    int pos = snprintf(buffer, sizeof(buffer), "NDArray(shape=(");
    
    for (size_t i = 0; i < intern->ndim; i++) {
        if (i > 0) {
            pos += snprintf(buffer + pos, sizeof(buffer) - pos, ", ");
        }
        pos += snprintf(buffer + pos, sizeof(buffer) - pos, "%zu", intern->shape[i]);
    }
    
    pos += snprintf(buffer + pos, sizeof(buffer) - pos, "), dtype=%d)", intern->dtype);
    
    RETURN_STRINGL(buffer, pos);
}

PHP_FUNCTION(NumericPHP_test1)
{
	ZEND_PARSE_PARAMETERS_NONE();

	php_printf("The extension %s is loaded and working!\r\n", "numericphp");
}

PHP_FUNCTION(NumericPHP_test2)
{
	char *var = "World";
	size_t var_len = sizeof("World") - 1;
	zend_string *retval;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STRING(var, var_len)
	ZEND_PARSE_PARAMETERS_END();

	retval = strpprintf(0, "Hello %s", var);

	RETURN_STR(retval);
}

/* Operator overloading handler - PHP 8+ signature */
static int numericphp_ndarray_do_operation(zend_uchar opcode, zval *result, zval *op1, zval *op2)
{
	/* Check if op1 is an NDArray */
	if (Z_TYPE_P(op1) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(op1), numericphp_ndarray_ce)) {
		return FAILURE; /* Let PHP handle it */
	}
	
	numericphp_ndarray *arr1 = Z_NDARRAY_P(op1);
	numericphp_ndarray *result_arr = NULL;
	
	switch (opcode) {
		case ZEND_ADD: {
			/* $a + $b or $a + scalar */
			if (Z_TYPE_P(op2) == IS_OBJECT && instanceof_function(Z_OBJCE_P(op2), numericphp_ndarray_ce)) {
				/* Array + Array */
				numericphp_ndarray *arr2 = Z_NDARRAY_P(op2);
				if (arr1->size != arr2->size || arr1->ndim != arr2->ndim) {
					return FAILURE; /* Size mismatch */
				}
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, 
						get_value_at_index(arr1, i) + get_value_at_index(arr2, i));
				}
			} else {
				/* Array + Scalar */
				double scalar = zval_get_double(op2);
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, get_value_at_index(arr1, i) + scalar);
				}
			}
			break;
		}
		
		case ZEND_SUB: {
			/* $a - $b or $a - scalar */
			if (Z_TYPE_P(op2) == IS_OBJECT && instanceof_function(Z_OBJCE_P(op2), numericphp_ndarray_ce)) {
				/* Array - Array */
				numericphp_ndarray *arr2 = Z_NDARRAY_P(op2);
				if (arr1->size != arr2->size || arr1->ndim != arr2->ndim) {
					return FAILURE; /* Size mismatch */
				}
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, 
						get_value_at_index(arr1, i) - get_value_at_index(arr2, i));
				}
			} else {
				/* Array - Scalar */
				double scalar = zval_get_double(op2);
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, get_value_at_index(arr1, i) - scalar);
				}
			}
			break;
		}
		
		case ZEND_MUL: {
			/* $a * $b or $a * scalar */
			if (Z_TYPE_P(op2) == IS_OBJECT && instanceof_function(Z_OBJCE_P(op2), numericphp_ndarray_ce)) {
				/* Array * Array (element-wise) */
				numericphp_ndarray *arr2 = Z_NDARRAY_P(op2);
				if (arr1->size != arr2->size || arr1->ndim != arr2->ndim) {
					return FAILURE; /* Size mismatch */
				}
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, 
						get_value_at_index(arr1, i) * get_value_at_index(arr2, i));
				}
			} else {
				/* Array * Scalar */
				double scalar = zval_get_double(op2);
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, get_value_at_index(arr1, i) * scalar);
				}
			}
			break;
		}
		
		case ZEND_DIV: {
			/* $a / $b or $a / scalar */
			if (Z_TYPE_P(op2) == IS_OBJECT && instanceof_function(Z_OBJCE_P(op2), numericphp_ndarray_ce)) {
				/* Array / Array */
				numericphp_ndarray *arr2 = Z_NDARRAY_P(op2);
				if (arr1->size != arr2->size || arr1->ndim != arr2->ndim) {
					return FAILURE; /* Size mismatch */
				}
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, 
						get_value_at_index(arr1, i) / get_value_at_index(arr2, i));
				}
			} else {
				/* Array / Scalar */
				double scalar = zval_get_double(op2);
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, get_value_at_index(arr1, i) / scalar);
				}
			}
			break;
		}
		
		case ZEND_MOD: {
			/* $a % $b or $a % scalar */
			if (Z_TYPE_P(op2) == IS_OBJECT && instanceof_function(Z_OBJCE_P(op2), numericphp_ndarray_ce)) {
				/* Array % Array */
				numericphp_ndarray *arr2 = Z_NDARRAY_P(op2);
				if (arr1->size != arr2->size || arr1->ndim != arr2->ndim) {
					return FAILURE; /* Size mismatch */
				}
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, 
						fmod(get_value_at_index(arr1, i), get_value_at_index(arr2, i)));
				}
			} else {
				/* Array % Scalar */
				double scalar = zval_get_double(op2);
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, fmod(get_value_at_index(arr1, i), scalar));
				}
			}
			break;
		}
		
		case ZEND_POW: {
			/* $a ** $b or $a ** scalar */
			if (Z_TYPE_P(op2) == IS_OBJECT && instanceof_function(Z_OBJCE_P(op2), numericphp_ndarray_ce)) {
				/* Array ** Array */
				numericphp_ndarray *arr2 = Z_NDARRAY_P(op2);
				if (arr1->size != arr2->size || arr1->ndim != arr2->ndim) {
					return FAILURE; /* Size mismatch */
				}
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, 
						pow(get_value_at_index(arr1, i), get_value_at_index(arr2, i)));
				}
			} else {
				/* Array ** Scalar */
				double scalar = zval_get_double(op2);
				result_arr = numericphp_ndarray_create(arr1->shape, arr1->ndim, arr1->dtype);
				for (size_t i = 0; i < arr1->size; i++) {
					set_value_at_index(result_arr, i, pow(get_value_at_index(arr1, i), scalar));
				}
			}
			break;
		}
		
		default:
			return FAILURE; /* Operation not supported */
	}
	
	if (result_arr) {
		ZVAL_OBJ(result, &result_arr->std);
		return SUCCESS;
	}
	
	return FAILURE;
}

PHP_MINIT_FUNCTION(numericphp)
{
	/* Register NDArray class */
	zend_class_entry ce;
	INIT_NS_CLASS_ENTRY(ce, "NumericPHP", "NDArray", class_NumericPHP_NDArray_methods);
	numericphp_ndarray_ce = zend_register_internal_class(&ce);
	numericphp_ndarray_ce->create_object = numericphp_ndarray_create_object;
	
	/* Register constants */
	zend_declare_class_constant_long(numericphp_ndarray_ce, "INT8", sizeof("INT8")-1, NUMERICPHP_INT8);
	zend_declare_class_constant_long(numericphp_ndarray_ce, "INT16", sizeof("INT16")-1, NUMERICPHP_INT16);
	zend_declare_class_constant_long(numericphp_ndarray_ce, "INT32", sizeof("INT32")-1, NUMERICPHP_INT32);
	zend_declare_class_constant_long(numericphp_ndarray_ce, "INT64", sizeof("INT64")-1, NUMERICPHP_INT64);
	zend_declare_class_constant_long(numericphp_ndarray_ce, "FLOAT32", sizeof("FLOAT32")-1, NUMERICPHP_FLOAT32);
	zend_declare_class_constant_long(numericphp_ndarray_ce, "FLOAT64", sizeof("FLOAT64")-1, NUMERICPHP_FLOAT64);
	
	/* Setup object handlers */
	memcpy(&numericphp_ndarray_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	numericphp_ndarray_handlers.offset = XtOffsetOf(numericphp_ndarray, std);
	numericphp_ndarray_handlers.free_obj = numericphp_ndarray_free_obj;
	numericphp_ndarray_handlers.do_operation = numericphp_ndarray_do_operation;
	
	return SUCCESS;
}

PHP_RINIT_FUNCTION(numericphp)
{
#if defined(ZTS) && defined(COMPILE_DL_NUMERICPHP)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif

	return SUCCESS;
}

PHP_MINFO_FUNCTION(numericphp)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "numericphp support", "enabled");
	php_info_print_table_row(2, "numericphp version", PHP_NUMERICPHP_VERSION);
	php_info_print_table_end();
}

zend_module_entry numericphp_module_entry = {
	STANDARD_MODULE_HEADER,
	"numericphp",					/* Extension name */
	ext_functions,					/* zend_function_entry */
	PHP_MINIT(numericphp),			/* PHP_MINIT - Module initialization */
	NULL,							/* PHP_MSHUTDOWN - Module shutdown */
	PHP_RINIT(numericphp),			/* PHP_RINIT - Request initialization */
	NULL,							/* PHP_RSHUTDOWN - Request shutdown */
	PHP_MINFO(numericphp),			/* PHP_MINFO - Module info */
	PHP_NUMERICPHP_VERSION,		/* Version */
	STANDARD_MODULE_PROPERTIES
};

#ifdef COMPILE_DL_NUMERICPHP
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(numericphp)
#endif
