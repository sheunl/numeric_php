/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 581835e04ca4f2e99b775dea760478e4aa14add8 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_NumericPHP_test1, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_NumericPHP_test2, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, str, IS_STRING, 0, "\"\"")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_NumericPHP_NDArray___construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, data, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, dtype, IS_LONG, 0, "NumericPHP\\NDArray::FLOAT64")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NumericPHP_NDArray_zeros, 0, 1, NumericPHP\\\116DArray, 0)
	ZEND_ARG_TYPE_INFO(0, shape, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, dtype, IS_LONG, 0, "NumericPHP\\NDArray::FLOAT64")
ZEND_END_ARG_INFO()

#define arginfo_class_NumericPHP_NDArray_ones arginfo_class_NumericPHP_NDArray_zeros

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NumericPHP_NDArray_arange, 0, 2, NumericPHP\\\116DArray, 0)
	ZEND_ARG_TYPE_INFO(0, start, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, stop, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, step, IS_DOUBLE, 0, "1.0")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, dtype, IS_LONG, 0, "NumericPHP\\NDArray::FLOAT64")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NumericPHP_NDArray_linspace, 0, 2, NumericPHP\\\116DArray, 0)
	ZEND_ARG_TYPE_INFO(0, start, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, stop, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, num, IS_LONG, 0, "50")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, dtype, IS_LONG, 0, "NumericPHP\\NDArray::FLOAT64")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NumericPHP_NDArray_shape, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NumericPHP_NDArray_ndim, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NumericPHP_NDArray_size arginfo_class_NumericPHP_NDArray_ndim

#define arginfo_class_NumericPHP_NDArray_dtype arginfo_class_NumericPHP_NDArray_ndim

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NumericPHP_NDArray_reshape, 0, 1, NumericPHP\\\116DArray, 0)
	ZEND_ARG_TYPE_INFO(0, newShape, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NumericPHP_NDArray_flatten, 0, 0, NumericPHP\\\116DArray, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NumericPHP_NDArray_transpose, 0, 0, NumericPHP\\\116DArray, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, axes, IS_ARRAY, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NumericPHP_NDArray_add, 0, 1, NumericPHP\\\116DArray, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, other, NumericPHP\\\116DArray, MAY_BE_LONG|MAY_BE_DOUBLE, NULL)
ZEND_END_ARG_INFO()

#define arginfo_class_NumericPHP_NDArray_subtract arginfo_class_NumericPHP_NDArray_add

#define arginfo_class_NumericPHP_NDArray_multiply arginfo_class_NumericPHP_NDArray_add

#define arginfo_class_NumericPHP_NDArray_divide arginfo_class_NumericPHP_NDArray_add

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_class_NumericPHP_NDArray_sum, 0, 0, NumericPHP\\\116DArray, MAY_BE_LONG|MAY_BE_DOUBLE)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, axis, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_class_NumericPHP_NDArray_mean, 0, 0, NumericPHP\\\116DArray, MAY_BE_DOUBLE)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, axis, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_class_NumericPHP_NDArray_max arginfo_class_NumericPHP_NDArray_sum

#define arginfo_class_NumericPHP_NDArray_min arginfo_class_NumericPHP_NDArray_sum

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_class_NumericPHP_NDArray_dot, 0, 1, NumericPHP\\\116DArray, MAY_BE_LONG|MAY_BE_DOUBLE)
	ZEND_ARG_OBJ_INFO(0, other, NumericPHP\\\116DArray, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NumericPHP_NDArray_matmul, 0, 1, NumericPHP\\\116DArray, 0)
	ZEND_ARG_OBJ_INFO(0, other, NumericPHP\\\116DArray, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NumericPHP_NDArray_toArray arginfo_class_NumericPHP_NDArray_shape

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NumericPHP_NDArray___toString, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(NumericPHP_test1);
ZEND_FUNCTION(NumericPHP_test2);
ZEND_METHOD(NumericPHP_NDArray, __construct);
ZEND_METHOD(NumericPHP_NDArray, zeros);
ZEND_METHOD(NumericPHP_NDArray, ones);
ZEND_METHOD(NumericPHP_NDArray, arange);
ZEND_METHOD(NumericPHP_NDArray, linspace);
ZEND_METHOD(NumericPHP_NDArray, shape);
ZEND_METHOD(NumericPHP_NDArray, ndim);
ZEND_METHOD(NumericPHP_NDArray, size);
ZEND_METHOD(NumericPHP_NDArray, dtype);
ZEND_METHOD(NumericPHP_NDArray, reshape);
ZEND_METHOD(NumericPHP_NDArray, flatten);
ZEND_METHOD(NumericPHP_NDArray, transpose);
ZEND_METHOD(NumericPHP_NDArray, add);
ZEND_METHOD(NumericPHP_NDArray, subtract);
ZEND_METHOD(NumericPHP_NDArray, multiply);
ZEND_METHOD(NumericPHP_NDArray, divide);
ZEND_METHOD(NumericPHP_NDArray, sum);
ZEND_METHOD(NumericPHP_NDArray, mean);
ZEND_METHOD(NumericPHP_NDArray, max);
ZEND_METHOD(NumericPHP_NDArray, min);
ZEND_METHOD(NumericPHP_NDArray, dot);
ZEND_METHOD(NumericPHP_NDArray, matmul);
ZEND_METHOD(NumericPHP_NDArray, toArray);
ZEND_METHOD(NumericPHP_NDArray, __toString);

static const zend_function_entry ext_functions[] = {
	ZEND_RAW_FENTRY(ZEND_NS_NAME("NumericPHP", "test1"), zif_NumericPHP_test1, arginfo_NumericPHP_test1, 0, NULL, NULL)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("NumericPHP", "test2"), zif_NumericPHP_test2, arginfo_NumericPHP_test2, 0, NULL, NULL)
	ZEND_FE_END
};

