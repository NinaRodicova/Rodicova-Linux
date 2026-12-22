SUBDIRS = po

bin_PROGRAMS = prog
prog_SOURCES = prog.c

prog_CPPFLAGS = -DLOCALEDIR=\"$(localedir)\"

prog_LDADD = @LIBINTL@
dist_man1_MANS = prog.1
