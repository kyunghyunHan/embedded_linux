# Kernel Module
obj-m += sk.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)

# User App
USER_APP := sk_test_ioctl
USER_SRC := sk_test_ioctl.c

all: kernel user

kernel:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

user:
	$(CC) -o $(USER_APP) $(USER_SRC)

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	$(RM) $(USER_APP)
