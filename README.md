# RenkuBASIC

RenkuBASIC is a BASIC interpreter for RenkuOS. It is based on yab, which in
turn is based on yabasic; For now, the language is largely compatible with both.

Programs written for yab usually
run unchanged. yabasic programs will run as long as they don't invoke the
"graphic-window". RenkuBASIC is the RenkuOS edition of this programming
tradition: the graphical commands speak the RenkuOS API, the interpreter
registers itself as a RenkuOS application, and a small launcher stub gives each
program its own Deskbar and "Recent applications" entry.

RenkuBASIC consists of the `renkubasic` executable and the `librenkubasic.so`
library. That's all you really need. There is one interpreter for console and
GUI programs. A program that opens no window behaves like any terminal BASIC;
one that opens a window gets a RenkuOS application, whichever tradition it
uses.  RenkuBASIC can execute this 50-year old CLi code:

![Hammurabi](./Documentation/manual-images/1.2.png)

and it can create a modern GUI program loaded to the gills with fully
functional widgets:

![AllInOne](./Documentation/manual-images/1.3.png)

and anything in between.
