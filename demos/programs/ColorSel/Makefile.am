MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/Color
datadir = ${prefix}/share/motif/demos/Color

data_DATA         = $(colordemo_SOURCES)
bin_PROGRAMS      = colordemo
colordemo_SOURCES = colordemo.c util-c.c
AM_CPPFLAGS       = $(X_CFLAGS) -I$(top_srcdir)/lib
colordemo_LDADD   = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

