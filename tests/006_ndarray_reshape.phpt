--TEST--
NDArray reshape and transpose
--EXTENSIONS--
numericphp
--FILE--
<?php
use NumericPHP\NDArray;

// Test reshape
$arr = new NDArray([1, 2, 3, 4, 5, 6]);
var_dump($arr->shape());

$reshaped = $arr->reshape([2, 3]);
var_dump($reshaped->shape());
var_dump($reshaped->toArray());

$reshaped2 = $arr->reshape([3, 2]);
var_dump($reshaped2->shape());
var_dump($reshaped2->toArray());

// Test flatten
$arr2d = new NDArray([[1, 2], [3, 4]]);
$flat = $arr2d->flatten();
var_dump($flat->shape());
var_dump($flat->toArray());

// Test transpose
$arr3 = new NDArray([[1, 2, 3], [4, 5, 6]]);
$transposed = $arr3->transpose();
var_dump($transposed->shape());
var_dump($transposed->toArray());

?>
--EXPECT--
array(1) {
  [0]=>
  int(6)
}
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
    float(1)
    [1]=>
    float(2)
    [2]=>
    float(3)
  }
  [1]=>
  array(3) {
    [0]=>
    float(4)
    [1]=>
    float(5)
    [2]=>
    float(6)
  }
}
array(2) {
  [0]=>
  int(3)
  [1]=>
  int(2)
}
array(3) {
  [0]=>
  array(2) {
    [0]=>
    float(1)
    [1]=>
    float(2)
  }
  [1]=>
  array(2) {
    [0]=>
    float(3)
    [1]=>
    float(4)
  }
  [2]=>
  array(2) {
    [0]=>
    float(5)
    [1]=>
    float(6)
  }
}
array(1) {
  [0]=>
  int(4)
}
array(4) {
  [0]=>
  float(1)
  [1]=>
  float(2)
  [2]=>
  float(3)
  [3]=>
  float(4)
}
array(2) {
  [0]=>
  int(3)
  [1]=>
  int(2)
}
array(3) {
  [0]=>
  array(2) {
    [0]=>
    float(1)
    [1]=>
    float(4)
  }
  [1]=>
  array(2) {
    [0]=>
    float(2)
    [1]=>
    float(5)
  }
  [2]=>
  array(2) {
    [0]=>
    float(3)
    [1]=>
    float(6)
  }
}
