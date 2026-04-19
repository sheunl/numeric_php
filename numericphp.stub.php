<?php

/**
 * @generate-class-entries
 * @undocumentable
 */

namespace NumericPHP {

    class NDArray {
        /* Data type constants */
        /** @cvalue NUMERICPHP_INT8 */
        const int INT8 = UNKNOWN;
        /** @cvalue NUMERICPHP_INT16 */
        const int INT16 = UNKNOWN;
        /** @cvalue NUMERICPHP_INT32 */
        const int INT32 = UNKNOWN;
        /** @cvalue NUMERICPHP_INT64 */
        const int INT64 = UNKNOWN;
        /** @cvalue NUMERICPHP_FLOAT32 */
        const int FLOAT32 = UNKNOWN;
        /** @cvalue NUMERICPHP_FLOAT64 */
        const int FLOAT64 = UNKNOWN;

        /**
         * Create a new NDArray from array data
         */
        public function __construct(array $data, int $dtype = NDArray::FLOAT64) {}

        /**
         * Create an array filled with zeros
         */
        public static function zeros(array $shape, int $dtype = NDArray::FLOAT64): NDArray {}

        /**
         * Create an array filled with ones
         */
        public static function ones(array $shape, int $dtype = NDArray::FLOAT64): NDArray {}

        /**
         * Create evenly spaced values within a given interval
         */
        public static function arange(float $start, float $stop, float $step = 1.0, int $dtype = NDArray::FLOAT64): NDArray {}

        /**
         * Create evenly spaced numbers over a specified interval
         */
        public static function linspace(float $start, float $stop, int $num = 50, int $dtype = NDArray::FLOAT64): NDArray {}

        /**
         * Get the shape of the array
         */
        public function shape(): array {}

        /**
         * Get the number of dimensions
         */
        public function ndim(): int {}

        /**
         * Get the total number of elements
         */
        public function size(): int {}

        /**
         * Get the data type
         */
        public function dtype(): int {}

        /**
         * Reshape the array
         */
        public function reshape(array $newShape): NDArray {}

        /**
         * Flatten the array to 1D
         */
        public function flatten(): NDArray {}

        /**
         * Transpose the array
         */
        public function transpose(?array $axes = null): NDArray {}

        /**
         * Add arrays element-wise
         */
        public function add(NDArray|int|float $other): NDArray {}

        /**
         * Subtract arrays element-wise
         */
        public function subtract(NDArray|int|float $other): NDArray {}

        /**
         * Multiply arrays element-wise
         */
        public function multiply(NDArray|int|float $other): NDArray {}

        /**
         * Divide arrays element-wise
         */
        public function divide(NDArray|int|float $other): NDArray {}

        /**
         * Sum of array elements
         */
        public function sum(?int $axis = null): NDArray|int|float {}

        /**
         * Mean of array elements
         */
        public function mean(?int $axis = null): NDArray|float {}

        /**
         * Maximum of array elements
         */
        public function max(?int $axis = null): NDArray|int|float {}

        /**
         * Minimum of array elements
         */
        public function min(?int $axis = null): NDArray|int|float {}

        /**
         * Dot product of two arrays
         */
        public function dot(NDArray $other): NDArray|int|float {}

        /**
         * Matrix multiplication
         */
        public function matmul(NDArray $other): NDArray {}

        /**
         * Convert array to PHP array
         */
        public function toArray(): array {}

        /**
         * Get string representation
         */
        public function __toString(): string {}
    }

    function test1(): void {}

    function test2(string $str = ""): string {}
}
