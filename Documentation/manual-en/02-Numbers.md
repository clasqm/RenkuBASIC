# 2\. Numbers

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


RenkuBASIC has one kind of number variable: a double-precision floating-point
value (What that means you can look up in a C manual. Let's just say that it is
more than enough for our purposes). Integer arithmetic, fractions, trigonometry
and bit operations all work on the same values; functions that need an integer
(the bit functions, for instance) convert their argument silently.

The implication is that there's little point shoehorning your numbers into
integer format - your program will not save memory or run faster. If you are
used to indicating integer variables with the % symbol you can do that, but it
will just be a little reminder to yourself. A wayward division can un-integer
your variable while leaving the % in place.

## Arithmetic operators


|Operator|Meaning              |Example        |
|---|---|---|
|`\+`   |addition             |`print 2 + 3`  |
|`\-`   |subtraction, negation|`print 5 - 2, -7`|
|`*`    |multiplication       |`print 3 * 4`  |
|`/`     |division             |`print 7 / 2`  |
|`^` or `**`|exponentiation       |`print 2 ^ 10` |

`/` always produces a fraction: `7/2` is 3.5, not 3. Use `int()` or `floor()` to
get a whole number.

```basic
print 2 + 3, 10 - 4, 6 * 7, 7 / 2, 2 ^ 8
```
The result is `5 6 42 3.5 256`.

Exponentiation only produces a result when that result is a real number: the
power of a negative number with a fractional exponent is not computed.
Fractional exponents are a way to take roots, so `x ^ 0.5` is the square root of `
x`:

```basic
print 9 ^ 0.5, 27 ^ (1/3)
```
The usual precedence applies: exponentiation first, then negation, then `*` and `
/`, then `\\+` and `\\-`; parentheses override it.

```basic
print 2 + 3 * 4, (2 + 3) * 4
```
## Comparison operators

Comparisons produce 1 when true and 0 when false, and may be used anywhere a
number may be used.


|Operator    |Meaning                                                        |
|---|---|
|`=`         |equal (in an expression; `=` at the start of a statement assigns)|
|`<>`        |not equal                                                      |
|`<`, `>`, `<=`, `>=`|less, greater, less or equal, greater or equal                 |

```basic
print 2 = 2, 2 <> 2, 3 < 4, 3 >= 4
```
This prints `1 0 1 0`.

## Logical operators

`and`, `or` and `not` work on conditions. `and` and `or` use logical shortcuts:
evaluation stops as soon as the answer is known.

```basic
a = 0
if (a <> 0 and 10 / a > 2) print "impossible"
print "no division by zero happened"
```
RenkuBASIC recognizes the old `let` keyword: `a = 0` and `let a = 0` are
identical in function. But that looks terribly old-fashioned these days.

For another thing, we all like neat, organised code, but RenkuBASIC doesn't
care if there are spaces around the = symbol. Bash programmers just let off an
enormous sigh of relief.

**Constants**

### pi

The constant 3.14159265359. It is a constant, not a function: write `pi`, not `
pi()`, and do not assign to it.

```basic
print "The sine of 30 degrees is ", sin(30 * pi / 180)
```
### euler

The constant 2.71828182864, the base of the natural logarithm.

```basic
print euler
```
## Rounding and whole numbers

### abs()

`y = abs(x)` returns the absolute value of `x`.

```basic
print abs(-2), abs(2)
```
Prints `2 2`.

### sig()

`y = sig(x)` returns 1, -1 or 0, according to the sign of `x`.

```basic
print sig(-3), sig(0), sig(3)
```
### int()

`y = int(x)` returns the integer part of `x`, discarding the fraction and
rounding towards zero, so `int(-2.5)` is -2.

```basic
print int(2.5), int(-2.3)
```
### frac()

`y = frac(x)` returns the fractional part of `x`, i.e. `x - int(x)`.

```basic
for a = 1 to 3
    print frac(sqr(a))
next a
```
### floor()

`y = floor(x)` returns the largest integer that is not greater than `x`. For
negative numbers this differs from `int()`: `floor(-1.5)` is -2.

```basic
print int(-1.5), floor(-1.5)
```
Prints `\-1 -2`.

### ceil()

`y = ceil(x)` returns the smallest integer that is not less than `x`.

```basic
print ceil(1.5), ceil(2)
```
Prints `2 2`.

### round()

