TODO: Make the script not need sudo… prolly by using my favorite snake-based language (python)

TODO: fix the bootloader for <64KiB rn im using a truncate hack

beware: image truncation to fufill aforementioned condition may also break stuff later

btw the current cmakelists.txt only checks the name and not the path
  so if two files have the same name they collide despite change in path
