#gcc:
CC = gcc 
#gcc flags:
CFLAGS = -ansi -pedantic-errors -Wall -Wextra -fPIC
DEBUG = -g
INCLUDE = -I /home/lior/git/ds/inc/ -I /home/lior/git/projects/wd/inc/  
#compiler:
GD := $(CC) $(CFLAGS) $(DEBUG) $(INCLUDE)
#dirs:
SRC1_DIR = /home/lior/git/projects/wd/src/
SRC2_DIR = /home/lior/git/ds/src/
TEST_DIR = /home/lior/git/projects/wd/test/
#files:
SRC_WD = $(TEST_DIR)wd_test.c $(SRC1_DIR)wd.c $(SRC1_DIR)wd_helpers.c $(SRC2_DIR)sched.c $(SRC2_DIR)pq.c $(SRC2_DIR)sorted_list.c $(SRC2_DIR)dlist.c $(SRC2_DIR)task.c $(SRC2_DIR)uid.c
SRC_WDP = $(SRC1_DIR)wdp.c $(SRC1_DIR)wd_helpers.c $(SRC2_DIR)sched.c $(SRC2_DIR)pq.c $(SRC2_DIR)sorted_list.c $(SRC2_DIR)dlist.c $(SRC2_DIR)task.c $(SRC2_DIR)uid.c

#targets:
TARGET = wd wdp
#clean:
RM = rm -f

all : $(TARGET)

wd : $(SRC_WD)
	$(GD) $(SRC_WD) -o $@
	
wdp : $(SRC_WDP)
	$(GD) $(SRC_WDP) -o $@
	
.PHONY: clean

clean: 
	$(RM) *.o $(TARGET)

