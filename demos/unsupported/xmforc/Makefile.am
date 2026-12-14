MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/xmforc
datadir = ${prefix}/share/motif/demos/xmforc

data_DATA        = xmforc.c
bin_PROGRAMS     = xmforc
AM_CPPFLAGS      = $(X_CFLAGS) -I$(top_srcdir)/lib
xmforc_LDADD     = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

