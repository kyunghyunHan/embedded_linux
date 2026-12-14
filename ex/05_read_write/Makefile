# Kernel Module
obj-m += sk.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)

# User App
USER_APPS := sk_test_read sk_test_write

all: kernel user

kernel:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

user: $(USER_APPS)

%: %.c
	$(CC) -o $@ $<

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	$(RM) $(USER_APPS)
