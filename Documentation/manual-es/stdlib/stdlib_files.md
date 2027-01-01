# Subrutinas relacionadas con archivos

**Subrutinas que obtienen información sobre archivos o los manipulan.**

Tenga en cuenta que si existe la más mínima posibilidad de que su nombre de archivo
tenga espacios, debe rodearlo de comillas, p. ej.
`a$ = chr$(34) + "/boot/home/Desktop/New text file" + chr$(34)`.

Para usar esta biblioteca, ponga el siguiente comando al principio de su código:  
`import stdlib_files`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------

## BaseName$()

Obtiene un nombre de archivo con los componentes de directorio iniciales quitados.

**Uso:** `a$ = BaseName(filename$)`

**Ejemplo**

```
import stdlib_files:clear screen
print BaseName$("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## ByteCount()

Devuelve un número que contiene el número de bytes de un archivo.

**Uso**: `a = ByteCount(File$)`

## CharCount()

Devuelve un número que contiene el número de caracteres de un archivo.

**Uso**: `a = CharCount(File$)`

## DirectoryExists()

Prueba si existe un directorio.

**Uso**: DirectoryExists(File$)

Devuelve: 1 para sí, 0 para no

## ExecutableFileExists()

Prueba si existe un archivo ejecutable.

**Uso**: ExecutableFileExists(File$)

Devuelve: 1 para sí, 0 para no

## FileExists()

Prueba si existe un archivo.

**Uso**: FileExists(File$)

Devuelve: 1 para sí, 0 para no

## Killfile()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado KILL en su lugar

## LineCount()

Devuelve un número que contiene el número de líneas de un archivo.

**Uso**: `a = LineCount(File$)`

## MakeFileExecutable()
Hace ejecutable un archivo.

**Uso**: `MakeFileExecutable(File$)`

## MakeFileReadable()
Hace ejecutable un archivo.

**Uso**: `MakeFileReadable(File$)`

## MakeFileWritable()
Hace ejecutable un archivo.

**Uso**: `MakeFileWritable(File$)`

## MakeFileUnUnExecutable()
Hace ejecutable un archivo.

**Uso**: `MakeFileUnUnExecutable(File$)`

## MakeFileUnUnReadable()
Hace ejecutable un archivo.

**Uso**: `MakeFileUnUnReadable(File$)`

## MakeFileUnUnWritable()
Hace ejecutable un archivo.

**Uso**: `MakeFileUnUnWritable(File$)`

## RemoveExtension$()

Quita la extensión de un archivo.

Esto puede ser útil como primer paso cuando quiere cambiar la extensión de un
archivo, aunque no sepa cuál es.

Los archivos de punto (archivos que empiezan con un punto, típicamente usados para
configuración y ajustes) y los archivos sin punto en su nombre NO se cambiarán,
porque en ambos casos acabaría con una cadena vacía.

Tenga en cuenta que esta rutina no renombra realmente el archivo: su código lo hace.
Simplemente le da el nombre de archivo sin la extensión.

**Uso** `a$ = RemoveExtension$(filename$)`

**Devuelve:** `filename$` con la extensión quitada.

**Ejemplo**

```
import stdlib_files:clear screen
print RemoveExtension$("stdlib_files.yab")
print RemoveExtension$("stdlib_files.yab") + ".bas"
print RemoveExtension$("/boot/home/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## SymlinkExists()

Prueba si existe un enlace simbólico.

**Uso**: SymlinkExists(File$)

Devuelve: 1 para sí, 0 para no

## WordCount()

Devuelve un número que contiene el número de palabras de un archivo.

**Uso**: `a = WordCount(File$)`


---------------------------------------------------------------

[Volver al índice](../index.html)

