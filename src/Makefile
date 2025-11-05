# name of the program (Minix service)
PROG=proj


.PATH: ${.CURDIR}/devices
.PATH: ${.CURDIR}/game


# source code files to be compiled
SRCS = main.c video_gr.c keyboard.c utils.c timer.c mouse.c update.c sprite.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -D_LCOM_OPTIMIZED_ -O2

# list of library dependencies (for Lab 2, only LCF library)
DPADD += ${LIBLCF}
LDADD += -llcf

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
