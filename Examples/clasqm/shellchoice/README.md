# ShellChoice

A shell selector for Haiku

Start the Haiku Terminal with a shell other than the default bash. e.g. fish or zsh. This does not change the default shell, only the one instance of Terminal and any child processes you spawn from it. 

Useful for scripters who want to test their script in other shells.

On a default Haiku installation this is not very interesting.

[![shellchoice0.png](https://i.postimg.cc/PrBSXxqR/shellchoice0.png)](https://postimg.cc/sv4YK37Y)

But when you install other shells, they are automagically detected.

[![shellchoice1.png](https://i.postimg.cc/kXxT5CRZ/shellchoice1.png)](https://postimg.cc/9rQdxvpt)

Be sure to exit cleanly with the `exit` command - some of these alternative shells leave ghost processes behind if you just close the terminal. I'm looking
at you, fish!

Binaries at https://sourceforge.net/projects/misc-haiku-utilities-and-ports/files/shellchoice/