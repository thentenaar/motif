MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/Paned2
datadir = ${prefix}/share/motif/demos/Paned2

data_DATA        = $(paned_SOURCES)
bin_PROGRAMS     = paned
paned_SOURCES    = creation-c.c paned.c
AM_CPPFLAGS      = $(X_CFLAGS) -I$(top_srcdir)/lib
paned_LDADD      = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

