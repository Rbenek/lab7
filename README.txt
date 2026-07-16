
CS532 Systems Programming
Lab 7 

Name: Rumi Benek


Description:
This program reads commands from an input file and executes them using
fork() and execvp(). The parent process waits for each child process
to finish using waitpid() and records the start and end times of each
command in output.log.


Compilation:
make


Run:
./lab7 commands.txt


Example input:
uname -a
date
ls -l


Output:
The program creates output.log containing the executed commands with
their start and end times.


Files:
lab7.c
Makefile
README.txt
