.RECIPEPREFIX=:
TARGETS = lab lab1 lab2 lab3
GENERATES = lab1.c lab2.c lab3.c $(TARGETS)
TRASH = *.o *~

all:    $(TARGETS)

.PHONY: all clean run

run:    run0 run1 run2 run3

run0:   lab
:       ./lab

run1:   lab1
:       ./lab1 8

run2:   lab2
:       ./lab2 " @" 5

run3:   lab3
:       ./lab3 12 ".#" 4
:       ./lab3 11 ".#" 4
:       ./lab3 12 ".#" 4

lab:    lab.c

lab%:   lab%.c

lab1.c: lab.c 0001-custom-size.patch
:       patch -o $@ $^

lab2.c: lab1.c 0002-custom-symbols.patch 
:       patch -o $@ $^

lab3.c: lab2.c 0003-custom-seed.patch
:       patch -o $@ $^

clean:
:       rm -f $(TRASH)
:       rm -rf $(GENERATES)

