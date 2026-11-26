# Fraction implementation

`src.hpp` implements the interface from the supplied `frac.h`, using only
`<iostream>` and `<stdexcept>`. Each fraction is reduced by Euclid's algorithm,
has a positive denominator, and represents zero as `0/1`.

Arithmetic constructs and normalizes a new fraction before assignment, making
self-assignment operations safe and preserving the original value on division
by zero. The statement bounds pairwise products of reduced operands, so direct
cross multiplication is sufficient for arithmetic and comparisons.

Integer powers use binary exponentiation, invert the base for negative powers,
and handle the full signed `long long` exponent range via unsigned magnitude.
Zero to the zeroth power is one. Zero to a negative power throws
`divided_by_zero`. Conversions follow the explicit declarations in the template.

Normalization takes logarithmically many remainder operations. Exponentiation
takes logarithmically many fraction multiplications. Storage uses a constant
number of values of the supplied integer type.

## Local validation

```sh
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -fsanitize=undefined,address tests/fraction_test.cpp -o build/fraction_test
./build/fraction_test
```

Tests cover constructors, canonical output, arithmetic, aliasing, comparisons,
conversions, exceptions, exponent boundaries, and a custom integer class.
An exhaustive small-value loop checks comparison and arithmetic identities.
The supplied sample answer has a typo: after raising `36/1` to `-1`, the correct
result is `1/36`, as stated in the sample source comment, rather than `1296/1`.

The submission client originally lacked the `submit_code` method called by its
CLI. The method now posts the source and language to the problem submit endpoint
and records the returned submission ID using the existing logger.

## Judge result

- Submitted solution commit: `3402b389e58243d06a4cf7a9cf163b3c40ef17b0`.
- Submission ID: `879614`, problem `2558`, language `cpp`.
- Result: Accepted, 100/100, all 20 test points passed.
- Reported total time: 37 ms; peak memory: 4,227,072 bytes.
- The first API request timed out without returning an ID. A retry returned the
  accepted submission above. No further submissions were made.
