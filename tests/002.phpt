--TEST--
test1() Basic test
--EXTENSIONS--
numericphp
--FILE--
<?php
$ret = NumericPHP\test1();

var_dump($ret);
?>
--EXPECT--
The extension numericphp is loaded and working!
NULL
