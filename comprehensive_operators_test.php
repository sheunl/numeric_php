<?php
/**
 * Comprehensive Operator Overloading Test for NumericPHP
 */

use NumericPHP\NDArray;

echo "=== NumericPHP Operator Overloading Demo ===\n\n";

// Create test arrays
$a = new NDArray([1, 2, 3, 4]);
$b = new NDArray([10, 20, 30, 40]);

echo "Array a: " . $a . "\n";
echo "Array b: " . $b . "\n\n";

// 1. Addition
echo "1. ADDITION (+)\n";
echo "   a + b:\n";
$result = $a + $b;
print_r($result->toArray());

echo "   a + 5:\n";
$result = $a + 5;
print_r($result->toArray());
echo "\n";

// 2. Subtraction
echo "2. SUBTRACTION (-)\n";
echo "   b - a:\n";
$result = $b - $a;
print_r($result->toArray());

echo "   a - 1:\n";
$result = $a - 1;
print_r($result->toArray());
echo "\n";

// 3. Multiplication
echo "3. MULTIPLICATION (*)\n";
echo "   a * b (element-wise):\n";
$result = $a * $b;
print_r($result->toArray());

echo "   a * 3:\n";
$result = $a * 3;
print_r($result->toArray());
echo "\n";

// 4. Division
echo "4. DIVISION (/)\n";
echo "   b / a:\n";
$result = $b / $a;
print_r($result->toArray());

echo "   b / 10:\n";
$result = $b / 10;
print_r($result->toArray());
echo "\n";

// 5. Modulo
echo "5. MODULO (%)\n";
$c = new NDArray([10, 15, 20, 25]);
echo "   c = " . $c . "\n";
echo "   c % 3:\n";
$result = $c % 3;
print_r($result->toArray());

$d = new NDArray([7, 7, 7, 7]);
echo "   c % d:\n";
$result = $c % $d;
print_r($result->toArray());
echo "\n";

// 6. Power
echo "6. POWER (**)\n";
echo "   a ** 2:\n";
$result = $a ** 2;
print_r($result->toArray());

$e = new NDArray([1, 2, 3, 4]);
$f = new NDArray([2, 2, 2, 2]);
echo "   e ** f:\n";
$result = $e ** $f;
print_r($result->toArray());
echo "\n";

// 7. Combined operations
echo "7. COMBINED OPERATIONS\n";
echo "   (a + b) * 2 - 5:\n";
$result = ($a + $b) * 2 - 5;
print_r($result->toArray());

echo "   a ** 2 + b / 10:\n";
$result = $a ** 2 + $b / 10;
print_r($result->toArray());
echo "\n";

// 8. 2D Arrays
echo "8. 2D ARRAYS\n";
$matrix1 = new NDArray([[1, 2], [3, 4]]);
$matrix2 = new NDArray([[5, 6], [7, 8]]);

echo "   matrix1:\n";
print_r($matrix1->toArray());
echo "   matrix2:\n";
print_r($matrix2->toArray());

echo "   matrix1 + matrix2:\n";
$result = $matrix1 + $matrix2;
print_r($result->toArray());

echo "   matrix1 * 2:\n";
$result = $matrix1 * 2;
print_r($result->toArray());
echo "\n";

echo "=== All Tests Completed Successfully! ===\n";
