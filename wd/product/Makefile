#gcc:
CC = gcc 
#gcc flags:
REL = -DNDEBUG -O3
INCLUDE = -I ./ 
#compiler:
GC := $(CC) $(REL) $(INCLUDE)
#library flags:
LDFLAGS = -shared
LDLIBS = -lwd -L ./ -Wl,-rpath,./
#files:
SRC_TEST = /home/lior/git/projects/wd/test/wd_test.c 
#targets:
LIB = libwd.so
TARGETS = wd_test

#clean:
RM = rm -f

all : $(TARGETS)

#exe:
wd_test : $(SRC_TEST) $(LIB)
	$(GC) $(SRC_TEST) $(LDLIBS) -o $@
	
.PHONY : clean

clean : 
	$(RM) $(TARGETS)
	
