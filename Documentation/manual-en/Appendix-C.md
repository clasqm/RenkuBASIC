# Appendix C. Commands removed from RenkuBASIC

[Return to Index](./index.html)

---------------------------------------------------------------

These yab commands and options no longer exist in RenkuBASIC. A program that
uses one of them must be changed: `bind` stops with a syntax error and `-bind`
is an unknown option. `peek("isbound")` is the one exception - it is still
accepted so that old programs run unchanged, and always returns 0.

## bind

`bind interpreter$` made a yab program into a stand-alone executable that
carried its own copy of the interpreter. RenkuBASIC does not do this. To give a
program an icon and a Deskbar entry, build a launcher stub around it instead;
see [Appendix D](Appendix-D.html).

```basic
rem this is a syntax error in RenkuBASIC
rem bind "/boot/system/bin/renkubasic"
```

## peek("isbound")

`peek("isbound")` reported whether the program was running from a bound
executable. The call is still accepted so that old programs run without change,
but it always returns 0.

```basic
print peek("isbound")
```

## The -bind command line option

The interpreter no longer has a `-bind` option, and it no longer looks for an
embedded program inside the executable it was started from. Nothing replaces
it: run the `.yab` file directly, or through a launcher stub.

## Related removals without a keyword

- The interpreter has no signature resource of its own, so a program without a
  `#mimetype` line is registered as `application/x-vnd.renkubasic-app` instead
  of yab's `application/x-vnd.yab-app`. Programs that name their own signature
  are unaffected. A program dropped on the interpreter is simply run.
- The `YabSendString` scripting property and the `Yab*` class names of the
  shared library are kept, so existing RenkuOS scripts that drive a running
  RenkuBASIC program keep working.
  
---------------------------------------------------------------

[Return to Index](./index.html)


