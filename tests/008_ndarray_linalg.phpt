--TEST--
NDArray linear algebra operations
--EXTENSIONS--
numericphp
--FILE--
<?php
use NumericPHP\NDArray;

// Test dot product (1D)
$a = new NDArray([1, 2, 3]);
$b = new NDArray([4, 5, 6]);
$dot = $a->dot($b);
var_dump($dot);  // 1*4 + 2*5 + 3*6 = 4 + 10 + 18 = 32

// Test matrix multiplication (2D)
$m1 = new NDArray([[1, 2], [3, 4]]);
$m2 = new NDArray([[5, 6], [7, 8]]);
$result = $m1->matmul($m2);
var_dump($result->shape());
var_dump($result->toArray());
// [[1*5+2*7, 1*6+2*8], [3*5+4*7, 3*6+4*8]]
// [[19, 22], [43, 50]]

// Another matmul test
$m3 = new NDArray([[1, 2, 3], [4, 5, 6]]);
$m4 = new NDArray([[7, 8], [9, 10], [11, 12]]);
$result2 = $m3->matmul($m4);
var_dump($result2->shape());
var_dump($result2->toArray());
// [[1*7+2*9+3*11, 1*8+2*10+3*12], [4*7+5*9+6*11, 4*8+5*10+6*12]]
// [[58, 64], [139, 154]]

?>
--EXPECT--
float(32)
array(2) {
  [0]=>
  int(2)
  [1]=>
  int(2)
}
array(2) {
  [0]=>
  array(2) {
    [0]=>
    float(19)
    [1]=>
    float(22)
  }
  [1]=>
  array(2) {
    [0]=>
    float(43)
    [1]=>
    float(50)
  }
}
array(2) {
  [0]=>
  int(2)
  [1]=>
  int(2)
}
array(2) {
  [0]=>
  array(2) {
    [0]=>
    float(58)
    [1]=>
    float(64)
  }
  [1]=>
  array(2) {
    [0]=>
    float(139)
    [1]=>
    float(154)
  }
}
