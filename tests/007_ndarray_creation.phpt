--TEST--
NDArray creation functions (arange, linspace)
--EXTENSIONS--
numericphp
--FILE--
<?php
use NumericPHP\NDArray;

// Test arange
$arr1 = NDArray::arange(0, 5);
var_dump($arr1->toArray());

$arr2 = NDArray::arange(1, 10, 2);
var_dump($arr2->toArray());

$arr3 = NDArray::arange(0, 1, 0.2);
var_dump($arr3->toArray());

// Test linspace
$arr4 = NDArray::linspace(0, 1, 5);
var_dump($arr4->toArray());

$arr5 = NDArray::linspace(0, 10, 11);
var_dump($arr5->toArray());

?>
--EXPECTF--
array(5) {
  [0]=>
  float(0)
  [1]=>
  float(1)
  [2]=>
  float(2)
  [3]=>
  float(3)
  [4]=>
  float(4)
}
array(5) {
  [0]=>
  float(1)
  [1]=>
  float(3)
  [2]=>
  float(5)
  [3]=>
  float(7)
  [4]=>
  float(9)
}
array(5) {
  [0]=>
  float(0)
  [1]=>
  float(0.2)
  [2]=>
  float(0.4)
  [3]=>
  float(0.6%s)
  [4]=>
  float(0.8)
}
array(5) {
  [0]=>
  float(0)
  [1]=>
  float(0.25)
  [2]=>
  float(0.5)
  [3]=>
  float(0.75)
  [4]=>
  float(1)
}
array(11) {
  [0]=>
  float(0)
  [1]=>
  float(1)
  [2]=>
  float(2)
  [3]=>
  float(3)
  [4]=>
  float(4)
  [5]=>
  float(5)
  [6]=>
  float(6)
  [7]=>
  float(7)
  [8]=>
  float(8)
  [9]=>
  float(9)
  [10]=>
  float(10)
}