static const zend_function_entry class_NumericPHP_NDArray_methods[] = {
	ZEND_ME(NumericPHP_NDArray, __construct, arginfo_class_NumericPHP_NDArray___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, zeros, arginfo_class_NumericPHP_NDArray_zeros, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NumericPHP_NDArray, ones, arginfo_class_NumericPHP_NDArray_ones, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NumericPHP_NDArray, arange, arginfo_class_NumericPHP_NDArray_arange, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NumericPHP_NDArray, linspace, arginfo_class_NumericPHP_NDArray_linspace, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NumericPHP_NDArray, shape, arginfo_class_NumericPHP_NDArray_shape, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, ndim, arginfo_class_NumericPHP_NDArray_ndim, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, size, arginfo_class_NumericPHP_NDArray_size, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, dtype, arginfo_class_NumericPHP_NDArray_dtype, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, reshape, arginfo_class_NumericPHP_NDArray_reshape, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, flatten, arginfo_class_NumericPHP_NDArray_flatten, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, transpose, arginfo_class_NumericPHP_NDArray_transpose, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, add, arginfo_class_NumericPHP_NDArray_add, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, subtract, arginfo_class_NumericPHP_NDArray_subtract, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, multiply, arginfo_class_NumericPHP_NDArray_multiply, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, divide, arginfo_class_NumericPHP_NDArray_divide, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, sum, arginfo_class_NumericPHP_NDArray_sum, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, mean, arginfo_class_NumericPHP_NDArray_mean, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, max, arginfo_class_NumericPHP_NDArray_max, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, min, arginfo_class_NumericPHP_NDArray_min, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, dot, arginfo_class_NumericPHP_NDArray_dot, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, matmul, arginfo_class_NumericPHP_NDArray_matmul, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, toArray, arginfo_class_NumericPHP_NDArray_toArray, ZEND_ACC_PUBLIC)
	ZEND_ME(NumericPHP_NDArray, __toString, arginfo_class_NumericPHP_NDArray___toString, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NumericPHP_NDArray(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "NumericPHP", "NDArray", class_NumericPHP_NDArray_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);

	zval const_INT8_value;
	ZVAL_LONG(&const_INT8_value, NUMERICPHP_INT8);
	zend_string *const_INT8_name = zend_string_init_interned("INT8", sizeof("INT8") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_INT8_name, &const_INT8_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_INT8_name);

	zval const_INT16_value;
	ZVAL_LONG(&const_INT16_value, NUMERICPHP_INT16);
	zend_string *const_INT16_name = zend_string_init_interned("INT16", sizeof("INT16") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_INT16_name, &const_INT16_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_INT16_name);

	zval const_INT32_value;
	ZVAL_LONG(&const_INT32_value, NUMERICPHP_INT32);
	zend_string *const_INT32_name = zend_string_init_interned("INT32", sizeof("INT32") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_INT32_name, &const_INT32_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_INT32_name);

	zval const_INT64_value;
	ZVAL_LONG(&const_INT64_value, NUMERICPHP_INT64);
	zend_string *const_INT64_name = zend_string_init_interned("INT64", sizeof("INT64") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_INT64_name, &const_INT64_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_INT64_name);

	zval const_FLOAT32_value;
	ZVAL_LONG(&const_FLOAT32_value, NUMERICPHP_FLOAT32);
	zend_string *const_FLOAT32_name = zend_string_init_interned("FLOAT32", sizeof("FLOAT32") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_FLOAT32_name, &const_FLOAT32_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_FLOAT32_name);

	zval const_FLOAT64_value;
	ZVAL_LONG(&const_FLOAT64_value, NUMERICPHP_FLOAT64);
	zend_string *const_FLOAT64_name = zend_string_init_interned("FLOAT64", sizeof("FLOAT64") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_FLOAT64_name, &const_FLOAT64_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_FLOAT64_name);

	return class_entry;
}
