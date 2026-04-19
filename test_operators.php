<?php
/**
 * Test operator overloading
 */

use NumericPHP\NDArray;

echo "=== Testing Operator Overloading ===\n\n";

$a = new NDArray([1, 2, 3]);
$b = new NDArray([4, 5, 6]);

echo "Array a: " . $a . "\n";
echo "Array b: " . $b . "\n\n";

echo "Testing + operator:\n";
try {
    $c = $a + $b;
    echo "a + b = " . $c . "\n";
    print_r($c->toArray());
} catch (Exception $e) {
    echo "Error: " . $e->getMessage() . "\n";
}

echo "\nTesting - operator:\n";
try {
    $d = $b - $a;
    echo "b - a = " . $d . "\n";
    print_r($d->toArray());
} catch (Exception $e) {
    echo "Error: " . $e->getMessage() . "\n";
}

echo "\nTesting * operator:\n";
try {
    $e = $a * 2;
    echo "a * 2 = " . $e . "\n";
    print_r($e->toArray());
} catch (Exception $e) {
    echo "Error: " . $e->getMessage() . "\n";
}

echo "\nTesting / operator:\n";
try {
    $f = $b / 2;
    echo "b / 2 = " . $f . "\n";
    print_r($f->toArray());
} catch (Exception $e) {
    echo "Error: " . $e->getMessage() . "\n";
}

echo "\nTesting scalar + operator:\n";
try {
    $g = $a + 10;
    echo "a + 10 = " . $g . "\n";
    print_r($g->toArray());
} catch (Exception $e) {
    echo "Error: " . $e->getMessage() . "\n";
}
