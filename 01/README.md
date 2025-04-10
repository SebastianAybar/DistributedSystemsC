Distributed Systems Exercises
=============================

Sheet 1 -- Introduction 
------------------------

This directory contains the structure and skeleton to work on exercise sheet 01.

Directory structure
--------------------

- **README.md**: This file
- **Results.txt**: Your result (filled in by the lecturer)
- **Makefile**: Makefile

- **helloworld.c**: source code hello world example 
- **callby.c**: template for the call-by-x program
- **splitfile.c**: template for the split file program 

- **test_helloworld.py**: Tests for helloworld
- **test_concat.py**: Tests for callby 
- **test_concatfile.py**: Tests for splitfile 

- **concatendated.txt**: Concatenated text that should be split (used for testing)
- **splitfile.txt**: Text that is already split (for testing)
- **new_File.txt**: just a testfile

Hints
-----

The supplied Makefile allows for building all programs at once:
```
  $ make
  cc -std=c11 -D_GNU_SOURCE -Og -g -W -Wall -Wno-unused-parameter -Werror=implicit-function-declaration -Wfatal-errors -pthread -o helloworld helloworld.c
  ...
```
