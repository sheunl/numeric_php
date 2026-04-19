--TEST--
test2() Basic test
--EXTENSIONS--
numericphp
--FILE--
<?php
var_dump(NumericPHP\test2());
var_dump(NumericPHP\test2('PHP'));
?>
--EXPECT--
string(11) "Hello World"
string(9) "Hello PHP"
