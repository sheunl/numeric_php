--TEST--
NDArray basic creation and properties
--EXTENSIONS--
numericphp
--FILE--
<?php
use NumericPHP\NDArray;

// Test constructor with 1D array
$arr1 = new NDArray([1, 2, 3, 4, 5]);
var_dump($arr1->shape());
var_dump($arr1->ndim());
var_dump($arr1->size());
var_dump($arr1->dtype());

// Test constructor with 2D array
$arr2 = new NDArray([[1, 2, 3], [4, 5, 6]]);
var_dump($arr2->shape());
var_dump($arr2->ndim());
var_dump($arr2->size());

// Test zeros
$zeros = NDArray::zeros([2, 3]);
var_dump($zeros->shape());
var_dump($zeros->toArray());

// Test ones
$ones = NDArray::ones([2, 2]);
var_dump($ones->toArray());

?>
--EXPECT--
array(1) {
  [0]=>
  int(5)
}
int(1)
int(5)
int(5)
array(2) {
  [0]=>
  int(2)
  [1]=>
  int(3)
}
int(2)
int(6)
array(2) {
  [0]=>
  int(2)
  [1]=>
  int(3)
}
array(2) {
  [0]=>
  array(3) {
    [0]=>
    float(0)
    [1]=>
    float(0)
    [2]=>
    float(0)
  }
  [1]=>
  array(3) {
    [0]=>
    float(0)
    [1]=>
    float(0)
    [2]=>
    float(0)
  }
}
array(2) {
  [0]=>
  array(2) {
    [0]=>
    float(1)
    [1]=>
    float(1)
  }
  [1]=>
  array(2) {
    [0]=>
    float(1)
    [1]=>
    float(1)
  }
}
