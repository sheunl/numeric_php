--TEST--
NDArray aggregation functions
--EXTENSIONS--
numericphp
--FILE--
<?php
use NumericPHP\NDArray;

$arr = new NDArray([1, 2, 3, 4, 5]);

// Test sum
$sum = $arr->sum();
var_dump($sum);

// Test mean
$mean = $arr->mean();
var_dump($mean);

// Test max
$max = $arr->max();
var_dump($max);

// Test min
$min = $arr->min();
var_dump($min);

// Test with 2D array
$arr2d = new NDArray([[1, 2, 3], [4, 5, 6]]);
var_dump($arr2d->sum());
var_dump($arr2d->mean());
var_dump($arr2d->max());
var_dump($arr2d->min());

?>
--EXPECT--
float(15)
float(3)
float(5)
float(1)
float(21)
float(3.5)
float(6)
float(1)
