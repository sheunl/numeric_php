--TEST--
NDArray operator overloading
--EXTENSIONS--
numericphp
--FILE--
<?php
use NumericPHP\NDArray;

// Test addition operator
$a = new NDArray([1, 2, 3]);
$b = new NDArray([4, 5, 6]);
$c = $a + $b;
echo "Addition (array + array):\n";
var_dump($c->toArray());

// Test scalar addition
$d = $a + 10;
echo "Addition (array + scalar):\n";
var_dump($d->toArray());

// Test subtraction operator
$e = $b - $a;
echo "Subtraction (array - array):\n";
var_dump($e->toArray());

// Test scalar subtraction
$f = $b - 1;
echo "Subtraction (array - scalar):\n";
var_dump($f->toArray());

// Test multiplication operator
$g = $a * 2;
echo "Multiplication (array * scalar):\n";
var_dump($g->toArray());

// Test element-wise multiplication
$h = $a * $b;
echo "Multiplication (array * array):\n";
var_dump($h->toArray());

// Test division operator
$i = $b / 2;
echo "Division (array / scalar):\n";
var_dump($i->toArray());

// Test element-wise division
$j = $b / $a;
echo "Division (array / array):\n";
var_dump($j->toArray());

// Test modulo operator
$k = new NDArray([10, 15, 20]);
$l = $k % 3;
echo "Modulo (array % scalar):\n";
var_dump($l->toArray());

// Test power operator
$m = $a ** 2;
echo "Power (array ** scalar):\n";
var_dump($m->toArray());

// Test combined operations
$n = ($a + $b) * 2 - 5;
echo "Combined operations:\n";
var_dump($n->toArray());

// Test 2D arrays
$matrix1 = new NDArray([[1, 2], [3, 4]]);
$matrix2 = new NDArray([[5, 6], [7, 8]]);
$matrix3 = $matrix1 + $matrix2;
echo "2D array addition:\n";
var_dump($matrix3->toArray());

?>
--EXPECT--
Addition (array + array):
array(3) {
  [0]=>
  float(5)
  [1]=>
  float(7)
  [2]=>
  float(9)
}
Addition (array + scalar):
array(3) {
  [0]=>
  float(11)
  [1]=>
  float(12)
  [2]=>
  float(13)
}
Subtraction (array - array):
array(3) {
  [0]=>
  float(3)
  [1]=>
  float(3)
  [2]=>
  float(3)
}
Subtraction (array - scalar):
array(3) {
  [0]=>
  float(3)
  [1]=>
  float(4)
  [2]=>
  float(5)
}
Multiplication (array * scalar):
array(3) {
  [0]=>
  float(2)
  [1]=>
  float(4)
  [2]=>
  float(6)
}
Multiplication (array * array):
array(3) {
  [0]=>
  float(4)
  [1]=>
  float(10)
  [2]=>
  float(18)
}
Division (array / scalar):
array(3) {
  [0]=>
  float(2)
  [1]=>
  float(2.5)
  [2]=>
  float(3)
}
Division (array / array):
array(3) {
  [0]=>
  float(4)
  [1]=>
  float(2.5)
  [2]=>
  float(2)
}
Modulo (array % scalar):
array(3) {
  [0]=>
  float(1)
  [1]=>
  float(0)
  [2]=>
  float(2)
}
Power (array ** scalar):
array(3) {
  [0]=>
  float(1)
  [1]=>
  float(4)
  [2]=>
  float(9)
}
Combined operations:
array(3) {
  [0]=>
  float(5)
  [1]=>
  float(9)
  [2]=>
  float(13)
}
2D array addition:
array(2) {
  [0]=>
  array(2) {
    [0]=>
    float(6)
    [1]=>
    float(8)
  }
  [1]=>
  array(2) {
    [0]=>
    float(10)
    [1]=>
    float(12)
  }
}
