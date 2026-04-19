--TEST--
NDArray arithmetic operations
--EXTENSIONS--
numericphp
--FILE--
<?php
use NumericPHP\NDArray;

// Test addition
$a = new NDArray([1, 2, 3]);
$b = new NDArray([4, 5, 6]);
$c = $a->add($b);
var_dump($c->toArray());

// Test scalar addition
$d = $a->add(10);
var_dump($d->toArray());

// Test subtraction
$e = $b->subtract($a);
var_dump($e->toArray());

// Test multiplication
$f = $a->multiply(2);
var_dump($f->toArray());

// Test division
$g = $b->divide(2);
var_dump($g->toArray());

// Test element-wise multiplication
$h = $a->multiply($b);
var_dump($h->toArray());

?>
--EXPECT--
array(3) {
  [0]=>
  float(5)
  [1]=>
  float(7)
  [2]=>
  float(9)
}
array(3) {
  [0]=>
  float(11)
  [1]=>
  float(12)
  [2]=>
  float(13)
}
array(3) {
  [0]=>
  float(3)
  [1]=>
  float(3)
  [2]=>
  float(3)
}
array(3) {
  [0]=>
  float(2)
  [1]=>
  float(4)
  [2]=>
  float(6)
}
array(3) {
  [0]=>
  float(2)
  [1]=>
  float(2.5)
  [2]=>
  float(3)
}
array(3) {
  [0]=>
  float(4)
  [1]=>
  float(10)
  [2]=>
  float(18)
}
