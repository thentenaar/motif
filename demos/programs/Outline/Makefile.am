MAINTAINERCLEANFILES = Makefile.in

bindir  = ${prefix}/share/motif/demos/Outline
datadir = ${prefix}/share/motif/demos/Outline

data_DATA        = $(outline_SOURCES)
bin_PROGRAMS     = outline
AM_CPPFLAGS      = $(X_CFLAGS) -I$(top_srcdir)/lib
outline_LDADD    = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS)

