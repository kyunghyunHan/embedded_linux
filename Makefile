CC ?= cc
CFLAGS ?= -Wall -Wextra -g
BUILD_DIR := build
.DEFAULT_GOAL := help
.DELETE_ON_ERROR:

EX13 := $(BUILD_DIR)/ex/EX13_pipe/pipe
EX14 := $(BUILD_DIR)/ex/EX14_pipe_fork/pipe_fork
EX15 := $(BUILD_DIR)/ex/EX15_popen_read/popen_read
EX16_READ := $(BUILD_DIR)/ex/EX16_fifo/rfifo
EX16_WRITE := $(BUILD_DIR)/ex/EX16_fifo/wfifo
EX17_READ := $(BUILD_DIR)/ex/EX17_fifo_nb/rfifo_nb
EX17_WRITE := $(BUILD_DIR)/ex/EX17_fifo_nb/wfifo
EX18_SEND := $(BUILD_DIR)/ex/EX18_msg/msgsnd
EX18_RECV := $(BUILD_DIR)/ex/EX18_msg/msgrcv
EX18_CTL := $(BUILD_DIR)/ex/EX18_msg/msgctl
EX19 := $(BUILD_DIR)/ex/EX19_rw/rw
EX20 := $(addprefix $(BUILD_DIR)/ex/EX20_sem/,semctl rw)
EX21 := $(addprefix $(BUILD_DIR)/ex/EX21_shm/,shmctl shmget shmput)
EX22 := $(addprefix $(BUILD_DIR)/ex/EX22_shm_sem/,shmctl shmget shmput semctl)
LOW_LEVEL := $(patsubst %.c,$(BUILD_DIR)/%,$(wildcard low_level/*.c))
COW := $(BUILD_DIR)/fork/cow

.PHONY: help all clean low_level low_level-run cow cow-run ex13 ex14 ex15 ex16 ex17 ex18 ex19 ex20 ex21 ex22 \
        ex13-run ex14-run ex15-run ex16-run ex16-read-run ex16-write-run \
        ex17-run ex17-read-run ex17-write-run ex18-run ex18-send-run \
        ex18-recv-run ex18-ctl-run

help:
	@printf '%s\n' \
	  'make ex13-run / ex14-run              : pipe examples' \
	  'make ex15-run [ARGS=.]                : list a directory via popen' \
	  'make ex16-run / ex16-write-run        : FIFO reader / writer (two terminals)' \
	  'make ex17-run / ex17-write-run        : nonblocking FIFO reader / writer' \
	  'make ex18-run                        : send messages' \
	  'make ex18-recv-run [ARGS=1]           : receive a message of the given type' \
	  'make ex18-ctl-run [ARGS=IPC_STAT]     : inspect queue (Linux); IPC_RMID removes it' \
	  'make low_level / low_level-run       : build low-level examples / run open' \
	  'make cow / cow-run                   : build / run copy-on-write example' \
	  'make ex13 ... ex22 / all              : build only' \
	  'make clean                           : remove build outputs and example FIFOs'

all: ex13 ex14 ex15 ex16 ex17 ex18 ex19 ex20 ex21 ex22 low_level cow
low_level: $(LOW_LEVEL)
cow: $(COW)
ex13: $(EX13)
ex14: $(EX14)
ex15: $(EX15)
ex16: $(EX16_READ) $(EX16_WRITE)
ex17: $(EX17_READ) $(EX17_WRITE)
ex18: $(EX18_SEND) $(EX18_RECV) $(EX18_CTL)
ex19: $(EX19)
ex20: $(EX20)
ex21: $(EX21)
ex22: $(EX22)

$(BUILD_DIR)/%: %.c
	@mkdir -p "$(@D)"
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

$(EX18_SEND) $(EX18_RECV) $(EX18_CTL): ex/EX18_msg/msg.h
$(EX20): ex/EX20_sem/sem.h
$(EX21): ex/EX21_shm/shm.h
$(EX22): ex/EX22_shm_sem/shm.h ex/EX22_shm_sem/sem.h

low_level-run: $(BUILD_DIR)/low_level/open
	./$(BUILD_DIR)/low_level/open $(ARGS)

cow-run: $(COW)
	./$(COW) $(ARGS)

ex13-run: $(EX13)
	./$(EX13) $(ARGS)

ex14-run: $(EX14)
	./$(EX14) $(ARGS)

ex15-run: ARGS = .
ex15-run: $(EX15)
	./$(EX15) $(ARGS)

# Each FIFO pair must run in the same directory because PATH_FIFO is relative.
ex16-run: ex16-read-run
ex16-read-run: $(EX16_READ)
	cd $(dir $(EX16_READ)) && ./rfifo $(ARGS)

ex16-write-run: ARGS = hello
ex16-write-run: $(EX16_WRITE)
	cd $(dir $(EX16_WRITE)) && ./wfifo $(ARGS)

ex17-run: ex17-read-run
ex17-read-run: $(EX17_READ)
	cd $(dir $(EX17_READ)) && ./rfifo_nb $(ARGS)

ex17-write-run: ARGS = hello
ex17-write-run: $(EX17_WRITE)
	cd $(dir $(EX17_WRITE)) && ./wfifo $(ARGS)

ex18-run: ex18-send-run
ex18-send-run: $(EX18_SEND)
	./$(EX18_SEND) $(ARGS)

ex18-recv-run: ARGS = 1
ex18-recv-run: $(EX18_RECV)
	./$(EX18_RECV) $(ARGS)

ex18-ctl-run: ARGS = IPC_STAT
ex18-ctl-run: $(EX18_CTL)
	./$(EX18_CTL) $(ARGS)

clean:
	rm -rf $(BUILD_DIR)/ex $(BUILD_DIR)/low_level $(COW)
