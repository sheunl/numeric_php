# NumericPHP

NumPy-inspired PHP extension providing powerful N-dimensional arrays (NDArray/Tensor) for numeric and scientific computing in PHP.

## Features

- **N-dimensional arrays**: Support for multi-dimensional arrays with flexible shapes
- **Multiple data types**: INT8, INT16, INT32, INT64, FLOAT32, FLOAT64
- **Array creation**: zeros, ones, arange, linspace
- **Arithmetic operations**: Element-wise and scalar operations (add, subtract, multiply, divide)
- **Aggregation functions**: sum, mean, max, min
- **Reshaping**: reshape, flatten, transpose
- **Linear algebra**: dot product, matrix multiplication (matmul)
- **Memory efficient**: Direct memory manipulation in C for performance

## Installation

### Requirements
- PHP 8.3 or higher
- GCC or compatible C compiler
- phpize and php-dev packages

### Build from source

```bash
phpize
./configure --enable-numericphp
make
make test
sudo make install
```

### Enable the extension

Add to your `php.ini`:
```ini
extension=numericphp.so
```

Or load it at runtime:
```php
<?php
dl('numericphp.so');
```

## Quick Start

```php
<?php
use NumericPHP\NDArray;

// Create arrays
$arr = new NDArray([1, 2, 3, 4, 5]);
$matrix = new NDArray([[1, 2, 3], [4, 5, 6]]);

// Array creation functions
$zeros = NDArray::zeros([3, 4]);
$ones = NDArray::ones([2, 2]);
$range = NDArray::arange(0, 10, 2);
$linspace = NDArray::linspace(0, 1, 5);

// Properties
echo $arr->ndim();    // 1
print_r($arr->shape()); // [5]
echo $arr->size();    // 5

// Arithmetic
$a = new NDArray([1, 2, 3]);
$b = new NDArray([4, 5, 6]);
$sum = $a->add($b);           // [5, 7, 9]
$product = $a->multiply(2);   // [2, 4, 6]

// Aggregations
echo $a->sum();   // 6
echo $a->mean();  // 2
echo $a->max();   // 3

// Reshaping
$reshaped = $arr->reshape([5, 1]);
$flat = $matrix->flatten();
$transposed = $matrix->transpose();

// Linear algebra
$dot = $a->dot($b);        // Dot product: 32
$m1 = new NDArray([[1, 2], [3, 4]]);
$m2 = new NDArray([[5, 6], [7, 8]]);
$result = $m1->matmul($m2); // Matrix multiplication
```

## API Reference

### Class: NumericPHP\NDArray

#### Constants
- `NDArray::INT8` - 8-bit integer
- `NDArray::INT16` - 16-bit integer
- `NDArray::INT32` - 32-bit integer
- `NDArray::INT64` - 64-bit integer
- `NDArray::FLOAT32` - 32-bit float
- `NDArray::FLOAT64` - 64-bit float (default)

#### Constructor
```php
new NDArray(array $data, int $dtype = NDArray::FLOAT64)
```

#### Static Creation Methods
- `NDArray::zeros(array $shape, int $dtype = FLOAT64): NDArray`
- `NDArray::ones(array $shape, int $dtype = FLOAT64): NDArray`
- `NDArray::arange(float $start, float $stop, float $step = 1.0, int $dtype = FLOAT64): NDArray`
- `NDArray::linspace(float $start, float $stop, int $num = 50, int $dtype = FLOAT64): NDArray`

#### Properties
- `shape(): array` - Get array dimensions
- `ndim(): int` - Get number of dimensions
- `size(): int` - Get total number of elements
- `dtype(): int` - Get data type

#### Reshaping
- `reshape(array $newShape): NDArray` - Reshape array
- `flatten(): NDArray` - Flatten to 1D
- `transpose(?array $axes = null): NDArray` - Transpose array (2D only currently)

#### Arithmetic Operations
- `add(NDArray|int|float $other): NDArray` - Element-wise addition
- `subtract(NDArray|int|float $other): NDArray` - Element-wise subtraction
- `multiply(NDArray|int|float $other): NDArray` - Element-wise multiplication
- `divide(NDArray|int|float $other): NDArray` - Element-wise division

#### Aggregation Functions
- `sum(?int $axis = null): NDArray|int|float` - Sum of elements
- `mean(?int $axis = null): NDArray|float` - Mean of elements
- `max(?int $axis = null): NDArray|int|float` - Maximum value
- `min(?int $axis = null): NDArray|int|float` - Minimum value

#### Linear Algebra
- `dot(NDArray $other): NDArray|int|float` - Dot product (1D vectors)
- `matmul(NDArray $other): NDArray` - Matrix multiplication (2D matrices)

#### Conversion
- `toArray(): array` - Convert to PHP array
- `__toString(): string` - String representation

## Examples

See [example.php](example.php) for comprehensive usage examples.

## Performance Considerations

- All operations are performed in C for maximum performance
- Memory is contiguous and cache-friendly (row-major order)
- No PHP array overhead for numerical computations
- Future optimizations planned:
  - SIMD vectorization (SSE, AVX)
  - OpenMP parallelization
  - GPU support (CUDA/OpenCL)
  - Integration with BLAS/LAPACK

## Roadmap

### Planned Features
- [ ] Broadcasting support
- [ ] Fancy indexing (boolean and integer arrays)
- [ ] Universal functions (ufuncs)
- [ ] More linear algebra operations (SVD, eigenvalues, etc.)
- [ ] Statistical functions
- [ ] FFT operations
- [ ] Memory-mapped arrays
- [ ] Serialization/deserialization
- [ ] Interoperability with NumPy

## Contributing

Contributions are welcome! Please feel free to submit issues and pull requests.

## License

BSD-3-Clause

## Credits

Inspired by NumPy and designed for high-performance numerical computing in PHP. 