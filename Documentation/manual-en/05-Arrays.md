# 5\. Arrays and data

An array holds many values under one name. Numeric arrays are written `a(...)`,
string arrays `a$(...)`.

## dim

`dim` creates an array, or enlarges an existing one. Its arguments are the
highest index for each dimension, and indices start at 0, so `dim a(5)` leaves
you with the elements `a(0)` to `a(5)` — six of them. Elements start as 0 or `""`
.

```basic
dim a(5)
for i = 1 to 5
    a(i) = i * i
next i
print a(1), a(5)
```
Several arrays may be created on one line, and arrays may have up to ten
dimensions:

```basic
dim a(10, 20), names$(5)
a(3, 4) = 12
names$(0) = "zero"
print a(3, 4), names$(0)
```
We advise against using too many dimensions. Computers have no problem dealing
with many dimensions, but human beings do. 

This represents a one-dimensional array: `dim a(12)`

![An array with a single dimension](../manual-images/5.0.png)

Our old friend the spreadsheet illustrates the two-dimensionsl array: `dim
a(1000, 3000`)

![2-dimensional array](../manual-images/5.1.png)

Even three dimensions we can handle: `dim a(6,10,5)`

![a three-dimensionsl spreadsheet](../manual-images/5.2.png)

But after that, what do things look like? If you can't visualize it, you can't
program it. And you certainly can't debug it. So even if RenkuBASIC can handle
ten-dimensional arrays, trust us, you cannot. 

`dim` can only enlarge. Calling it again with a larger size keeps the old values
and fills the new elements with 0 or `""`; calling it with a smaller size does
nothing. The number of dimensions of an existing array cannot be changed. `redim`
is an exact synonym for `dim`.

```basic
dim a(5)
a(3) = 99
dim a(8)
print a(3), a(8)
```
Prints `99 0`.

Inside a subroutine, `local a(5)` or `static a(5)` creates a local array without `
dim` (see [chapter 4](04-Loops_and-conditions.md#subroutines)).

## Array references

`a()` with empty parentheses refers to the array as a whole. Pass an array
reference to a subroutine and the subroutine works on the caller's array, not
on a copy, so it can change the elements. This is also the only way a
subroutine can return several values.

```basic
dim n(5)
fill(n())
print n(1), n(5)

sub fill(arr())
    local i
    for i = 1 to 5 : arr(i) = i : next i
end sub
```
## arraydim()

`n = arraydim(a())` returns the number of dimensions of an array: 1 for a
vector, 2 for a matrix, and so on.

```basic
dim a(10, 10), b(10)
print arraydim(a()), arraydim(b())
```
Prints `2 1`.

## arraysize()

`n = arraysize(a(), d)` returns the highest index in dimension `d` of the array.
For `dim a(10, 20)`, `arraysize(a(), 1)` is 10 and `arraysize(a(), 2)` is 20,
matching the numbers given to `dim`.

```basic
dim a(10, 20)
for i = 1 to arraysize(a(), 1)
    for j = 1 to arraysize(a(), 2)
        a(i, j) = i * j
    next j
next i
print a(10, 20)
```
## arrayerase()

`arrayerase(a())` deletes a whole array, freeing its memory. It reports `array
'a()' is Deleted` on the standard output.

```basic
dim a(5)
a(1) = 1
arrayerase(a())
print "array removed"
```
Only whole arrays can be erased this way; individual elements cannot be
removed. Set an element to 0 or `""` to clear it.

## Stored data: data and read

`data` stores literal values in the program; `read` takes them back, one
variable at a time, in the order they appear. Numbers and strings may be mixed
in one `data` statement, and a program may contain as many `data` statements as
it likes.

```basic
read name$, age
print name$, " is ", age

data "Ada", 36
```
`read` can fill array elements too. This is the classic way to load a table into
an array:

```basic
dim prime(5)
for i = 1 to 5 : read prime(i) : next i
print prime(5)

data 2, 3, 5, 7, 11
```
`read` and `data` must agree in type: reading a number into a string variable or
the reverse is an error. When the data run out, `read` produces a warning or an
error and the variable is left at 0 or `""`.

## restore

`restore` moves the data pointer back to the beginning, so the next `read`
starts at the first `data` statement again. With a label, reading starts at the
first `data` statement after that label, which allows several independent data
sets in one program.

```basic
for pass = 1 to 2
    restore
    read a, b
    print a, b
next pass

data 1, 2
```
With labels:

```basic
restore german
read one, one$
print one, one$
end

label german
data 1, "eins"
```
Element 0 of an array is a normal element. The string functions `token()` and `
split()` (see [chapter 3](03-Strings.md#token)) resize the array they are given
and leave element 0 unused, so loops over their results start at 1.

