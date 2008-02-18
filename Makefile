MODULE_NAME = testconsole
C_CODE = main.c
ASM_CODE =
CLEAN =
ALL_TARGETS =

LDOPTS = $(STAGING)/lib/libcon.a $(STAGING)/lib/libauth.a
ALL_OBJS = $(STAGING)/lib/libcon.a $(STAGING)/lib/libauth.a

include $(BUILD_HELPERS)/Makefile.user
