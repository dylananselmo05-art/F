# Name: Dylan Anselmo
# Class (CECS 325-01)
# Project Name: Prog 4 - Threads
# Due Date (04/16/2026)
#
# I certify that this program is my own original work. I did not copy any part of
# this program from any other source including inappropriate AI use. I did not
# share
# this program with anyone. I further certify that I typed each and every line of
# code in this program.

echo "Start"
whoami
date
echo My machine has this many processors
nproc

echo Generating 1000000 numbers
sleep 1
./generate 1000000 -100000 100000

echo Starting system sort
sleep 1
{ time sort -n numbers.dat > systemsort.out; } 2>> sortrace.log

sleep 1
echo Starting mysort
sleep 1
{ time ./mysort numbers.dat mysort.out; } 2>> sortrace.log

sleep 1
ls -l systemsort.out
ls -l mysort.out

echo Comparing systemsort.out to mysort.out
diff systemsort.out mysort.out 2>> sortrace.log
echo All done with diff compare

echo End
date
