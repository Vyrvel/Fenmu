# Fenmu
## Version 0.2.0 Sync Fix
> A user friendly Arch Linux package manager.

## Notice
We are aware that currently running the program does not work or sync repositories, for now running the application with sudo will work as a temporary solution. Be aware that closing the application while it is syncing repositories can have unintended consequences.

## Building, Installation, and Uninstallation 
To build Fenmu and install it correctly you must run these commands.
```bash
cmake -B build
cmake --build build
sudo cmake --install build # "pkexec cmake --install %w" can also be used in place of sudo
```
To uninstall Fenmu and remove the policy file run this command.
```bash
sudo rm /usr/bin/fenmu /usr/share/polkit-1/actions/dev.vyrvel.fenmu.policy
```

## A.I. Use Disclosure
A.I. was used minimally to assist in the debugging proccess to fix errors including memory address errors, deprecation errors/warnings, type expectaion errors. A.I. did not create any code for the project. A.I. also assisted in the creation of the build proccess and correct instructions.


[ALPM Documentation](https://man.archlinux.org/man/libalpm.3)
