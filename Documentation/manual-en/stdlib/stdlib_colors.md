# Color-related subroutines

**Subroutines that manipulate text and colors beyond what `RenkuBASIC` can easily do.**

To use this library put the following command early in your code:  
`import stdlib_color`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------

## Bold()

Toggle Bold mode ON and OFF

**Usage**: `Bold(mode)`

+ `mode`: 1 for ON, 0 (or omitted) for OFF

**WARNING**:  Bold text is not enabled by default in RenkuOS Terminal's settings.

## ClearToBlack()

Clear the screen to black - note that subsequent writes will be in the 
default colours for that terminal unless you take care to use 
specific PRINT COLOR instructions.

**Usage**: `ClearToBlack()`

## ClearToWhite()

Clear the screen to white - note that subsequent writes will be in the 
default colours for that terminal unless you take care to use 
specific PRINT COLOR instructions.

**Usage**: `ClearToWhite()`

## Inverse()

Toggle Inverse mode ON and OFF  
(same effect as `PRINT REVERSE`, but calling it `reverse` would be asking for trouble)

**Usage**: `Inverse(mode)`

+ `mode`: 1 for ON, 0 (or omitted) for OFF

## Underline()

Toggle Underline mode ON and OFF

**Usage**: `Underline(mode)`

+ `mode`: 1 for ON, 0 (or omitted) for OFF


---------------------------------------------------------------

[Return to Index](../index.html)


