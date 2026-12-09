# 각 예제 폴더에서 make를 실행하면 해당 TARGET 실행 파일을 생성한다.
CC ?= cc
CFLAGS ?= -Wall -Wextra -g
TARGETS := $(strip $(TARGET1) $(TARGET2) $(TARGET3) $(TARGET4))
.DEFAULT_GOAL := all
.DELETE_ON_ERROR:

.PHONY: all clean
all: $(TARGETS)

$(TARGETS): %: %.c $(wildcard *.h)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f $(TARGETS)
