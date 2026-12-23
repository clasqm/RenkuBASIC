# LONG-TERM PROJECTS

Ambitious changes to RekuBASIC that were put off until more information and/or
expertise can be obtained. Until that happens these are regarded as either unimplemented or undocumented.

## window replicant 2026-12-23

`window replicant id$` makes the whole window `id$` a replicant. A small drag
handle appears in the lower left corner of the window. Drag the handle to the
Desktop or to another replicant container to make a copy of the window contents.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
window replicant "Main"
```
ISSUE: This command creates a dragger (don't paste another view over the dragger) 
in the bottom left corner. It works, we can create a desktop replicant. However, 
while we can place a replicant on the desktop, the activity in the originating
window is not reflecting in this replicant. Right-clicking on the dragger displays "About <Zombie>".

AI COMMENT: 

+ A replicant works like this in C++ programs: the view archives itself as a message. The container app (Tracker for the Desktop) loads the program's code again as an add-on and calls the view's Instantiate(). The new view runs its own Draw() code. It is a new object in another process, so it is live because it is real code, not because it copies the old window.
+ Our replicant on the Desktop is a "zombie" placeholder. The message says add_on = the program signature. Tracker asks BRoster::FindApp() for that signature. No MIME type with an app hint points to our program, so the lookup fails. The shelf then shows <Zombie>. That is why the right-click menu says "About <Zombie>" and why nothing changes.
+ A plain archived YabView would still only be a copy. Its drawList is fixed at drag time. To make it follow the window, the source view must send new draw commands to the replicant, for example by messages. That is the part we can design tomorrow.
+ For the add-on lookup, the file that carries the signature must have a signature resource. Our program has no fixed signature by design (each program can set its own). One option is a small library that holds the view class and has a fixed signature.

RESOLUTION: Leave the code for `window replicant` as an undocumented feature. We have
much more low-hanging fruit to clear before we return to a fairly complex issue.

