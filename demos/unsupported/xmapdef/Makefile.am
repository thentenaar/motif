MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/xmapdef
datadir = ${prefix}/share/motif/demos/xmapdef

data_DATA        = xmapdef.c
bin_PROGRAMS     = xmapdef
AM_CPPFLAGS      = $(X_CFLAGS) -I$(top_srcdir)/lib
xmapdef_LDADD    = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

