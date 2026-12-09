# RenkuOS-related subroutines

**Use miscellaneous utilities from the Haiports repo.**

These subroutines utilise utiities that are not bundled with a
default RenkuOS installation, but can be installed from the 
repositories. You will have to ensure that your user
has them, e.g. by setting it as a dependency in your app's `.PackageInfo`.

Please note that this varies between RenkuOS releases and routines may be moved between
`stdlib_renkuos` and `stdlib_repo` to match this movement.

These will tend to be one-trick ponies - a utility with a wider 
range of uses will most likely end up with a library of its own.

To use this library put the following commands early in your code:

`import stdlib_core`  
`import stdlib_repo`

----------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------


## Weather$()

Get the weather at any location

Weather uses the utility `ansiweather`, which can be installed with the
command `pkgman install ansiweather` or set as a dependency in your app's `.PackageInfo`.

You can find the original source code [here](https://github.com/fcambus/ansiweather).

**Usage**: `a$ = Weather$(location$, measure)`

- **location$**: City and country code, separated by a comma (e.g, "Pretoria,ZA"). Default is  `Rzeszów, PL`.
- **measure**: 0 for metric (default), 1 for imperial.

**Example**: 

```
#!  renkubasic
import stdlib_core: import stdlib_repo: clear screen
print Weather$("London,UK", 1)
print Weather$("Auckland,NZ", 0)
print Weather$("Osaka, JP")
```

![](imgs/repo_weather.png)


---------------------------------------------------------------

[Return to Index](../index.html)

