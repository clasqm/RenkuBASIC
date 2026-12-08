Apprentice
============

**Description:** The *Graphics Wizard's apprentice*  is set of graphical front-ends for Graphics Magic.

[![wizardapps.png](https://i.postimg.cc/jq6zFqK8/wizardapps.png)](https://postimg.cc/dD1k7Yhd)

The various front-ends can also be run from the command-line, or from a script (This REALLY works better when your filenames don't have spaces in them. I'm working on it). When run this way, they look and act slightly different: They have no tabs and the "DO IT" button will perform the action and save the file back to itself. The assumption is that you have already saved the defaults for those front-ends that have them.

For example, the following shell script will "buttonize" a graphic file

    !#/bin/sh
    AddBorderToImage ~/Desktop/baskusplash.png
    AddRaisedBorderToImage ~/Desktop/baskusplash.png

And will create the following changes

[![beforeandafter.png](https://i.postimg.cc/g2wBvPpY/beforeandafter.png)](https://postimg.cc/hXBrB6hw)

Written and packaged for Haiku by Michel Clasquin-Johnson. Tested on Haiku R1/beta5 x86_64.

**Requires:** yab, hdialog, graphicsmagick  
**License:** Public Domain

Binaries: https://sourceforge.net/projects/misc-haiku-utilities-and-ports/files/apprentice/