`y = round(x)` returns the nearest integer, with halves rounded away from zero,
so `round(2.5)` is 3 and `round(-2.5)` is -3.

```basic
print round(2.3), round(2.5), round(-2.5)
```
## Powers and roots

### sqr()

`y = sqr(x)` returns the square of `x`, the same as `x ^ 2`.

```basic
for a = 1 to 3
    print a, sqr(a)
next a
```
### sqrt()

`y = sqrt(x)` returns the square root of `x`, the same as `x ^ 0.5`.

```basic
for a = 1 to 3
    print a, sqrt(a)
next a
```
## Trigonometry

All trigonometric functions take and return radians, not degrees. Multiply by 
`pi / 180` to convert degrees to radians.

### sin() and cos()

`y = sin(angle)` and `y = cos(angle)` return the sine and cosine of an angle in
radians.

```basic
for d = 0 to 90 step 30
    print d, sin(d * pi / 180), cos(d * pi / 180)
next d
```
### tan()

`y = tan(angle)` returns the tangent of an angle in radians.

```basic
print tan(45 * pi / 180)
```
### asin(), acos() and atan()

These are the inverse functions: they return the angle (in radians) whose sine,
cosine or tangent is the argument.

`atan()` has a two-argument form. `atan(y, x)` returns the angle of the point `
(x, y)`, in the range `\\-pi` to `pi`, whereas `atan(y/x)` is limited to `\\-pi/2`
to `pi/2`.

```basic
print asin(0.5), acos(0.5), atan(1)
print atan(-0, -1), atan(-0, 1)
```
### exp() and log()

`exp(x)` returns `e` raised to the power `x`; `log(x)` returns the natural
logarithm, and `log(x, base)` the logarithm to another base.

```basic
print exp(1), log(euler), log(8, 2)
```
Prints `2.71828 1 3`.

## Maximum, minimum and remainder

### max() and min()

`max(a, b)` and `min(a, b)` return the larger and the smaller of their two
arguments.

```basic
print max(3, 7), min(3, 7)
```
### mod()

`mod(a, b)` returns the remainder of the division `a / b`. For positive numbers
it is the same as `a - b * int(a / b)`.

```basic
for a = 1 to 6
    print a, mod(a, 3)
next a
```
## Random numbers

### ran()

`ran()` returns a random number from 0 up to, but not including, 1. `ran(n)`
returns one from 0 up to, but not including, `n`.

```basic
for a = 1 to 3
    print ran(), int(ran(100))
next a
```
The sequence is seeded from the clock when the program starts, so every run
differs.

## Bit operations

The bit functions convert their arguments to 32-bit integers and work on their
binary representation.

### and(), or(), xor() and eor()

```basic
print and(6, 3), or(6, 3), xor(7, 4)
```
Prints `2 7 3`. `eor()` is another name for `xor()`.

### bitnot()

`bitnot(x)` inverts every bit of `x`.

```basic
print bin$(bitnot(17))
```
### shl() and shr()

`shl(x, n)` shifts `x` `n` bits to the left, filling with zeroes, which is a
multiplication by 2^n. `shr(x, n)` shifts to the right, discarding the bits that
fall off.

```basic
for i = 0 to 5
    print shl(1, i), shr(32, i)
next i
```
## Number conversion

### bin$()

`bin$(n)` returns the binary representation of a number as a string. Negative
numbers get a leading `\-`.

```basic
for a = 1 to 5
    print a, bin$(a)
next a
```
### hex$()

`hex$(n)` returns the hexadecimal representation of a number.

```basic
print hex$(255), hex$(4095)
```
### dec()

`dec(s$)` converts a hexadecimal string to a number, and `dec(s$, 2)` a binary
string. Only bases 2 and 16 are supported.

```basic
print dec("ff"), dec("1010", 2)
```
Prints `255 10`.

### str$() and val()

`str$(n)` converts a number to a string and `val(s$)` converts the leading
number in a string to a number. They are described with the other string
functions in [chapter 3](03-Strings.html).

## Printing numbers

`print` prints a number without trailing zeroes and with as many digits as the
value needs; very large and very small values switch to exponent notation. To
control the format, use `print using` (see 
[chapter 7](07-Console_printing.html#print-using)).

```basic
print 1/3, 1e20, 1e-20
```

---------------------------------------------------------------

[Return to Index](./index.html)


