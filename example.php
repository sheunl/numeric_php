<?php
/**
 * NumericPHP NDArray Examples
 * 
 * This file demonstrates the usage of the NumericPHP extension
 */

use NumericPHP\NDArray;

echo "=== NumericPHP NDArray Extension Demo ===\n\n";

// 1. Creating arrays
echo "1. Creating Arrays:\n";
$arr1 = new NDArray([1, 2, 3, 4, 5]);
echo "1D Array: " . $arr1 . "\n";

$arr2 = new NDArray([[1, 2, 3], [4, 5, 6]]);
echo "2D Array: " . $arr2 . "\n";

$zeros = NDArray::zeros([2, 3]);
echo "Zeros: " . $zeros . "\n";

$ones = NDArray::ones([3, 2]);
echo "Ones: " . $ones . "\n";

$range = NDArray::arange(0, 10, 2);
echo "Arange: " . $range . "\n";

$linspace = NDArray::linspace(0, 1, 5);
echo "Linspace: " . $linspace . "\n\n";

// 2. Array properties
echo "2. Array Properties:\n";
echo "Shape: ";
print_r($arr2->shape());
echo "Dimensions: " . $arr2->ndim() . "\n";
echo "Size: " . $arr2->size() . "\n";
echo "Data type: " . $arr2->dtype() . "\n\n";

// 3. Arithmetic operations
echo "3. Arithmetic Operations:\n";
$a = new NDArray([1, 2, 3]);
$b = new NDArray([4, 5, 6]);

$sum = $a->add($b);
echo "Addition: ";
print_r($sum->toArray());

$product = $a->multiply(2);
echo "Scalar multiplication: ";
print_r($product->toArray());

$elementwise = $a->multiply($b);
echo "Element-wise multiplication: ";
print_r($elementwise->toArray());
echo "\n";

// 3b. Operator overloading
echo "3b. Operator Overloading (NEW!):\n";
$x = new NDArray([1, 2, 3]);
$y = new NDArray([10, 20, 30]);

echo "x + y: ";
$result = $x + $y;
print_r($result->toArray());

echo "y - x: ";
$result = $y - $x;
print_r($result->toArray());

echo "x * 5: ";
$result = $x * 5;
print_r($result->toArray());

echo "y / 10: ";
$result = $y / 10;
print_r($result->toArray());

echo "x ** 2: ";
$result = $x ** 2;
print_r($result->toArray());

echo "Combined: (x + 1) * 2: ";
$result = ($x + 1) * 2;
print_r($result->toArray());
echo "\n";

// 4. Aggregation functions
echo "4. Aggregation Functions:\n";
$data = new NDArray([1, 2, 3, 4, 5]);
echo "Sum: " . $data->sum() . "\n";
echo "Mean: " . $data->mean() . "\n";
echo "Max: " . $data->max() . "\n";
echo "Min: " . $data->min() . "\n\n";

// 5. Reshaping and transformation
echo "5. Reshaping and Transformation:\n";
$original = new NDArray([1, 2, 3, 4, 5, 6]);
echo "Original: " . $original . "\n";

$reshaped = $original->reshape([2, 3]);
echo "Reshaped to (2,3): " . $reshaped . "\n";

$flat = $reshaped->flatten();
echo "Flattened: " . $flat . "\n";

$matrix = new NDArray([[1, 2, 3], [4, 5, 6]]);
$transposed = $matrix->transpose();
echo "Transposed: " . $transposed . "\n";
echo "Transposed array: ";
print_r($transposed->toArray());
echo "\n";

// 6. Linear algebra
echo "6. Linear Algebra:\n";
$v1 = new NDArray([1, 2, 3]);
$v2 = new NDArray([4, 5, 6]);
echo "Dot product: " . $v1->dot($v2) . "\n";

$m1 = new NDArray([[1, 2], [3, 4]]);
$m2 = new NDArray([[5, 6], [7, 8]]);
$matmul = $m1->matmul($m2);
echo "Matrix multiplication result: ";
print_r($matmul->toArray());
echo "\n";

// 7. Different data types
echo "7. Data Types:\n";
$float64_arr = new NDArray([1.5, 2.5, 3.5], NDArray::FLOAT64);
echo "Float64: " . $float64_arr . "\n";

$int32_arr = new NDArray([10, 20, 30], NDArray::INT32);
echo "Int32: " . $int32_arr . "\n";

echo "\n=== Demo Complete ===\n";
