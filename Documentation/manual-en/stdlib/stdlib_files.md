# File -related subroutines

**Subroutines that obtain information about, or manipulate files.**

Keep in mind that if there is even the slightest chance that your filename will
have spaces in it, you should surround it with quotations, e.g.
`a$ = chr$(34) + "/boot/home/Desktop/New text file" + chr$(34)`.

To use this library put the following command early in your code:  
`import stdlib_files`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------

## BaseName$()

Get a filemame with any leading directory components removed.

**Usage:** `a$ = BaseName(filename$)`

**Example**

```
import stdlib_files:clear screen
print BaseName$("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## ByteCount()

Returns a number containing the number of bytes in a file

**Usage**: `a = ByteCount(File$)`

## CharCount()

Returns a number containing the number of characters in a file

**Usage**: `a = CharCount(File$)`

## DirectoryExists()

Test for existence of a directory.

**Usage**: DirectoryExists(File$)

Returns: 1 for yes, 0 for no

## ExecutableFileExists()

Test for existence of an executable file.

**Usage**: ExecutableFileExists(File$)

Returns: 1 for yes, 0 for no

## FileExists()

Test for existence of a file.

**Usage**: FileExists(File$)

Returns: 1 for yes, 0 for no

## Killfile()

Delete a file

**Usage**: KillFile(filename$)

No, I won't make a version to delete a bunch of files. The possibility of encountering 
spaces in the filenames is too much to deal with. Try a FOR...NEXT loop.

## LineCount()

Returns a number containing the number of lines in a file

**Usage**: `a = LineCount(File$)`

## MakeFileExecutable()
Makes a file executable

**Usage**: `MakeFileExecutable(File$)`

## MakeFileReadable()
Makes a file executable

**Usage**: `MakeFileReadable(File$)`

## MakeFileWritable()
Makes a file executable

**Usage**: `MakeFileWritable(File$)`

## MakeFileUnUnExecutable()
Makes a file executable

**Usage**: `MakeFileUnUnExecutable(File$)`

## MakeFileUnUnReadable()
Makes a file executable

**Usage**: `MakeFileUnUnReadable(File$)`

## MakeFileUnUnWritable()
Makes a file executable

**Usage**: `MakeFileUnUnWritable(File$)`

## RemoveExtension$()

Remove a file's extension

This can be useful as a first step when you want to change the 
extension of a file, even if you don't know what it is.

Dotfiles (files that start with a dot, typically used for
configuration and settings) and files without a dot
in their name will NOT be changed, for in both cases
you would end up with an empty string,

Note that this routine does not actually rename the file: your
code does that. It simply gives you the filename  without the extension.

**Usage** `a$ = RemoveExtension$(filename$)`

**Returns:** `filename$` with the extension removed.

**Example**

```
import stdlib_files:clear screen
print RemoveExtension$("stdlib_files.yab")
print RemoveExtension$("stdlib_files.yab") + ".bas"
print RemoveExtension$("/boot/home/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## SymlinkExists()

Test for existence of a symbolic link.

**Usage**: SymlinkExists(File$)

Returns: 1 for yes, 0 for no

## WordCount()

Returns a number containing the number of words in a file

**Usage**: `a = WordCount(File$)`


---------------------------------------------------------------

[Return to Index](../index.html)

