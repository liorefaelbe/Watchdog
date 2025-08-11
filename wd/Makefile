#gcc:
CC = gcc 
#gcc flags:
CFLAGS = -ansi -pedantic-errors -Wall -Wextra -fPIC
DEBUG = -g
REL = -DNDEBUG -O3
INCLUDE = -I /home/lior/git/ds/inc/ -I /home/lior/git/projects/wd/inc/ 
#compiler:
GD := $(CC) $(CFLAGS) $(DEBUG) $(INCLUDE)
GC := $(CC) $(CFLAGS) $(REL) $(INCLUDE)
#library flags:
LDFLAGS = -shared
LDLIBS_DBG = -lwd -L $(DBG_DIR_WD) -Wl,-rpath,$(DBG_DIR_WD)
LDLIBS_REL = -lwd -L $(WD_PRO) -Wl,-rpath,$(WD_PRO)
#dirs:
WD_DIR = /home/lior/git/projects/wd/
SRC_DIR_WD = /home/lior/git/projects/wd/src/
TEST_DIR_WD = /home/lior/git/projects/wd/test/
WD_PRO = /home/lior/git/projects/wd/product/
DBG_DIR_WD = /home/lior/git/projects/wd/bin/debug/
REL_DIR_WD = /home/lior/git/projects/wd/bin/release/
DBG_OBJ_DIR_WD = /home/lior/git/projects/wd/bin/debug/obj/
REL_OBJ_DIR_WD = /home/lior/git/projects/wd/bin/release/obj/
SRC_DIR_DS = /home/lior/git/ds/src/
DBG_OBJ_DIR_DS = /home/lior/git/ds/bin/debug/obj/
REL_OBJ_DIR_DS = /home/lior/git/ds/bin/release/obj/
#files:
SRC_H = $(SRC_DIR_WD)wd_helpers.c
SRC_WDP = $(SRC_DIR_WD)wdp.c 
SRC_WD = $(SRC_DIR_WD)wd.c
SRC_TEST = $(TEST_DIR_WD)wd_test.c
OBJS_DBG = $(DBG_OBJ_DIR_WD)wd.o $(DBG_OBJ_DIR_WD)wd_helpers.o $(DBG_OBJ_DIR_DS)sched.o $(DBG_OBJ_DIR_DS)pq.o $(DBG_OBJ_DIR_DS)sorted_list.o $(DBG_OBJ_DIR_DS)dlist.o $(DBG_OBJ_DIR_DS)task.o $(DBG_OBJ_DIR_DS)uid.o
OBJS_REL = $(REL_OBJ_DIR_WD)wd.o $(REL_OBJ_DIR_WD)wd_helpers.o $(REL_OBJ_DIR_DS)sched.o $(REL_OBJ_DIR_DS)pq.o $(REL_OBJ_DIR_DS)sorted_list.o $(REL_OBJ_DIR_DS)dlist.o $(REL_OBJ_DIR_DS)task.o $(REL_OBJ_DIR_DS)uid.o
#targets:
LIB = libwd.so
TARGETS = libwd.so wd wd_test
#clean:
RM = rm -f

all : $(TARGETS)

#so:
libwd.so : $(OBJS_REL)
	$(GC) $(LDFLAGS) $(OBJS_REL) -o $(WD_PRO)$@
	
libwd_d.so : $(OBJS_DBG)
	$(GD) $(LDFLAGS) $(OBJS_DBG) -o $(DBG_DIR_WD)$@

#exe:
wd : $(SRC_WDP) $(LIB)
	$(GC) $(SRC_WDP) $(LDLIBS_REL) -o $(WD_PRO)$@
			
wd_d : $(SRC_WDP) $(LIB)
	$(GD) $(SRC_WDP) $(LDLIBS_DBG) -o $(DBG_DIR_WD)$@
	
wd_test : $(SRC_TEST) $(LIB)
	$(GC) $(SRC_TEST) $(LDLIBS_REL) -o $@
	
wd_test_d : $(SRC_TEST) $(LIB)
	$(GD) $(SRC_TEST) $(LDLIBS_DBG) -o $(DBG_DIR_WD)$@

#obj:
$(REL_OBJ_DIR_WD)%.o: $(SRC_DIR_WD)%.c
	$(GC) -c -o $@ $<
	
$(DBG_OBJ_DIR_WD)%.o: $(SRC_DIR_WD)%.c
	$(GD) -c -o $@ $<
	
$(REL_OBJ_DIR_DS)%.o: $(SRC_DIR_DS)%.c
	$(GC) -c -o $@ $<

$(DBG_OBJ_DIR_DS)%.o: $(SRC_DIR_DS)%.c
	$(GD) -c -o $@ $<
	
.PHONY : clean

clean : 
	$(RM) *.o $(TARGETS)
	
