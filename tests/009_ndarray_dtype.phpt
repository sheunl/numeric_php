--TEST--
NDArray data types and string representation
--EXTENSIONS--
numericphp
--FILE--
<?php
use NumericPHP\NDArray;

// Test different data types
$float64 = new NDArray([1.5, 2.5, 3.5], NDArray::FLOAT64);
var_dump($float64->dtype());

$float32 = new NDArray([1, 2, 3], NDArray::FLOAT32);
var_dump($float32->dtype());

$int32 = new NDArray([1, 2, 3], NDArray::INT32);
var_dump($int32->dtype());

// Test toString
$arr = new NDArray([[1, 2], [3, 4]]);
echo $arr . "\n";

$arr2 = NDArray::ones([3, 4, 5]);
echo $arr2 . "\n";

?>
--EXPECT--
int(5)
int(4)
int(2)
NDArray(shape=(2, 2), dtype=5)
NDArray(shape=(3, 4, 5), dtype=5)
