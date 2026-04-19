--TEST--
Check if numericphp is loaded
--EXTENSIONS--
numericphp
--FILE--
<?php
echo 'The extension "numericphp" is available';
?>
--EXPECT--
The extension "numericphp" is available
