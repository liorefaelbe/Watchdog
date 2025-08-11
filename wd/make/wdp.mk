#gcc:
CC = gcc 
#gcc flags:
CFLAGS = -ansi -pedantic-errors -Wall -Wextra -fPIC
DEBUG = -g
REL = -DNDEBUG -O3
INCLUDE = -I /home/lior/git/projects/wd/inc/ 
#compiler:
GD := $(CC) $(CFLAGS) $(DEBUG) $(INCLUDE)
GC := $(CC) $(CFLAGS) $(REL) $(INCLUDE)
#library flags:
LDFLAGS = -shared
LDLIBS_R = -lwdp_r
LDLIBS_D = -lwdp_d
#dirs:
DBG_DIR = /home/lior/git/projects/wd/bin/debug/
REL_DIR = /home/lior/git/projects/wd/bin/release/
SRC_DIR = /home/lior/git/projects/wd/src/
TEST_DIR = /home/lior/git/projects/wd/test/
#files:
SRC_S = wdp.c
OBJS_R = wdp_r.o
OBJS_D = wdp_d.o
#targets:
TARGET_LIB_R = libwdp_r.so
TARGET_LIB_D = libwdp_d.so
TARGET_EXE = wdp.out
#clean:
RM = rm -f

all : $(TARGET_LIB_R) $(TARGET_LIB_D) $(TARGET_EXE)

#release:	
$(TARGET_LIB_R) : $(OBJS_R)
	$(GC) $(LDFLAGS) $(OBJS_R) -o $(REL_DIR)$@
	
$(OBJS_R) : $(SRC_S)
	$(GC) $(SRC_S) -c -o $@

#debug:	
$(TARGET_LIB_D) : $(OBJS_D)
	$(GD) $(LDFLAGS) $(OBJS_D) -o $(DBG_DIR)$@
	
$(OBJS_D) : $(SRC_S)
	$(GD) $(SRC_S) -c -o $@

#exe:		
$(TARGET_EXE) : $(SRC_M) $(TARGET_LIB_D)
	$(GD) $(SRC_M) $(LDLIBS_D) -L $(DBG_DIR) -Wl,-rpath,$(DBG_DIR) -o $@
	
.PHONY : clean

clean : 
	$(RM) *.o $(TARGET_EXE)
	
