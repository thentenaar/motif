MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/ButtonBox
datadir = ${prefix}/share/motif/demos/ButtonBox

data_DATA        = bboxdemo.c
bin_PROGRAMS     = bboxdemo
AM_CPPFLAGS      = $(X_CFLAGS) -I$(top_srcdir)/lib
bboxdemo_LDADD   = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

