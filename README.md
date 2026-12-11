# Fenmu
## Version 0.2.0-rc.2
> A user friendly Arch Linux package manager.

## Building, Installation, and Uninstallation 
To build Fenmu and install it correctly you must run these commands.
```bash
cmake -B build
cmake --build build
sudo cmake --install build
```
To uninstall Fenmu and remove the policy file run this command.
```bash
sudo rm /usr/bin/fenmu /usr/share/polkit-1/actions/dev.vyrvel.fenmu.policy
```

## A.I. Use Disclosure
A.I. was used minimally to assist in the debugging processes to fix errors including memory address errors, deprecation errors/warnings, type expectation errors. A.I. did not create any code for the project. A.I. also assisted in the creation of the build processes and correct instructions.


[ALPM Documentation](https://man.archlinux.org/man/libalpm.3)
